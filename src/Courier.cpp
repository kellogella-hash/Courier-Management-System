#include "courier/Courier.hpp"

#include <algorithm>
#include <stdexcept>
#include <utility>

namespace courier {

std::string toString(VehicleType type) {
  switch (type) {
    case VehicleType::Bike:
      return "Bike";
    case VehicleType::Van:
      return "Van";
    case VehicleType::Drone:
      return "Drone";
  }
  return "Unknown";
}

Courier::Courier(std::string id, std::string name) : id_(std::move(id)), name_(std::move(name)) {
  if (id_.empty()) throw std::invalid_argument("Courier id must not be empty");
  if (name_.empty()) throw std::invalid_argument("Courier name must not be empty");
}

bool Courier::canCarry(const Parcel& parcel) const {
  return parcel.weightKg() <= maxParcelWeightKg() && parcel.distanceKm() <= maxDistanceKm() &&
         load() < capacity();
}

double Courier::estimatedHours(const Parcel& parcel) const {
  return parcel.distanceKm() / speedKmh();
}

void Courier::addParcel(const std::string& parcelId) {
  if (load() >= capacity()) {
    throw std::logic_error("Courier " + name_ + " is already at full capacity");
  }
  if (std::find(parcelIds_.begin(), parcelIds_.end(), parcelId) != parcelIds_.end()) {
    throw std::logic_error("Courier " + name_ + " already carries parcel " + parcelId);
  }
  parcelIds_.push_back(parcelId);
}

bool Courier::removeParcel(const std::string& parcelId) {
  auto it = std::find(parcelIds_.begin(), parcelIds_.end(), parcelId);
  if (it == parcelIds_.end()) return false;
  parcelIds_.erase(it);
  return true;
}

}  // namespace courier
