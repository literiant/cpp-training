#include "Command.hpp"

#include "PoseHandler.hpp"

namespace adas
{
void MoveCommand(PoseHandler& poseHandler)
{
    poseHandler.MoveForward();
}
void TurnLeftCommand(PoseHandler& poseHandler)
{
    poseHandler.TurnLeft();
}
void TurnRightCommand(PoseHandler& poseHandler)
{
    poseHandler.TurnRight();
}
void FastToggleCommand(PoseHandler& poseHandler)
{
    poseHandler.FastToggle();
}
CommandCenter::CommandCenter(void)
{
    commands['M'] = MoveCommand;
    commands['L'] = TurnLeftCommand;
    commands['R'] = TurnRightCommand;
    commands['F'] = FastToggleCommand;
}

void CommandCenter::Execute(char command, PoseHandler& poseHandler) const noexcept
{
    const auto iter = commands.find(command);
    if (iter != commands.end()) {
        iter->second(poseHandler);
    }
}
}  // namespace adas
