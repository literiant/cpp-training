#pragma once

#include "Executor.hpp"

namespace adas
{
class PoseHandler final
{
public:
    explicit PoseHandler(const Pose& pose) noexcept;
    ~PoseHandler() noexcept = default;

    PoseHandler(const PoseHandler&) = delete;
    PoseHandler& operator=(const PoseHandler&) = delete;

public:
    // 意图级操作：调用者不需要知道速度等内部细节
    void MoveForward(void) noexcept;  // 沿当前朝向前进
    void TurnLeft(void) noexcept;     // 左转（逆时针）
    void TurnRight(void) noexcept;    // 右转（顺时针）
    void SpeedToggle(void) noexcept;  // 普通速度 <-> 加速速度

    bool isFast(void) const noexcept;
    Pose Query(void) const noexcept;

private:
    // 内部使用：按当前朝向移动 step 格
    void Move(int step) noexcept;

private:
    static constexpr int defaultSpeed = 1;
    static constexpr int accelerateSpeed = 2;
    static constexpr int inertia = 1;

    Pose pose;
    int currentSpeed = defaultSpeed;
};
}  // namespace adas
