#pragma once
#include <Executor.hpp>

namespace adas
{
// 重载 Pose 的 == 运算符，方便GTest断言对比Pose对象
bool operator==(const Pose& lhs, const Pose& rhs);
}  // namespace adas