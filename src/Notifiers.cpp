#include "courier/Notifiers.hpp"

#include "courier/Parcel.hpp"

namespace courier {

void CustomerNotifier::onStatusChanged(const Parcel& parcel, ParcelStatus /*from*/,
                                       ParcelStatus to) {
  out_ << "  [message to " << parcel.recipient() << "] Your parcel " << parcel.id()
       << " is now: " << toString(to);
  if (to == ParcelStatus::Failed && !parcel.failureReason().empty()) {
    out_ << " (" << parcel.failureReason() << ")";
  }
  out_ << '\n';
  ++sent_;
}

void DeliveryLog::onStatusChanged(const Parcel& parcel, ParcelStatus from, ParcelStatus to) {
  entries_.push_back(parcel.id() + ": " + toString(from) + " -> " + toString(to));
}

}  // namespace courier
