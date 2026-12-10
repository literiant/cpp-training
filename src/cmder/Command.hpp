#pragma once

namespace adas
{
class PoseHandler;

// 命令函数对象：每个字符指令对应一个类，重载 operator()
class MoveCommand final
{
public:
    void operator()(PoseHandler& poseHandler) const noexcept;
};

class TurnLeftCommand final
{
public:
    void operator()(PoseHandler& poseHandler) const noexcept;
};

class TurnRightCommand final
{
public:
    void operator()(PoseHandler& poseHandler) const noexcept;
};

class FastToggleCommand final
{
public:
    void operator()(PoseHandler& poseHandler) const noexcept;
};

class ReverseToggleCommand final
{
public:
    void operator()(PoseHandler& poseHandler) const noexcept;
};
}  // namespace adas
