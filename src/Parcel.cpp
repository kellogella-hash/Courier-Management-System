#include "courier/Parcel.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>

namespace courier {

Parcel::Parcel(std::string id, std::string sender, std::string recipient, std::string address,
               double weightKg, double distanceKm)
    : id_(std::move(id)),
      sender_(std::move(sender)),
      recipient_(std::move(recipient)),
      address_(std::move(address)),
      weightKg_(weightKg),
      distanceKm_(distanceKm),
      state_(std::make_unique<CreatedState>()) {
  if (id_.empty()) throw std::invalid_argument("Parcel id must not be empty");
  if (recipient_.empty()) throw std::invalid_argument("Recipient must not be empty");
  if (address_.empty()) throw std::invalid_argument("Address must not be empty");
  // Reject non-finite and invalid numeric values.
if (!std::isfinite(weightKg_) || weightKg_ <= 0.0)
    throw std::invalid_argument("Parcel weight must be finite and positive");

if (!std::isfinite(distanceKm_) || distanceKm_ < 0.0)
    throw std::invalid_argument("Distance must be finite and non-negative");
      }

ParcelStatus Parcel::status() const { return state_->status(); }

void Parcel::pickUp() { changeState(state_->pickUp()); }

void Parcel::startTransit() { changeState(state_->startTransit()); }

void Parcel::deliver() { changeState(state_->deliver()); }

void Parcel::fail(const std::string& reason) {
  auto next = state_->fail();  // throws first if failing is not allowed
  failureReason_ = reason;
  changeState(std::move(next));
}

void Parcel::assignCourier(const std::string& courierId) {
  if (courierId.empty()) throw std::invalid_argument("Courier id must not be empty");
  if (isAssigned()) {
    throw std::logic_error("Parcel " + id_ + " is already assigned to courier " + courierId_);
  }
  if (status() != ParcelStatus::Created) {
    throw std::logic_error("Parcel " + id_ + " can only be assigned while it is Created");
  }
  courierId_ = courierId;
}

void Parcel::attach(ParcelObserver* observer) {
  if (observer == nullptr) return;
  if (std::find(observers_.begin(), observers_.end(), observer) == observers_.end()) {
    observers_.push_back(observer);
  }
}

void Parcel::detach(ParcelObserver* observer) {
  observers_.erase(std::remove(observers_.begin(), observers_.end(), observer), observers_.end());
}

void Parcel::changeState(std::unique_ptr<ParcelState> next) {
  const ParcelStatus from = status();
  state_ = std::move(next);
  const ParcelStatus to = status();
  for (ParcelObserver* observer : observers_) {
    observer->onStatusChanged(*this, from, to);
  }
}

}  // namespace courier
