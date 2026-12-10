#pragma once
#include <functional>
#include <list>
#include <string>
#include <unordered_map>

#include "Command.hpp"
namespace adas
{
class CmderFactory final
{
public:
    CmderFactory(void) noexcept = default;
    ~CmderFactory(void) noexcept = default;
    CmderFactory(const CmderFactory&) noexcept = delete;
    CmderFactory& operator=(const CmderFactory&) noexcept = delete;

public:
    std::list<std::function<void(PoseHandler&)>> GetCmders(const std::string& commands) const noexcept;

private:
    const std::unordered_map<char, std::function<void(PoseHandler&)>> cmderMap{
        {'M', MoveCommand()},       {'L', TurnLeftCommand()},      {'R', TurnRightCommand()},
        {'F', FastToggleCommand()}, {'B', ReverseToggleCommand()},
    };
};
}  // namespace adas
