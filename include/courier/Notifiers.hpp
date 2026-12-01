#pragma once

#include <cstddef>
#include <ostream>
#include <string>
#include <vector>

#include "courier/ParcelObserver.hpp"

namespace courier {

// OBSERVER PATTERN: concrete observers.

// Sends a (simulated) message to the recipient on every status change.
// In a real system this would send an SMS or e-mail; here it writes to a stream,
// which also makes it easy to test.
class CustomerNotifier final : public ParcelObserver {
 public:
  explicit CustomerNotifier(std::ostream& out) : out_(out) {}
  void onStatusChanged(const Parcel& parcel, ParcelStatus from, ParcelStatus to) override;
  std::size_t messagesSent() const { return sent_; }

 private:
  std::ostream& out_;
  std::size_t sent_ = 0;
};

// Keeps an audit trail of every transition, e.g. "P1: Created -> Picked up".
class DeliveryLog final : public ParcelObserver {
 public:
  void onStatusChanged(const Parcel& parcel, ParcelStatus from, ParcelStatus to) override;
  const std::vector<std::string>& entries() const { return entries_; }

 private:
  std::vector<std::string> entries_;
};

}  // namespace courier
