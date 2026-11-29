#pragma once

#include "Executor.hpp"

namespace adas
{
class ExecutorImpl final : public Executor
{
public:
    explicit ExecutorImpl(const Pose& pose) noexcept;
    ~ExecutorImpl() noexcept = default;

    ExecutorImpl(const ExecutorImpl&) = delete;
    ExecutorImpl& operator=(const ExecutorImpl&) = delete;

public:
    void Execute(const std::string& command) noexcept override;
    Pose Query(void) const noexcept override;

private:
    // 沿当前朝向前进一格，步长由 currentSpeed 决定
    void Move(void) noexcept;
    // 切换速度：普通速度 <-> 加速速度
    void SpeedToggle(void) noexcept;

private:
    static constexpr int defaultSpeed = 1;
    static constexpr int accelerateSpeed = 2;

    Pose pose;
    int currentSpeed = defaultSpeed;

private:
    class ICommand
    {
    public:
        virtual ~ICommand() = default;
        virtual void DoOperate(ExecutorImpl& executor) const noexcept = 0;
    };  // class ICommand
    class MoveCommand final : public ICommand
    {
    public:
        void DoOperate(ExecutorImpl& executor) const noexcept override;
    };  // class MoveCommand
    class TurnLeftCommand final : public ICommand
    {
    public:
        void DoOperate(ExecutorImpl& executor) const noexcept override;
    };  // class TurnLeftCommand
    class TurnRightCommand final : public ICommand
    {
    public:
        void DoOperate(ExecutorImpl& executor) const noexcept override;
    };  // class TurnRightCommand
    class FastToggleCommand final : public ICommand
    {
    public:
        void DoOperate(ExecutorImpl& executor) const noexcept override;
    };
};  // class ExecutorImpl
}  // namespace adas