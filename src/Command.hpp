#pragma once

#include <functional>
#include <unordered_map>
namespace adas
{
class PoseHandler;
// 命令中心：负责“字符 -> 命令”的注册与分发
class CommandCenter final
{
public:
    CommandCenter(void);

    // 执行一个字符指令；未知指令直接忽略
    void Execute(char command, PoseHandler& poseHandler) const noexcept;

private:
    std::unordered_map<char, std::function<void(PoseHandler&)>> commands;
};
}  // namespace adas
