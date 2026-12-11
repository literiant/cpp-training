#include "vehicle/VehicleRules.hpp"

namespace adas
{
namespace
{

VehicleFacts BuildNormal()
{
    VehicleFacts f;
    f.moveAmount = {{Gear::Normal, 1}, {Gear::Fast, 2}};
    f.turnPre = {{Gear::Normal, 0}, {Gear::Fast, 1}};
    f.turnPost = {{Gear::Normal, 0}, {Gear::Fast, 0}};
    return f;
}

VehicleFacts BuildBus()
{
    VehicleFacts f;
    f.moveAmount = {{Gear::Normal, 1}, {Gear::Fast, 2}};
    f.turnPre = {{Gear::Normal, 1}, {Gear::Fast, 2}};
    f.turnPost = {{Gear::Normal, 0}, {Gear::Fast, 0}};
    return f;
}

VehicleFacts BuildSport()
{
    VehicleFacts f;
    f.moveAmount = {{Gear::Normal, 2}, {Gear::Fast, 4}};
    f.turnPre = {{Gear::Normal, 0}, {Gear::Fast, 1}};
    f.turnPost = {{Gear::Normal, 1}, {Gear::Fast, 1}};
    return f;
}
}  // namespace

const VehicleFacts& FactsFor(Vehicle vehicle) noexcept
{
    static const VehicleFacts normal = BuildNormal();
    static const VehicleFacts bus = BuildBus();
    static const VehicleFacts sport = BuildSport();
    switch (vehicle) {
    case Vehicle::Bus:
        return bus;
    case Vehicle::Sport:
        return sport;
    default:
        return normal;
    }
}
}  // namespace adas