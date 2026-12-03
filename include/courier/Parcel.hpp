#pragma once

#include <memory>
#include <string>
#include <vector>

#include "courier/ParcelObserver.hpp"
#include "courier/ParcelState.hpp"
#include "courier/ParcelStatus.hpp"

namespace courier {

// A parcel to be delivered.
//
// - It is the CONTEXT of the State pattern: status changes are delegated to
//   its current ParcelState object.
// - It is the SUBJECT of the Observer pattern: attached observers are told
//   about every successful status change.
/** @brief Represents a shipment and manages its lifecycle. */
class Parcel {
 public:
  /**
   * @brief Constructs a parcel with its initial state.
   * @param id Unique object identifier.
   * @param sender Sender name.
   * @param recipient Recipient name.
   * @param address Delivery address.
   * @param weightKg Parcel weight in kilograms.
   * @param distanceKm Delivery distance in kilometers.
   */
  Parcel(std::string id, std::string sender, std::string recipient, std::string address,
         double weightKg, double distanceKm);

  // Data
  /**
   * @brief Provides the unique identifier.
   * @return Read-only reference to the identifier.
   */
  const std::string& id() const { return id_; }
  /**
   * @brief Provides the sender name.
   * @return Read-only reference to the sender name.
   */
  const std::string& sender() const { return sender_; }
  /**
   * @brief Provides the recipient name.
   * @return Read-only reference to the recipient name.
   */
  const std::string& recipient() const { return recipient_; }
  /**
   * @brief Provides the delivery address.
   * @return Read-only reference to the address.
   */
  const std::string& address() const { return address_; }
  /**
   * @brief Reports parcel weight.
   * @return Weight in kilograms.
   */
  double weightKg() const { return weightKg_; }
  /**
   * @brief Reports delivery distance.
   * @return Distance in kilometers.
   */
  double distanceKm() const { return distanceKm_; }

  // Lifecycle (State pattern). Illegal actions throw InvalidTransition and
  // leave the parcel unchanged.
  /**
   * @brief Reports the current lifecycle status.
   * @return Parcel status.
   */
  ParcelStatus status() const;
  /**
   * @brief Performs the pickup transition.
   */
  void pickUp();
  /**
   * @brief Performs the transition to in-transit status.
   */
  void startTransit();
  /**
   * @brief Performs the transition to delivered status.
   */
  void deliver();
  /**
   * @brief Performs the transition to failed status.
   * @param reason Description of the delivery failure.
   */
  void fail(const std::string& reason);
  /**
   * @brief Provides the recorded failure reason.
   * @return Read-only reference to the failure reason.
   */
  const std::string& failureReason() const { return failureReason_; }

  // Courier assignment (only allowed once, while the parcel is still Created)
  /**
   * @brief Records a courier assignment while the parcel is created.
   * @param courierId Identifier of the courier.
   */
  void assignCourier(const std::string& courierId);
  /**
   * @brief Checks whether a courier is assigned.
   * @return True if a courier identifier is recorded.
   */
  bool isAssigned() const { return !courierId_.empty(); }
  /**
   * @brief Provides the assigned courier identifier.
   * @return Read-only reference to the identifier, empty if unassigned.
   */
  const std::string& courierId() const { return courierId_; }

  // Observers (non-owning: an observer must outlive the parcels it watches)
  /**
   * @brief Registers a non-owning parcel observer.
   * @param observer Non-owning observer pointer; observer must remain alive while registered.
   */
  void attach(ParcelObserver* observer);
  /**
   * @brief Unregisters a parcel observer.
   * @param observer Non-owning observer pointer; observer must remain alive while registered.
   */
  void detach(ParcelObserver* observer);

 private:
  /**
   * @brief Installs the next state and notifies registered observers.
   * @param next Owning pointer to the next lifecycle state.
   */
  void changeState(std::unique_ptr<ParcelState> next);

  std::string id_;
  std::string sender_;
  std::string recipient_;
  std::string address_;
  double weightKg_;
  double distanceKm_;
  std::string courierId_;
  std::string failureReason_;
  std::unique_ptr<ParcelState> state_;
  std::vector<ParcelObserver*> observers_;
};

}  // namespace courier
