# cpp-training — ADAS 车辆指令执行器

一个 C++17 训练项目：模拟自动驾驶（ADAS）场景下的车辆指令执行。给定初始位姿与车型，执行一串字符指令（移动 / 转向 / 加速 / 倒车），查询最终位姿。

项目重点不在功能本身，而在**设计**：表驱动（Table-Driven）消除车型分支、命令模式解析指令、数据驱动测试（DDT）覆盖正交规则表。

---

## 1. 功能规格

### 1.1 指令集

| 指令 | 含义 |
|:---:|---|
| `M` | 沿当前朝向前进（步长由车型与档位决定；倒车态则后退） |
| `L` | 左转 90°（可能附带前/后位移，见车型规则） |
| `R` | 右转 90°（同上） |
| `F` | 切换加速档：Normal ↔ Fast（再按一次取消） |
| `B` | 切换倒车态：前进 ↔ 倒车（再按一次取消） |
| 其他字符 | 静默忽略 |

### 1.2 位姿与朝向

- `Pose {x, y, heading}`：整数坐标 + 朝向字符 `E/N/W/S`
- 左转朝向环：`E → N → W → S → E`；右转反之
- **倒车态下所有位移反向，且 L/R 实际旋转方向换向**（模拟倒车打方向盘）

### 1.3 车型规则正交表（课件 65 页）

三种车型 × 四种状态（Normal / B / F / B&F）× 三条位移指令（M / L / R）：

**Normal（普通车）**

| 状态 | M | L | R |
|---|---|---|---|
| Normal | 前进 1 | 左转 90° | 右转 90° |
| B | 后退 1 | 右转 90° | 左转 90° |
| F | 前进 2 | 前进 1，再左转 90° | 前进 1，再右转 90° |
| B&F | 后退 2 | 后退 1，再右转 90° | 后退 1，再左转 90° |

**Bus（公交车）**

| 状态 | M | L | R |
|---|---|---|---|
| Normal | 前进 1 | 前进 1，再左转 90° | 前进 1，再右转 90° |
| B | 后退 1 | 后退 1，右转 90° | 后退 1，再左转 90° |
| F | 前进 2 | 前进 2，再左转 90° | 前进 2，再右转 90° |
| B&F | 后退 2 | 后退 2，再右转 90° | 后退 2，再左转 90° |

**Sport（跑车）**

| 状态 | M | L | R |
|---|---|---|---|
| Normal | 前进 2 | 左转 90°，再前进 1 | 右转 90°，再前进 1 |
| B | 后退 2 | 右转 90°，再后退 1 | 左转 90°，再后退 1 |
| F | 前进 4 | 前进 1，再左转 90°，再前进 1 | 前进 1，再右转 90°，再前进 1 |
| B&F | 后退 4 | 后退 1，再右转 90°，再后退 1 | 后退 1，再左转 90°，再后退 1 |

---

## 2. 快速开始

### 2.1 环境要求

- CMake ≥ 3.10
- MinGW（`mingw32-make`，Windows）或 GCC/Make（Linux）
- GoogleTest（由 tests 子目录的 CMake 配置引入）

### 2.2 构建与运行

Windows：

```bat
script\build.bat          :: 生成 build/ 并编译
script\run.bat            :: 运行测试
script\build_and_run.bat  :: 一步构建 + 运行
script\clean.bat          :: 清理构建产物
```

Linux / Git Bash：

```bash
sh script/build_and_run.sh
```

编译选项为严格模式：`-Wall -Werror -Wnon-virtual-dtor -Woverloaded-virtual`，任何警告都会导致编译失败。

### 2.3 API 用法

```cpp
#include "Executor.hpp"

adas::Executor* executor =
    adas::Executor::NewExecutor({0, 0, 'N'}, adas::Vehicle::Sport);
executor->Execute("FL");        // 加速后左转：前进1 → 左转 → 前进1
adas::Pose p = executor->Query();  // p == {-1, 1, 'W'}
delete executor;                // 调用方负责释放
```

---

## 3. 架构

### 3.1 分层与数据流

```mermaid
flowchart LR
    A[Executor 接口<br/>include/Executor.hpp] --> B[ExecutorImpl<br/>组装根]
    B --> C[CmderFactory<br/>字符 → 命令对象]
    C --> D[Command 函子<br/>薄壳, 转发字符]
    D --> E[PoseHandler<br/>状态 + 执行骨架]
    F[VehicleRules<br/>每车型一张槽位表] --> E
```

一次 `Execute("BFL")` 的完整流程：

1. `CmderFactory::GetCmders` 把字符串逐字符查 `unordered_map`，翻译成命令函子列表（非法字符直接丢弃）；
2. `ExecutorImpl::Execute` 用 `std::for_each` 依次执行函子；
3. 每个函子是薄壳，仅调用 `PoseHandler::Run(字符)`；
4. `Run` 解释字符：`M` 查移动量槽位，`L/R` 走转向流水线，`F/B` 切换状态；
5. 所有数值行为均**运行时查表**：`facts->moveAmount.at(gear)` 等。

