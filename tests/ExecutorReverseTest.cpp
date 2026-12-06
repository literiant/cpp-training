#include <gtest/gtest.h>

#include <memory>

#include "Executor.hpp"
#include "PoseEq.hpp"

namespace adas
{
// ===== 倒车状态（B）=====

TEST(ExecutorReverseTest, should_return_x_minus_1_given_status_is_reverse_command_is_M_and_facing_is_E)
{
    // given
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'E'}));

    // when
    executor->Execute("BM");

    // then：沿反方向后退一格，朝向不变
    const Pose target{-1, 0, 'E'};
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorReverseTest, should_return_facing_s_given_status_is_reverse_command_is_L_and_facing_is_E)
{
    // given：倒车状态下 L 相当于右转
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'E'}));

    // when
    executor->Execute("BL");

    // then：位置不变，朝向 E -> S
    const Pose target{0, 0, 'S'};
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorReverseTest, should_return_facing_n_given_status_is_reverse_command_is_R_and_facing_is_E)
{
    // given：倒车状态下 R 相当于左转
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'E'}));

    // when
    executor->Execute("BR");

    // then：位置不变，朝向 E -> N
    const Pose target{0, 0, 'N'};
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorReverseTest, should_return_y_plus_1_given_status_is_reverse_canceled_command_is_M_and_facing_is_N)
{
    // given：B 再次按下，倒车状态取消
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'N'}));

    // when
    executor->Execute("BBM");

    // then：恢复普通前进
    const Pose target{0, 1, 'N'};
    ASSERT_EQ(target, executor->Query());
}

// ===== 倒车 + 加速叠加（B 与 F）=====

TEST(ExecutorReverseFastTest, should_return_x_minus_2_given_status_is_reverse_and_fast_command_is_M_and_facing_is_E)
{
    // given
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'E'}));

    // when：倒车且加速时，M 后退两格
    executor->Execute("BFM");

    // then
    const Pose target{-2, 0, 'E'};
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorReverseFastTest, should_return_x_minus_1_and_facing_s_given_status_is_reverse_and_fast_command_is_L_and_facing_is_E)
{
    // given
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'E'}));

    // when：先后退一格，再按倒车方向右转
    executor->Execute("BFL");

    // then
    const Pose target{-1, 0, 'S'};
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorReverseFastTest, should_return_x_minus_1_and_facing_n_given_status_is_reverse_and_fast_command_is_R_and_facing_is_E)
{
    // given
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'E'}));

    // when：先后退一格，再按倒车方向左转
    executor->Execute("BFR");

    // then
    const Pose target{-1, 0, 'N'};
    ASSERT_EQ(target, executor->Query());
}
}  // namespace adas
