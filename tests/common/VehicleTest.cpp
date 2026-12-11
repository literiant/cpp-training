#include "common/VehicleTest.hpp"

#include <memory>

#include "common/PoseEq.hpp"

namespace adas
{
// 唯一一份测试逻辑：对所有车型、所有数据行通用
TEST_P(VehicleTest, should_match_expected_pose)
{
    const auto& c = GetParam();
    std::unique_ptr<Executor> executor(Executor::NewExecutor(c.start, c.vehicle));
    executor->Execute(c.cmds);
    ASSERT_EQ(c.expect, executor->Query());
}
}  // namespace adas