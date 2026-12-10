#include "Command.hpp"

#include "core/PoseHandler.hpp"

namespace adas
{
void MoveCommand::operator()(PoseHandler& poseHandler) const noexcept
{
    poseHandler.MoveForward();
}
void TurnLeftCommand::operator()(PoseHandler& poseHandler) const noexcept
{
    poseHandler.TurnLeft();
}
void TurnRightCommand::operator()(PoseHandler& poseHandler) const noexcept
{
    poseHandler.TurnRight();
}
void FastToggleCommand::operator()(PoseHandler& poseHandler) const noexcept
{
    poseHandler.FastToggle();
}
void ReverseToggleCommand::operator()(PoseHandler& poseHandler) const noexcept
{
    poseHandler.ReverseToggle();
}

}  // namespace adas
