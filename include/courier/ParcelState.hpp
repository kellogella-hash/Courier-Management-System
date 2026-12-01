#pragma once

#include <memory>
#include <stdexcept>
#include <string>

#include "courier/ParcelStatus.hpp"

namespace courier {

// Thrown when an action is not allowed in the parcel's current state.
class InvalidTransition : public std::logic_error {
 public:
  using std::logic_error::logic_error;
};

// STATE PATTERN
//
// Each concrete state knows which actions are legal from it. A legal action
// returns the next state; an illegal one throws InvalidTransition. The Parcel
// (the "context") only delegates, so it contains no if/switch on its status,
// and adding a new state does not require touching the Parcel class.
class ParcelState {
 public:
  virtual ~ParcelState() = default;

  virtual ParcelStatus status() const = 0;

  // Defaults reject the action; concrete states override what they allow.
  virtual std::unique_ptr<ParcelState> pickUp() const;
  virtual std::unique_ptr<ParcelState> startTransit() const;
  virtual std::unique_ptr<ParcelState> deliver() const;
  virtual std::unique_ptr<ParcelState> fail() const;

 protected:
  [[noreturn]] void reject(const std::string& action) const;
};

// Created -> PickedUp, or Failed
class CreatedState final : public ParcelState {
 public:
  ParcelStatus status() const override;
  std::unique_ptr<ParcelState> pickUp() const override;
  std::unique_ptr<ParcelState> fail() const override;
};

// PickedUp -> InTransit, or Failed
class PickedUpState final : public ParcelState {
 public:
  ParcelStatus status() const override;
  std::unique_ptr<ParcelState> startTransit() const override;
  std::unique_ptr<ParcelState> fail() const override;
};

// InTransit -> Delivered, or Failed
class InTransitState final : public ParcelState {
 public:
  ParcelStatus status() const override;
  std::unique_ptr<ParcelState> deliver() const override;
  std::unique_ptr<ParcelState> fail() const override;
};

// Terminal state: no further transitions.
class DeliveredState final : public ParcelState {
 public:
  ParcelStatus status() const override;
};

// Terminal state: no further transitions.
class FailedState final : public ParcelState {
 public:
  ParcelStatus status() const override;
};

}  // namespace courier
