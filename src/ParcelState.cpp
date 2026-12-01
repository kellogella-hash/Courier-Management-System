#include "courier/ParcelState.hpp"

namespace courier {

void ParcelState::reject(const std::string& action) const {
  throw InvalidTransition("Cannot " + action + " a parcel whose status is '" +
                          toString(status()) + "'");
}

std::unique_ptr<ParcelState> ParcelState::pickUp() const { reject("pick up"); }
std::unique_ptr<ParcelState> ParcelState::startTransit() const { reject("start transit of"); }
std::unique_ptr<ParcelState> ParcelState::deliver() const { reject("deliver"); }
std::unique_ptr<ParcelState> ParcelState::fail() const { reject("fail"); }

// Created
ParcelStatus CreatedState::status() const { return ParcelStatus::Created; }
std::unique_ptr<ParcelState> CreatedState::pickUp() const { return std::make_unique<PickedUpState>(); }
std::unique_ptr<ParcelState> CreatedState::fail() const { return std::make_unique<FailedState>(); }

// PickedUp
ParcelStatus PickedUpState::status() const { return ParcelStatus::PickedUp; }
std::unique_ptr<ParcelState> PickedUpState::startTransit() const {
  return std::make_unique<InTransitState>();
}
std::unique_ptr<ParcelState> PickedUpState::fail() const { return std::make_unique<FailedState>(); }

// InTransit
ParcelStatus InTransitState::status() const { return ParcelStatus::InTransit; }
std::unique_ptr<ParcelState> InTransitState::deliver() const {
  return std::make_unique<DeliveredState>();
}
std::unique_ptr<ParcelState> InTransitState::fail() const { return std::make_unique<FailedState>(); }

// Terminal states
ParcelStatus DeliveredState::status() const { return ParcelStatus::Delivered; }
ParcelStatus FailedState::status() const { return ParcelStatus::Failed; }

}  // namespace courier
