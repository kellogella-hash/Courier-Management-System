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
/** @brief Interface for interchangeable courier assignment policies. */
class AssignmentStrategy {
 public:
  /**
   * @brief Destroys the polymorphic object.
   */
  virtual ~AssignmentStrategy() = default;
  /**
   * @brief Returns the name of this object.
   * @return Display name of the strategy.
   */
  virtual std::string name() const = 0;
  /**
   * @brief Selects an eligible courier without modifying the parcel or couriers.
   * @param parcel Parcel being processed.
   * @param couriers Candidate couriers, supplied as non-owning pointers.
   * @return Non-owning pointer to the selected courier, or nullptr if none qualifies.
   */
  virtual Courier* choose(const Parcel& parcel, const std::vector<Courier*>& couriers) const = 0;
};

// Spreads work evenly: picks the courier with the lowest load / capacity ratio.
/** @brief Selects an eligible courier with the lowest load ratio. */
class LeastLoadedAssignment final : public AssignmentStrategy {
 public:
  /**
   * @brief Returns the name of this object.
   * @return Display name of the strategy.
   */
  std::string name() const override { return "Least loaded"; }
  /**
   * @brief Selects an eligible courier without modifying the parcel or couriers.
   * @param parcel Parcel being processed.
   * @param couriers Candidate couriers, supplied as non-owning pointers.
   * @return Non-owning pointer to the selected courier, or nullptr if none qualifies.
   */
  Courier* choose(const Parcel& parcel, const std::vector<Courier*>& couriers) const override;
};

// Minimises delivery time: picks the courier with the shortest estimated trip.
/** @brief Selects an eligible courier with the shortest estimated delivery time. */
class FastestDeliveryAssignment final : public AssignmentStrategy {
 public:
  /**
   * @brief Returns the name of this object.
   * @return Display name of the strategy.
   */
  std::string name() const override { return "Fastest delivery"; }
  /**
   * @brief Selects an eligible courier without modifying the parcel or couriers.
   * @param parcel Parcel being processed.
   * @param couriers Candidate couriers, supplied as non-owning pointers.
   * @return Non-owning pointer to the selected courier, or nullptr if none qualifies.
   */
  Courier* choose(const Parcel& parcel, const std::vector<Courier*>& couriers) const override;
};

}  // namespace courier
