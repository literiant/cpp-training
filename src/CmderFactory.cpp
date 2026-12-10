#include "CmderFactory.hpp"
namespace adas
{
CommandList CmderFactory::GetCmders(const std::string& commands) const noexcept
{
    CommandList cmders;
    for (const auto cmd : commands) {
        const auto it = cmderMap.find(cmd);
        if (it != cmderMap.end()) {
            cmders.push_back(it->second);
        }
    }
    return cmders;
}
}  // namespace adas