#pragma once

#include <string>
#include <vector>

#include "courier/Courier.hpp"
#include "courier/Parcel.hpp"

namespace courier {

// STRATEGY PATTERN: interchangeable algorithms for choosing a courier.
//
// choose() returns the best courier that can carry the parcel, or nullptr if
// none of them can. It does not modify anything; DeliveryManager performs the
// actual assignment.
class AssignmentStrategy {
 public:
  virtual ~AssignmentStrategy() = default;
  virtual std::string name() const = 0;
  virtual Courier* choose(const Parcel& parcel, const std::vector<Courier*>& couriers) const = 0;
};

// Spreads work evenly: picks the courier with the lowest load / capacity ratio.
class LeastLoadedAssignment final : public AssignmentStrategy {
 public:
  std::string name() const override { return "Least loaded"; }
  Courier* choose(const Parcel& parcel, const std::vector<Courier*>& couriers) const override;
};

// Minimises delivery time: picks the courier with the shortest estimated trip.
class FastestDeliveryAssignment final : public AssignmentStrategy {
 public:
  std::string name() const override { return "Fastest delivery"; }
  Courier* choose(const Parcel& parcel, const std::vector<Courier*>& couriers) const override;
};

}  // namespace courier
