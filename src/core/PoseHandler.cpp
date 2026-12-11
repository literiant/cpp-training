#include "core/PoseHandler.hpp"

namespace adas
{
namespace
{
// 朝向环 E->N->W->S（左转=+1）
char Rotate(char heading, int steps) noexcept
{
    static const char cycle[4] = {'E', 'N', 'W', 'S'};
    int idx = 0;
    for (int i = 0; i < 4; ++i) {
        if (cycle[i] == heading) {
            idx = i;
            break;
        }
    }
    idx = (idx + steps) % 4;
    if (idx < 0) {
        idx += 4;
    }
    return cycle[idx];
}
}  // namespace

PoseHandler::PoseHandler(const Pose& pose, const VehicleFacts& facts) noexcept : pose(pose), facts(&facts)
{
}

int PoseHandler::DirSign(void) const noexcept
{
    return (dir == Dir::Fwd) ? 1 : -1;
}

void PoseHandler::Run(char cmd) noexcept
{
    switch (cmd) {
    case 'M':
        Move(facts->moveAmount.at(gear) * DirSign());
        break;
    case 'L':
        TurnPipeline(+1);
        break;
    case 'R':
        TurnPipeline(-1);
        break;
    case 'F':
        ToggleGear();
        break;
    case 'B':
        ToggleDir();
        break;
    default:
        break;
    }
}

void PoseHandler::TurnPipeline(int cmdSign) noexcept
{
    // 槽位1：转向前位移（读时查表，无缓存）
    Move(facts->turnPre.at(gear) * DirSign());
    // 槽位2：转向（所有车型倒车时均换向，课件65页正交表 B/B&F 行）
    const int turnSign = (dir == Dir::Rev) ? -1 : 1;
    pose.heading = Rotate(pose.heading, cmdSign * turnSign);
    // 槽位3：转向后位移
    Move(facts->turnPost.at(gear) * DirSign());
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
void PoseHandler::ToggleGear(void) noexcept
{
    gear = (gear == Gear::Normal) ? Gear::Fast : Gear::Normal;
}
void PoseHandler::ToggleDir(void) noexcept
{
    dir = (dir == Dir::Fwd) ? Dir::Rev : Dir::Fwd;
}
Pose PoseHandler::Query(void) const noexcept
{
    return pose;
}
Gear PoseHandler::GetGear(void) const noexcept
{
    return gear;
}
Dir PoseHandler::GetDir(void) const noexcept
{
    return dir;
}
}  // namespace adas