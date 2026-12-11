#pragma once

#include "Executor.hpp"
#include "vehicle/VehicleRules.hpp"

namespace adas
{
// 状态 + 原语 + 槽位流程骨架；车型差异在完整槽位表里，执行时读时查表
class PoseHandler final
{
public:
    PoseHandler(const Pose& pose, const VehicleFacts& facts) noexcept;
    ~PoseHandler() noexcept = default;
    PoseHandler(const PoseHandler&) = delete;
    PoseHandler& operator=(const PoseHandler&) = delete;

public:
    void Run(char cmd) noexcept;
    Pose Query(void) const noexcept;
    Gear GetGear(void) const noexcept;
    Dir GetDir(void) const noexcept;

private:
    int DirSign(void) const noexcept;
    void Move(int step) noexcept;
    void ToggleGear(void) noexcept;
    void ToggleDir(void) noexcept;
    // 模板方法骨架：转向前位移 → 转向 → 转向后位移；槽位量读时查表
    void TurnPipeline(int cmdSign) noexcept;

private:
    Pose pose;
    Gear gear = Gear::Normal;
    Dir dir = Dir::Fwd;
    const VehicleFacts* facts;
};
}  // namespace adas