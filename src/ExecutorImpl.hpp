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
    static constexpr int defaultSpeed = 1;
    static constexpr int accelerateSpeed = 2;
    static constexpr int inertia = 1;
    Pose pose;
    int currentSpeed = defaultSpeed;

private:
    // 沿当前朝向前进一格，步长由 speed 决定
    void Move(int speed) noexcept;
    // 切换速度：普通速度 <-> 加速速度
    void SpeedToggle(void) noexcept;
    // 左转（逆时针）：E -> N -> W -> S -> E
    char TurnLeft(char heading) noexcept;
    // 右转（顺时针）：E -> S -> W -> N -> E
    char TurnRight(char heading) noexcept;

    inline bool isFast(void) noexcept
    {
        return currentSpeed > defaultSpeed;
    }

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