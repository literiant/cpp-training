#pragma once

#include <memory>
#include <unordered_map>

namespace adas
{
class PoseHandler;

// 命令接口：只依赖 PoseHandler，不依赖 ExecutorImpl
class ICommand
{
public:
    virtual ~ICommand() = default;
    virtual void DoOperate(PoseHandler& poseHandler) const noexcept = 0;
};

class MoveCommand final : public ICommand
{
public:
    void DoOperate(PoseHandler& poseHandler) const noexcept override;
};

class TurnLeftCommand final : public ICommand
{
public:
    void DoOperate(PoseHandler& poseHandler) const noexcept override;
};

class TurnRightCommand final : public ICommand
{
public:
    void DoOperate(PoseHandler& poseHandler) const noexcept override;
};

class FastToggleCommand final : public ICommand
{
public:
    void DoOperate(PoseHandler& poseHandler) const noexcept override;
};

// 命令中心：负责“字符 -> 命令”的注册与分发
class CommandCenter final
{
public:
    CommandCenter(void);

    // 执行一个字符指令；未知指令直接忽略
    void Execute(char command, PoseHandler& poseHandler) const noexcept;

private:
    std::unordered_map<char, std::unique_ptr<ICommand>> commands;
};
}  // namespace adas
