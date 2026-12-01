#include "courier/ParcelStatus.hpp"

namespace courier {

std::string toString(ParcelStatus status) {
  switch (status) {
    case ParcelStatus::Created:
      return "Created";
    case ParcelStatus::PickedUp:
      return "Picked up";
    case ParcelStatus::InTransit:
      return "In transit";
    case ParcelStatus::Delivered:
      return "Delivered";
    case ParcelStatus::Failed:
      return "Failed";
  }
  return "Unknown";
}

}  // namespace courier
