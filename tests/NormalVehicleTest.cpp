#include "common/VehicleTest.hpp"

namespace adas
{
// Normal：原 ExecutorTest / FastTest / ReverseTest 共 25 例迁移而来 + 2 例补充
INSTANTIATE_TEST_SUITE_P(Normal, VehicleTest,
    testing::Values(
        // 基础：无指令保持初始 pose
        VehicleCase{Vehicle::Normal, {0, 0, 'E'}, "", {0, 0, 'E'}},
        VehicleCase{Vehicle::Normal, {0, 0, 'N'}, "", {0, 0, 'N'}},
        // 单步 M：沿朝向前进 1 格
        VehicleCase{Vehicle::Normal, {0, 0, 'E'}, "M", {1, 0, 'E'}},
        VehicleCase{Vehicle::Normal, {0, 0, 'N'}, "M", {0, 1, 'N'}},
        VehicleCase{Vehicle::Normal, {0, 0, 'W'}, "M", {-1, 0, 'W'}},
        VehicleCase{Vehicle::Normal, {0, 0, 'S'}, "M", {0, -1, 'S'}},
        // 转向 L/R：只改朝向，不移动
        VehicleCase{Vehicle::Normal, {0, 0, 'E'}, "L", {0, 0, 'N'}},
        VehicleCase{Vehicle::Normal, {0, 0, 'N'}, "L", {0, 0, 'W'}},
        VehicleCase{Vehicle::Normal, {0, 0, 'W'}, "L", {0, 0, 'S'}},
        VehicleCase{Vehicle::Normal, {0, 0, 'S'}, "L", {0, 0, 'E'}},
        VehicleCase{Vehicle::Normal, {0, 0, 'E'}, "R", {0, 0, 'S'}},
        VehicleCase{Vehicle::Normal, {0, 0, 'S'}, "R", {0, 0, 'W'}},
        VehicleCase{Vehicle::Normal, {0, 0, 'W'}, "R", {0, 0, 'N'}},
        VehicleCase{Vehicle::Normal, {0, 0, 'N'}, "R", {0, 0, 'E'}},
        // 加速 F：M 走 2 格；转向附带惯性前冲 1 格；FF 取消加速
        VehicleCase{Vehicle::Normal, {0, 0, 'E'}, "FM", {2, 0, 'E'}},
        VehicleCase{Vehicle::Normal, {0, 0, 'E'}, "FL", {1, 0, 'N'}},
        VehicleCase{Vehicle::Normal, {0, 0, 'E'}, "FR", {1, 0, 'S'}},
        VehicleCase{Vehicle::Normal, {0, 0, 'N'}, "FFM", {0, 1, 'N'}},
        // 倒车 B：M 反向；L/R 换向；BB 取消倒车
        VehicleCase{Vehicle::Normal, {0, 0, 'E'}, "BM", {-1, 0, 'E'}},
        VehicleCase{Vehicle::Normal, {0, 0, 'E'}, "BL", {0, 0, 'S'}},
        VehicleCase{Vehicle::Normal, {0, 0, 'E'}, "BR", {0, 0, 'N'}},
        VehicleCase{Vehicle::Normal, {0, 0, 'N'}, "BBM", {0, 1, 'N'}},
        // 倒车+加速叠加：M 退 2 格；转向先退 1 格再换向转
        VehicleCase{Vehicle::Normal, {0, 0, 'E'}, "BFM", {-2, 0, 'E'}},
        VehicleCase{Vehicle::Normal, {0, 0, 'E'}, "BFL", {-1, 0, 'S'}},
        VehicleCase{Vehicle::Normal, {0, 0, 'E'}, "BFR", {-1, 0, 'N'}},
        // 补充组合：移动后转向 / 加速移动后转向
        VehicleCase{Vehicle::Normal, {0, 0, 'N'}, "ML", {0, 1, 'W'}},
        VehicleCase{Vehicle::Normal, {0, 0, 'N'}, "FML", {0, 3, 'W'}},
        VehicleCase{Vehicle::Normal, {0, 0, 'N'}, "FR", {0, 1, 'E'}},
        VehicleCase{Vehicle::Normal, {0, 0, 'W'}, "BFM", {2, 0, 'W'}}),
    VehicleCaseName);
}  // namespace adas