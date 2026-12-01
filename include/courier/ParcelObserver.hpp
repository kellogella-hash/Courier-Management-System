#pragma once

#include "courier/ParcelStatus.hpp"

namespace courier {

class Parcel;

// OBSERVER PATTERN: the observer interface.
//
// Anything that wants to react to a parcel's status changes (customer
// notifications, logging, statistics, ...) implements this interface and
// attaches itself to a Parcel. The Parcel does not know the concrete types.
class ParcelObserver {
 public:
  virtual ~ParcelObserver() = default;
  virtual void onStatusChanged(const Parcel& parcel, ParcelStatus from, ParcelStatus to) = 0;
};

}  // namespace courier
