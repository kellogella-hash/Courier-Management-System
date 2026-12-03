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
/** @brief Sends customer notifications when parcel status changes. */
class CustomerNotifier final : public ParcelObserver {
 public:
  /**
   * @brief Constructs a simulated customer notifier.
   * @param out Output stream that must outlive the notifier.
   */
  explicit CustomerNotifier(std::ostream& out) : out_(out) {}
  /**
   * @brief Handles a successful parcel status transition.
   * @param parcel Parcel being processed.
   * @param from Previous parcel status.
   * @param to New parcel status.
   */
  void onStatusChanged(const Parcel& parcel, ParcelStatus from, ParcelStatus to) override;
  /**
   * @brief Reports the number of simulated notifications sent.
   * @return Notification count.
   */
  std::size_t messagesSent() const { return sent_; }

 private:
  std::ostream& out_;
  std::size_t sent_ = 0;
};

// Keeps an audit trail of every transition, e.g. "P1: Created -> Picked up".
/** @brief Records parcel status changes. */
class DeliveryLog final : public ParcelObserver {
 public:
  /**
   * @brief Handles a successful parcel status transition.
   * @param parcel Parcel being processed.
   * @param from Previous parcel status.
   * @param to New parcel status.
   */
  void onStatusChanged(const Parcel& parcel, ParcelStatus from, ParcelStatus to) override;
  /**
   * @brief Provides the recorded delivery audit trail.
   * @return Read-only reference to log entries.
   */
  const std::vector<std::string>& entries() const { return entries_; }

 private:
  std::vector<std::string> entries_;
};

}  // namespace courier
