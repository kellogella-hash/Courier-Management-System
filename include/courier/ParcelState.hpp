#pragma once

#include <memory>
#include <stdexcept>
#include <string>

#include "courier/ParcelStatus.hpp"

namespace courier {

// Thrown when an action is not allowed in the parcel's current state.
/** @brief Exception raised when a parcel action is not permitted. */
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
/** @brief Interface defining parcel lifecycle transitions. */
class ParcelState {
 public:
  /**
   * @brief Destroys the polymorphic object.
   */
  virtual ~ParcelState() = default;

  /**
   * @brief Reports the current lifecycle status.
   * @return Parcel status.
   */
  virtual ParcelStatus status() const = 0;

  // Defaults reject the action; concrete states override what they allow.
  /**
   * @brief Performs the pickup transition.
   * @return Owning pointer to the next state if the transition is permitted.
   */
  virtual std::unique_ptr<ParcelState> pickUp() const;
  /**
   * @brief Performs the transition to in-transit status.
   * @return Owning pointer to the next state if the transition is permitted.
   */
  virtual std::unique_ptr<ParcelState> startTransit() const;
  /**
   * @brief Performs the transition to delivered status.
   * @return Owning pointer to the next state if the transition is permitted.
   */
  virtual std::unique_ptr<ParcelState> deliver() const;
  /**
   * @brief Performs the transition to failed status.
   * @return Owning pointer to the next state if the transition is permitted.
   */
  virtual std::unique_ptr<ParcelState> fail() const;

 protected:
  /**
   * @brief Rejects an action that is illegal in the current state.
   * @param action Name of the rejected action.
   */
  [[noreturn]] void reject(const std::string& action) const;
};

// Created -> PickedUp, or Failed
/** @brief Represents a newly created parcel. */
class CreatedState final : public ParcelState {
 public:
  /**
   * @brief Reports the current lifecycle status.
   * @return Parcel status.
   */
  ParcelStatus status() const override;
  /**
   * @brief Performs the pickup transition.
   * @return Owning pointer to the next state if the transition is permitted.
   */
  std::unique_ptr<ParcelState> pickUp() const override;
  /**
   * @brief Performs the transition to failed status.
   * @return Owning pointer to the next state if the transition is permitted.
   */
  std::unique_ptr<ParcelState> fail() const override;
};

// PickedUp -> InTransit, or Failed
/** @brief Represents a parcel collected by a courier. */
class PickedUpState final : public ParcelState {
 public:
  /**
   * @brief Reports the current lifecycle status.
   * @return Parcel status.
   */
  ParcelStatus status() const override;
  /**
   * @brief Performs the transition to in-transit status.
   * @return Owning pointer to the next state if the transition is permitted.
   */
  std::unique_ptr<ParcelState> startTransit() const override;
  /**
   * @brief Performs the transition to failed status.
   * @return Owning pointer to the next state if the transition is permitted.
   */
  std::unique_ptr<ParcelState> fail() const override;
};

// InTransit -> Delivered, or Failed
/** @brief Represents a parcel being transported. */
class InTransitState final : public ParcelState {
 public:
  /**
   * @brief Reports the current lifecycle status.
   * @return Parcel status.
   */
  ParcelStatus status() const override;
  /**
   * @brief Performs the transition to delivered status.
   * @return Owning pointer to the next state if the transition is permitted.
   */
  std::unique_ptr<ParcelState> deliver() const override;
  /**
   * @brief Performs the transition to failed status.
   * @return Owning pointer to the next state if the transition is permitted.
   */
  std::unique_ptr<ParcelState> fail() const override;
};

// Terminal state: no further transitions.
/** @brief Represents a successfully delivered parcel. */
class DeliveredState final : public ParcelState {
 public:
  /**
   * @brief Reports the current lifecycle status.
   * @return Parcel status.
   */
  ParcelStatus status() const override;
};

// Terminal state: no further transitions.
/** @brief Represents a failed delivery. */
class FailedState final : public ParcelState {
 public:
  /**
   * @brief Reports the current lifecycle status.
   * @return Parcel status.
   */
  ParcelStatus status() const override;
};

}  // namespace courier
