#pragma once

#include "CmderFactory.hpp"
#include "Executor.hpp"
#include "PoseHandler.hpp"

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
    PoseHandler poseHandler;    // 状态：由 PoseHandler 持有并修改
    CmderFactory cmderFactory;  // 命令系统：由 CmderFactory 解析出命令对象列表
};
}  // namespace adas
