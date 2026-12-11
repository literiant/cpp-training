#include "common/VehicleTest.hpp"

namespace adas
{
// 跑车（课件65页正交表）：4状态(Normal/B/F/B&F) × 3指令(M/L/R)
// Normal: M=前进2；L/R=先转再前进1 | B: 反向且转向换向 | F: M=4格，转向前后各1格
INSTANTIATE_TEST_SUITE_P(Sport, VehicleTest,
    testing::Values(
        // Normal 行
        VehicleCase{Vehicle::Sport, {0, 0, 'N'}, "M", {0, 2, 'N'}},
        VehicleCase{Vehicle::Sport, {0, 0, 'N'}, "L", {-1, 0, 'W'}},
        VehicleCase{Vehicle::Sport, {0, 0, 'N'}, "R", {1, 0, 'E'}},
        // B 行：M=后退2；L→右转再后退1、R→左转再后退1
        VehicleCase{Vehicle::Sport, {0, 0, 'N'}, "BM", {0, -2, 'N'}},
        VehicleCase{Vehicle::Sport, {0, 0, 'N'}, "BL", {-1, 0, 'E'}},
        VehicleCase{Vehicle::Sport, {0, 0, 'N'}, "BR", {1, 0, 'W'}},
        // F 行：M=前进4；L/R=前进1→转→再前进1
        VehicleCase{Vehicle::Sport, {0, 0, 'N'}, "FM", {0, 4, 'N'}},
        VehicleCase{Vehicle::Sport, {0, 0, 'N'}, "FL", {-1, 1, 'W'}},
        VehicleCase{Vehicle::Sport, {0, 0, 'N'}, "FR", {1, 1, 'E'}},
        // B&F 行：M=后退4；L/R=后退1→换向转→再后退1
        VehicleCase{Vehicle::Sport, {0, 0, 'N'}, "BFM", {0, -4, 'N'}},
        VehicleCase{Vehicle::Sport, {0, 0, 'N'}, "BFL", {-1, -1, 'E'}},
        VehicleCase{Vehicle::Sport, {0, 0, 'N'}, "BFR", {1, -1, 'W'}},
        // 补充：FF/BB 切换回原状态
        VehicleCase{Vehicle::Sport, {0, 0, 'N'}, "FFM", {0, 2, 'N'}},
        VehicleCase{Vehicle::Sport, {0, 0, 'N'}, "BBM", {0, 2, 'N'}}),
    VehicleCaseName);
}  // namespace adas