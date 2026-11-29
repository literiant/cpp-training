#include "ExecutorImpl.hpp"

#include <memory>
#include <new>
namespace adas
{
namespace
{
// 左转（逆时针）：E -> N -> W -> S -> E
char TurnLeft(char heading) noexcept
{
    switch (heading) {
    case 'E':
        return 'N';
    case 'N':
        return 'W';
    case 'W':
        return 'S';
    case 'S':
        return 'E';
    default:
        return heading;
    }
}

// 右转（顺时针）：E -> S -> W -> N -> E
char TurnRight(char heading) noexcept
{
    switch (heading) {
    case 'E':
        return 'S';
    case 'S':
        return 'W';
    case 'W':
        return 'N';
    case 'N':
        return 'E';
    default:
        return heading;
    }
}
}  // namespace

Executor* Executor::NewExecutor(const Pose& pose) noexcept
{
    return new (std::nothrow) ExecutorImpl(pose);
}

ExecutorImpl::ExecutorImpl(const Pose& pose) noexcept : pose(pose)
{
}

void ExecutorImpl::Move(void) noexcept
{
    // 按当前朝向移动一格，步长由 currentSpeed 决定
    switch (pose.heading) {
    case 'N':
        pose.y += currentSpeed;
        break;
    case 'S':
        pose.y -= currentSpeed;
        break;
    case 'E':
        pose.x += currentSpeed;
        break;
    case 'W':
        pose.x -= currentSpeed;
        break;
    default:
        break;
    }
}

void ExecutorImpl::SpeedToggle(void) noexcept
{
    currentSpeed = (currentSpeed == defaultSpeed) ? accelerateSpeed : defaultSpeed;
}

void ExecutorImpl::MoveCommand::DoOperate(ExecutorImpl& executor) const noexcept
{
    executor.Move();
}

void ExecutorImpl::TurnLeftCommand::DoOperate(ExecutorImpl& executor) const noexcept
{
    executor.pose.heading = TurnLeft(executor.pose.heading);
}

void ExecutorImpl::TurnRightCommand::DoOperate(ExecutorImpl& executor) const noexcept
{
    executor.pose.heading = TurnRight(executor.pose.heading);
}
void ExecutorImpl::FastToggleCommand::DoOperate(ExecutorImpl& executor) const noexcept
{
    executor.SpeedToggle();
}
void ExecutorImpl::Execute(const std::string& commands) noexcept
{
    for (const auto command : commands) {
        std::unique_ptr<ICommand> cmder;
        if ('M' == command) {
            cmder = std::make_unique<MoveCommand>();
        } else if ('L' == command) {
            cmder = std::make_unique<TurnLeftCommand>();
        } else if ('R' == command) {
            cmder = std::make_unique<TurnRightCommand>();
        } else if ('F' == command) {
            cmder = std::make_unique<FastToggleCommand>();
        } else {
            continue;
        }
        cmder->DoOperate(*this);
    }
}

Pose ExecutorImpl::Query() const noexcept
{
    return pose;
}
}  // namespace adas
