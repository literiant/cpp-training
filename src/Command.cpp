#include "Command.hpp"

#include "PoseHandler.hpp"

namespace adas
{
class MoveCommand final
{
public:
    void operator()(PoseHandler& poseHandler) const noexcept
    {
        poseHandler.MoveForward();
    }
};
class TurnLeftCommand final
{
public:
    void operator()(PoseHandler& poseHandler) const noexcept
    {
        poseHandler.TurnLeft();
    }
};
class TurnRightCommand final
{
public:
    void operator()(PoseHandler& poseHandler) const noexcept
    {
        poseHandler.TurnRight();
    }
};
class FastToggleCommand final
{
public:
    void operator()(PoseHandler& poseHandler) const noexcept
    {
        poseHandler.FastToggle();
    }
};
class ReverseToggleCommand final
{
public:
    void operator()(PoseHandler& poseHandler) const noexcept
    {
        poseHandler.ReverseToggle();
    }
};
CommandCenter::CommandCenter(void)
{
    commands['M'] = MoveCommand{};
    commands['L'] = TurnLeftCommand{};
    commands['R'] = TurnRightCommand{};
    commands['F'] = FastToggleCommand{};
    commands['B'] = ReverseToggleCommand{};
}

void CommandCenter::Execute(char command, PoseHandler& poseHandler) const noexcept
{
    const auto iter = commands.find(command);
    if (iter != commands.end()) {
        iter->second(poseHandler);
    }
}
}  // namespace adas
