#include "ExecutorImpl.hpp"

#include <algorithm>
#include <functional>
#include <new>

#include "cmder/CmderFactory.hpp"
#include "common/Singleton.hpp"

namespace adas
{
Executor* Executor::NewExecutor(const Pose& pose, Vehicle vehicle) noexcept
{
    return new (std::nothrow) ExecutorImpl(pose, vehicle);
}

ExecutorImpl::ExecutorImpl(const Pose& pose, Vehicle vehicle) noexcept : poseHandler(pose, FactsFor(vehicle))
{
}

void ExecutorImpl::Execute(const std::string& commands) noexcept
{
    const auto cmders = Singleton<CmderFactory>::Instance().GetCmders(commands);

    std::for_each(
        cmders.begin(), cmders.end(),
        [this](const Cmder& cmder) noexcept { cmder(poseHandler); });
}

Pose ExecutorImpl::Query() const noexcept
{
    return poseHandler.Query();
}
}  // namespace adas
