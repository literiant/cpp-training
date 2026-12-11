#pragma once

#include <map>

#include "Executor.hpp"

namespace adas
{
// 状态标签（运行期变量）
enum class Gear { Normal, Fast };
enum class Dir { Fwd, Rev };

// 槽位表：每车型一张完整、自包含的表（不借基表、不合并）
// 列 = 各槽位量；行 = 档位；执行骨架(pipeline)读时查表
struct VehicleFacts {
    std::map<Gear, int> moveAmount;  // M 的移动量
    std::map<Gear, int> turnPre;     // 转向前位移
    std::map<Gear, int> turnPost;    // 转向后位移
};

const VehicleFacts& FactsFor(Vehicle vehicle) noexcept;
}  // namespace adas