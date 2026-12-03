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
/** @brief Coordinates parcel creation, assignment and delivery operations. */
class DeliveryManager {
 public:
  /**
   * @brief Constructs the delivery facade with default pricing and assignment strategies.
   */
  DeliveryManager();  // Standard pricing + least-loaded assignment
  /**
   * @brief Constructs the delivery facade with the supplied strategies.
   * @param pricing Owning pointer to the pricing strategy.
   * @param assignment Owning pointer to the assignment strategy.
   */
  DeliveryManager(std::unique_ptr<PricingStrategy> pricing,
                  std::unique_ptr<AssignmentStrategy> assignment);

  // Strategies can be swapped at runtime
  /**
   * @brief Replaces the active pricing policy.
   * @param pricing Owning pointer to the pricing strategy.
   */
  void setPricingStrategy(std::unique_ptr<PricingStrategy> pricing);
  /**
   * @brief Replaces the active courier selection policy.
   * @param assignment Owning pointer to the assignment strategy.
   */
  void setAssignmentStrategy(std::unique_ptr<AssignmentStrategy> assignment);
  /**
   * @brief Provides the active pricing policy.
   * @return Read-only reference to the pricing strategy.
   */
  const PricingStrategy& pricingStrategy() const { return *pricing_; }
  /**
   * @brief Provides the active assignment policy.
   * @return Read-only reference to the assignment strategy.
   */
  const AssignmentStrategy& assignmentStrategy() const { return *assignment_; }

  // Observers are attached to existing and future parcels (non-owning)
  /**
   * @brief Registers a non-owning observer for existing and future parcels.
   * @param observer Non-owning observer pointer; observer must remain alive while registered.
   */
  void addObserver(ParcelObserver* observer);

  // Couriers get ids C1, C2, ...; type is "bike", "van" or "drone"
  /**
   * @brief Creates and stores a courier with a generated identifier.
   * @param type Requested vehicle type or vehicle name.
   * @param name Courier name.
   * @return Read-only reference to the stored courier.
   */
  const Courier& addCourier(const std::string& type, const std::string& name);

  // Parcels get ids P1, P2, ...
  /**
   * @brief Creates and stores a parcel with a generated identifier.
   * @param sender Sender name.
   * @param recipient Recipient name.
   * @param address Delivery address.
   * @param weightKg Parcel weight in kilograms.
   * @param distanceKm Delivery distance in kilometers.
   * @return Read-only reference to the stored parcel.
   */
  const Parcel& createParcel(const std::string& sender, const std::string& recipient,
                             const std::string& address, double weightKg, double distanceKm);

  // Picks a courier with the current strategy. Returns nullptr (and leaves the
  // parcel unassigned) if no courier can take it.
  /**
   * @brief Selects and assigns a suitable courier using the active strategy.
   * @param parcelId Identifier of the parcel.
   * @return Non-owning pointer to the selected courier, or nullptr if unavailable.
   */
  const Courier* assign(const std::string& parcelId);

  // Lifecycle; pick-up requires an assigned courier
  /**
   * @brief Performs the pickup transition.
   * @param parcelId Identifier of the parcel.
   */
  void pickUp(const std::string& parcelId);
  /**
   * @brief Performs the transition to in-transit status.
   * @param parcelId Identifier of the parcel.
   */
  void startTransit(const std::string& parcelId);
  /**
   * @brief Performs the transition to delivered status.
   * @param parcelId Identifier of the parcel.
   */
  void deliver(const std::string& parcelId);
  /**
   * @brief Performs the transition to failed status.
   * @param parcelId Identifier of the parcel.
   * @param reason Description of the delivery failure.
   */
  void fail(const std::string& parcelId, const std::string& reason);

  /**
   * @brief Calculates the price using the active pricing policy.
   * @param parcelId Identifier of the parcel.
   * @return Delivery price in euros.
   */
  double quote(const std::string& parcelId) const;

  // Read-only queries
  /**
   * @brief Looks up a parcel by identifier.
   * @param parcelId Identifier of the parcel.
   * @return Read-only reference to the stored parcel.
   */
  const Parcel& parcel(const std::string& parcelId) const;
  /**
   * @brief Looks up a courier by identifier.
   * @param courierId Identifier of the courier.
   * @return Read-only reference to the stored courier.
   */
  const Courier& courier(const std::string& courierId) const;
  /**
   * @brief Lists all stored parcels.
   * @return Vector of non-owning pointers to read-only parcels.
   */
  std::vector<const Parcel*> parcels() const;
  /**
   * @brief Lists all stored couriers.
   * @return Vector of non-owning pointers to read-only couriers.
   */
  std::vector<const Courier*> couriers() const;

 private:
  /**
   * @brief Looks up a mutable parcel by identifier.
   * @param parcelId Identifier of the parcel.
   * @return Reference to the stored parcel.
   */
  Parcel& findParcel(const std::string& parcelId);
  /**
   * @brief Looks up a mutable courier by identifier.
   * @param courierId Identifier of the courier.
   * @return Reference to the stored courier.
   */
  Courier& findCourier(const std::string& courierId);
  /**
   * @brief Releases the courier load associated with a parcel.
   * @param parcel Parcel being processed.
   */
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
