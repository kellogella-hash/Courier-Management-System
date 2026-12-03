#pragma once

#include "courier/ParcelStatus.hpp"

namespace courier {

class Parcel;

// OBSERVER PATTERN: the observer interface.
//
// Anything that wants to react to a parcel's status changes (customer
// notifications, logging, statistics, ...) implements this interface and
// attaches itself to a Parcel. The Parcel does not know the concrete types.
/** @brief Interface for observers of parcel status changes. */
class ParcelObserver {
 public:
  /**
   * @brief Destroys the polymorphic object.
   */
  virtual ~ParcelObserver() = default;
  /**
   * @brief Handles a successful parcel status transition.
   * @param parcel Parcel being processed.
   * @param from Previous parcel status.
   * @param to New parcel status.
   */
  virtual void onStatusChanged(const Parcel& parcel, ParcelStatus from, ParcelStatus to) = 0;
};

}  // namespace courier
