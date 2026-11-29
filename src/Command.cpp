#include "Command.hpp"

#include "PoseHandler.hpp"

namespace adas
{
void MoveCommand::DoOperate(PoseHandler& poseHandler) const noexcept
{
    poseHandler.MoveForward();
}

void TurnLeftCommand::DoOperate(PoseHandler& poseHandler) const noexcept
{
    poseHandler.TurnLeft();
}

void TurnRightCommand::DoOperate(PoseHandler& poseHandler) const noexcept
{
    poseHandler.TurnRight();
}

void FastToggleCommand::DoOperate(PoseHandler& poseHandler) const noexcept
{
    poseHandler.SpeedToggle();
}

CommandCenter::CommandCenter(void)
{
    commands['M'] = std::make_unique<MoveCommand>();
    commands['L'] = std::make_unique<TurnLeftCommand>();
    commands['R'] = std::make_unique<TurnRightCommand>();
    commands['F'] = std::make_unique<FastToggleCommand>();
}

void CommandCenter::Execute(char command, PoseHandler& poseHandler) const noexcept
{
    const auto iter = commands.find(command);
    if (iter != commands.end()) {
        iter->second->DoOperate(poseHandler);
    }
}
}  // namespace adas
