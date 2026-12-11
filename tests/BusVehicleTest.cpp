#include "common/VehicleTest.hpp"

namespace adas
{
// Bus（课件65页正交表）：4状态(Normal/B/F/B&F) × 3指令(M/L/R)
// Normal: M=前进1；L/R=先前进1再转 | B: 反向且转向换向 | F: 全部位移翻倍
INSTANTIATE_TEST_SUITE_P(Bus, VehicleTest,
    testing::Values(
        // Normal 行
        VehicleCase{Vehicle::Bus, {0, 0, 'N'}, "M", {0, 1, 'N'}},
        VehicleCase{Vehicle::Bus, {0, 0, 'N'}, "L", {0, 1, 'W'}},
        VehicleCase{Vehicle::Bus, {0, 0, 'N'}, "R", {0, 1, 'E'}},
        // B 行：后退1格；L→右转、R→左转
        VehicleCase{Vehicle::Bus, {0, 0, 'N'}, "BM", {0, -1, 'N'}},
        VehicleCase{Vehicle::Bus, {0, 0, 'N'}, "BL", {0, -1, 'E'}},
        VehicleCase{Vehicle::Bus, {0, 0, 'N'}, "BR", {0, -1, 'W'}},
        // F 行：M=前进1+1=2格；L/R=先前进2格再转
        VehicleCase{Vehicle::Bus, {0, 0, 'N'}, "FM", {0, 2, 'N'}},
        VehicleCase{Vehicle::Bus, {0, 0, 'N'}, "FL", {0, 2, 'W'}},
        VehicleCase{Vehicle::Bus, {0, 0, 'N'}, "FR", {0, 2, 'E'}},
        // B&F 行：后退2格；转向换向
        VehicleCase{Vehicle::Bus, {0, 0, 'N'}, "BFM", {0, -2, 'N'}},
        VehicleCase{Vehicle::Bus, {0, 0, 'N'}, "BFL", {0, -2, 'E'}},
        VehicleCase{Vehicle::Bus, {0, 0, 'N'}, "BFR", {0, -2, 'W'}},
        // 补充：FF/BB 切换回原状态
        VehicleCase{Vehicle::Bus, {0, 0, 'N'}, "FFM", {0, 1, 'N'}},
        VehicleCase{Vehicle::Bus, {0, 0, 'N'}, "BBM", {0, 1, 'N'}}),
    VehicleCaseName);
}  // namespace adas