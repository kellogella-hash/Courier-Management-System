#include "courier/AssignmentStrategy.hpp"

namespace courier {

Courier* LeastLoadedAssignment::choose(const Parcel& parcel,
                                       const std::vector<Courier*>& couriers) const {
  Courier* best = nullptr;
  double bestRatio = 0.0;
  for (Courier* courier : couriers) {
    if (courier == nullptr || !courier->canCarry(parcel)) continue;
    const double ratio =
        static_cast<double>(courier->load()) / static_cast<double>(courier->capacity());
    if (best == nullptr || ratio < bestRatio) {
      best = courier;
      bestRatio = ratio;
    }
  }
  return best;
}

Courier* FastestDeliveryAssignment::choose(const Parcel& parcel,
                                           const std::vector<Courier*>& couriers) const {
  Courier* best = nullptr;
  double bestHours = 0.0;
  for (Courier* courier : couriers) {
    if (courier == nullptr || !courier->canCarry(parcel)) continue;
    const double hours = courier->estimatedHours(parcel);
    if (best == nullptr || hours < bestHours) {
      best = courier;
      bestHours = hours;
    }
  }
  return best;
}

}  // namespace courier
