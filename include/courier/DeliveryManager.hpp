#pragma once

#include <memory>
#include <string>
#include <vector>

#include "courier/AssignmentStrategy.hpp"
#include "courier/Courier.hpp"
#include "courier/Parcel.hpp"
#include "courier/ParcelObserver.hpp"
#include "courier/PricingStrategy.hpp"

namespace courier {

// The single entry point to the system (a FACADE over the other classes).
//
// It owns all couriers and parcels, creates couriers through CourierFactory,
// uses the current PricingStrategy and AssignmentStrategy, and attaches the
// registered observers to every parcel. It keeps the courier load bookkeeping
// consistent with the parcel lifecycle (a delivered or failed parcel frees
// its courier).
//
// Unknown ids throw std::out_of_range.
class DeliveryManager {
 public:
  DeliveryManager();  // Standard pricing + least-loaded assignment
  DeliveryManager(std::unique_ptr<PricingStrategy> pricing,
                  std::unique_ptr<AssignmentStrategy> assignment);

  // Strategies can be swapped at runtime
  void setPricingStrategy(std::unique_ptr<PricingStrategy> pricing);
  void setAssignmentStrategy(std::unique_ptr<AssignmentStrategy> assignment);
  const PricingStrategy& pricingStrategy() const { return *pricing_; }
  const AssignmentStrategy& assignmentStrategy() const { return *assignment_; }

  // Observers are attached to existing and future parcels (non-owning)
  void addObserver(ParcelObserver* observer);

  // Couriers get ids C1, C2, ...; type is "bike", "van" or "drone"
  const Courier& addCourier(const std::string& type, const std::string& name);

  // Parcels get ids P1, P2, ...
  const Parcel& createParcel(const std::string& sender, const std::string& recipient,
                             const std::string& address, double weightKg, double distanceKm);

  // Picks a courier with the current strategy. Returns nullptr (and leaves the
  // parcel unassigned) if no courier can take it.
  const Courier* assign(const std::string& parcelId);

  // Lifecycle; pick-up requires an assigned courier
  void pickUp(const std::string& parcelId);
  void startTransit(const std::string& parcelId);
  void deliver(const std::string& parcelId);
  void fail(const std::string& parcelId, const std::string& reason);

  double quote(const std::string& parcelId) const;

  // Read-only queries
  const Parcel& parcel(const std::string& parcelId) const;
  const Courier& courier(const std::string& courierId) const;
  std::vector<const Parcel*> parcels() const;
  std::vector<const Courier*> couriers() const;

 private:
  Parcel& findParcel(const std::string& parcelId);
  Courier& findCourier(const std::string& courierId);
  void releaseCourier(const Parcel& parcel);

  std::unique_ptr<PricingStrategy> pricing_;
  std::unique_ptr<AssignmentStrategy> assignment_;
  std::vector<std::unique_ptr<Courier>> couriers_;
  std::vector<std::unique_ptr<Parcel>> parcels_;
  std::vector<ParcelObserver*> observers_;
  int nextCourierNumber_ = 1;
  int nextParcelNumber_ = 1;
};

}  // namespace courier
