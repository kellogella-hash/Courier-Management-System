#include "courier/CourierFactory.hpp"

#include <algorithm>
#include <cctype>
#include <stdexcept>
#include <utility>

namespace courier {

std::unique_ptr<Courier> CourierFactory::create(VehicleType type, std::string id,
                                                std::string name) {
  switch (type) {
    case VehicleType::Bike:
      return std::make_unique<BikeCourier>(std::move(id), std::move(name));
    case VehicleType::Van:
      return std::make_unique<VanCourier>(std::move(id), std::move(name));
    case VehicleType::Drone:
      return std::make_unique<DroneCourier>(std::move(id), std::move(name));
  }
  throw std::invalid_argument("Unknown vehicle type");
}

std::unique_ptr<Courier> CourierFactory::create(const std::string& type, std::string id,
                                                std::string name) {
  return create(parseVehicleType(type), std::move(id), std::move(name));
}

VehicleType CourierFactory::parseVehicleType(const std::string& text) {
  std::string lower = text;
  std::transform(lower.begin(), lower.end(), lower.begin(),
                 [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
  if (lower == "bike" || lower == "bicycle") return VehicleType::Bike;
  if (lower == "van") return VehicleType::Van;
  if (lower == "drone") return VehicleType::Drone;
  throw std::invalid_argument("Unknown courier type '" + text + "' (expected bike, van or drone)");
}

}  // namespace courier