### 3.2 核心机制：槽位表 + 执行骨架

车型差异全部收敛为一张纯数据表 `VehicleFacts`（`src/vehicle/VehicleRules.hpp`）：

```cpp
struct VehicleFacts {
    std::map<Gear, int> moveAmount;  // M 的移动量
    std::map<Gear, int> turnPre;     // 转向前位移
    std::map<Gear, int> turnPost;    // 转向后位移
};
```

执行骨架 `PoseHandler::TurnPipeline` 对所有车型统一：

```
槽位1: Move(turnPre[gear] × 方向符号)   // 转向前位移
槽位2: 旋转 90°（倒车态换向）
槽位3: Move(turnPost[gear] × 方向符号)  // 转向后位移
```

三种车型的表数据（行 = 档位 Normal/Fast）：

| 槽位 | Normal 车 | Bus | Sport |
|---|---|---|---|
| moveAmount | 1 / 2 | 1 / 2 | 2 / 4 |
| turnPre | 0 / 1 | 1 / 2 | 0 / 1 |
| turnPost | 0 / 0 | 0 / 0 | 1 / 1 |

设计原则：**只把会变化的维度做成数据**。所有车型共有的行为（倒车换向、F/B 切换）固化在骨架里，不设冗余开关。

### 3.3 目录结构

```
├── include/Executor.hpp        # 对外唯一接口（抽象类 + 工厂方法）
├── src/
│   ├── ExecutorImpl.*          # 接口实现，组装根
│   ├── cmder/                  # 命令模式：字符 → 函子
│   │   ├── CmderFactory.*      # 命令工厂（unordered_map 查表）
│   │   └── Command.*           # 5 个命令函子（薄壳）
│   ├── core/PoseHandler.*      # 状态机 + 执行骨架（模板方法式流水线）
│   ├── vehicle/VehicleRules.*  # 车型槽位表 + FactsFor 查表工厂
│   └── common/Singleton.hpp    # Meyers 单例模板
├── tests/
│   ├── common/                 # 共享 fixture：唯一一份 TEST_P 逻辑
│   └── *VehicleTest.cpp        # 各车型仅提供参数化数据行
└── script/                     # 构建/运行/清理脚本（bat + sh）
```

---

## 4. 设计要点

| 模式 / 手法 | 位置 | 说明 |
|---|---|---|
| 接口与实现分离 | `Executor` / `ExecutorImpl` | 调用方只见抽象接口；`NewExecutor` 用 `new (std::nothrow)` 失败返回空指针 |
| 命令模式 | `cmder/` | 字符指令 → `std::function<void(PoseHandler&)>`，解析与执行解耦 |
| 表驱动 | `vehicle/` | 车型差异 = 数据表；执行代码零车型分支 |
| 模板方法式骨架 | `TurnPipeline` | 固定"前位移→转向→后位移"流程，槽位量查表填充 |
| 惰性单例 | `FactsFor` / `Singleton` | 函数内 static，C++11 起线程安全；表一次构建、只读共享（返回 `const&`） |
| 数据驱动测试 | `tests/` | 逻辑只有一份 `TEST_P`；每车型 cpp 只写数据行，正交覆盖状态×指令 |

其他约定：

- 全链路 `noexcept`；拷贝构造/赋值一律 `delete`（资源型与状态型对象不可复制）；
- 匿名命名空间隐藏构建细节（`BuildNormal/BuildBus/BuildSport` 仅文件内可见）；
- `FactsFor` 的 `default` 分支兜底返回 Normal 表，未知枚举不崩溃。

---

## 5. 测试

- 框架：GoogleTest 参数化测试（`TestWithParam<VehicleCase>`）
- 数据行结构：`{车型, 起点位姿, 指令串, 期望位姿}`，失败时以 given/when/then 格式打印整行
- 覆盖：
  - Normal：27 例（基础 / 转向 / 加速 / 倒车 / 叠加 / 组合）
  - Bus / Sport：各 14 例（4 状态 × 3 指令正交覆盖 + FF/BB 取消用例）
- 运行：`script\run.bat`（内部执行测试可执行程序），或在 `build/` 下使用 `ctest`

---

## 6. 扩展指南：新增一种车型

以新增 `Truck` 为例，只需三步、不碰执行逻辑：

1. `include/Executor.hpp`：`enum class Vehicle` 增加 `Truck`；
2. `src/vehicle/VehicleRules.cpp`：新增 `BuildTruck()` 填三个槽位表，并在 `FactsFor` 的 switch 中加一个 case；
3. `tests/TruckVehicleTest.cpp`：按正交表写 12+ 行 `VehicleCase` 数据。

若新车型出现现有槽位无法表达的行为（如不支持倒车），届时再引入新的表列——**让配置随真实变化点生长，而不是预先铺设**。