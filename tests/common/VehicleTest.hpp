#pragma once

#include <gtest/gtest.h>

#include <ostream>
#include <string>

#include "Executor.hpp"

namespace adas
{
// DDT 参数行：车型 + 起点 + 指令串 + 期望pose（数据与逻辑分离）
struct VehicleCase {
    Vehicle vehicle;
    Pose start;
    std::string cmds;
    Pose expect;
};

// 共享 fixture：逻辑只有一份 TEST_P（见 VehicleTest.cpp），各车型 cpp 只提供数据行
class VehicleTest : public testing::TestWithParam<VehicleCase> {};

// 参数命名：把数据行变成语义测试名（如 FM_from_E_3），恢复"名字即文档"
inline std::string VehicleCaseName(const testing::TestParamInfo<VehicleCase>& info)
{
    const auto& c = info.param;
    const std::string cmds = c.cmds.empty() ? "init" : c.cmds;
    return cmds + "_from_" + c.start.heading + "_" + std::to_string(info.index);
}

// 失败打印：以 given/when/then 形式输出整行，恢复失败定位
inline void PrintTo(const VehicleCase& c, std::ostream* os)
{
    *os << "given vehicle=" << static_cast<int>(c.vehicle) << " start=(" << c.start.x << ", " << c.start.y << ", "
        << c.start.heading << ") when cmds=\"" << c.cmds << "\" then expect=(" << c.expect.x << ", " << c.expect.y
        << ", " << c.expect.heading << ")";
}
}  // namespace adas