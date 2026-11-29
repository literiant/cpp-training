#include "PoseHandler.hpp"

namespace adas
{
namespace
{
// 左转（逆时针）：E -> N -> W -> S -> E
char TurnLeftHeading(char heading) noexcept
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
char TurnRightHeading(char heading) noexcept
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

PoseHandler::PoseHandler(const Pose& pose) noexcept : pose(pose)
{
}

void PoseHandler::MoveForward(void) noexcept
{
    Move(currentSpeed);
}

void PoseHandler::Move(int step) noexcept
{
    switch (pose.heading) {
    case 'N':
        pose.y += step;
        break;
    case 'S':
        pose.y -= step;
        break;
    case 'E':
        pose.x += step;
        break;
    case 'W':
        pose.x -= step;
        break;
    default:
        break;
    }
}

void PoseHandler::TurnLeft(void) noexcept
{
    // 加速状态下有惯性：先沿原朝向前移一个单位，再转向
    if (isFast()) {
        Move(inertia);
    }
    pose.heading = TurnLeftHeading(pose.heading);
}

void PoseHandler::TurnRight(void) noexcept
{
    // 加速状态下有惯性：先沿原朝向前移一个单位，再转向
    if (isFast()) {
        Move(inertia);
    }
    pose.heading = TurnRightHeading(pose.heading);
}

void PoseHandler::SpeedToggle(void) noexcept
{
    currentSpeed = (currentSpeed == defaultSpeed) ? accelerateSpeed : defaultSpeed;
}

bool PoseHandler::isFast(void) const noexcept
{
    return currentSpeed > defaultSpeed;
}

Pose PoseHandler::Query(void) const noexcept
{
    return pose;
}
}  // namespace adas
