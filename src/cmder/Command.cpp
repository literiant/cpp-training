#include "Command.hpp"

#include "core/PoseHandler.hpp"

namespace adas
{
// functor 退化为薄壳：字符 → 解释器；规则在 RuleTable 数据里，不在这里
void MoveCommand::operator()(PoseHandler& poseHandler) const noexcept
{
    poseHandler.Run('M');
}
void TurnLeftCommand::operator()(PoseHandler& poseHandler) const noexcept
{
    poseHandler.Run('L');
}
void TurnRightCommand::operator()(PoseHandler& poseHandler) const noexcept
{
    poseHandler.Run('R');
}
void FastToggleCommand::operator()(PoseHandler& poseHandler) const noexcept
{
    poseHandler.Run('F');
}
void ReverseToggleCommand::operator()(PoseHandler& poseHandler) const noexcept
{
    poseHandler.Run('B');
}

}  // namespace adas