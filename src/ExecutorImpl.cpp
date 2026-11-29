#include "ExecutorImpl.hpp"

#include <memory>
#include <new>
namespace adas
{
Executor* Executor::NewExecutor(const Pose& pose) noexcept
{
    return new (std::nothrow) ExecutorImpl(pose);
}

ExecutorImpl::ExecutorImpl(const Pose& pose) noexcept : pose(pose)
{
}

void ExecutorImpl::Move(int speed) noexcept
{
    // 按当前朝向移动一格，步长由 currentSpeed 决定
    switch (pose.heading) {
    case 'N':
        pose.y += speed;
        break;
    case 'S':
        pose.y -= speed;
        break;
    case 'E':
        pose.x += speed;
        break;
    case 'W':
        pose.x -= speed;
        break;
    default:
        break;
    }
}
// 左转（逆时针）：E -> N -> W -> S -> E
char ExecutorImpl::TurnLeft(char heading) noexcept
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
char ExecutorImpl::TurnRight(char heading) noexcept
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
void ExecutorImpl::SpeedToggle(void) noexcept
{
    currentSpeed = (currentSpeed == defaultSpeed) ? accelerateSpeed : defaultSpeed;
}

void ExecutorImpl::MoveCommand::DoOperate(ExecutorImpl& executor) const noexcept
{
    executor.Move(executor.currentSpeed);
}

void ExecutorImpl::TurnLeftCommand::DoOperate(ExecutorImpl& executor) const noexcept
{
    if (executor.isFast()) {
        executor.Move(inertia);
    }
    executor.pose.heading = executor.TurnLeft(executor.pose.heading);
}

void ExecutorImpl::TurnRightCommand::DoOperate(ExecutorImpl& executor) const noexcept
{
    if (executor.isFast()) {
        executor.Move(inertia);
    }
    executor.pose.heading = executor.TurnRight(executor.pose.heading);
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
