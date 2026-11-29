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
    class MoveCommand final
    {
    public:
        void DoOperate(ExecutorImpl& executor) const noexcept
        {
            executor.Move();
        }
    };  // class MoveCommand
};  // class ExecutorImpl
}  // namespace adas