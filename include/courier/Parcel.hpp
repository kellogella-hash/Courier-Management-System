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
class Parcel {
 public:
  Parcel(std::string id, std::string sender, std::string recipient, std::string address,
         double weightKg, double distanceKm);

  // Data
  const std::string& id() const { return id_; }
  const std::string& sender() const { return sender_; }
  const std::string& recipient() const { return recipient_; }
  const std::string& address() const { return address_; }
  double weightKg() const { return weightKg_; }
  double distanceKm() const { return distanceKm_; }

  // Lifecycle (State pattern). Illegal actions throw InvalidTransition and
  // leave the parcel unchanged.
  ParcelStatus status() const;
  void pickUp();
  void startTransit();
  void deliver();
  void fail(const std::string& reason);
  const std::string& failureReason() const { return failureReason_; }

  // Courier assignment (only allowed once, while the parcel is still Created)
  void assignCourier(const std::string& courierId);
  bool isAssigned() const { return !courierId_.empty(); }
  const std::string& courierId() const { return courierId_; }

  // Observers (non-owning: an observer must outlive the parcels it watches)
  void attach(ParcelObserver* observer);
  void detach(ParcelObserver* observer);

 private:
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
