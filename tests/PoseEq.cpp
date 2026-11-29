#include "PoseEq.hpp"

#include <tuple>
namespace adas
{
// 重载 Pose 的 == 运算符，方便GTest断言对比Pose对象
bool operator==(const Pose& lhs, const Pose& rhs)
{
    // tie把三个成员打包成tuple，直接比较
    return std::tie(lhs.x, lhs.y, lhs.heading) == std::tie(rhs.x, rhs.y, rhs.heading);
}
}  // namespace adas