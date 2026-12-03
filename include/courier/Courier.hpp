#pragma once

#include <cstddef>
#include <string>
#include <vector>

#include "courier/Parcel.hpp"

namespace courier {

enum class VehicleType { Bike, Van, Drone };

/**
 * @brief Converts an enumeration value to a readable name.
 * @param type Requested vehicle type or vehicle name.
 * @return Human-readable name.
 */
std::string toString(VehicleType type);

// Abstract courier. Concrete couriers differ only in their vehicle limits,
// which they provide by overriding the pure virtual functions below.
// Couriers are created through CourierFactory.
/** @brief Base class for delivery vehicles and their parcel loads. */
class Courier {
 public:
  /**
   * @brief Constructs a courier with the supplied identity.
   * @param id Unique object identifier.
   * @param name Courier name.
   */
  Courier(std::string id, std::string name);
  /**
   * @brief Destroys the polymorphic object.
   */
  virtual ~Courier() = default;

  /**
   * @brief Provides the unique identifier.
   * @return Read-only reference to the identifier.
   */
  const std::string& id() const { return id_; }
  /**
   * @brief Returns the name of this object.
   * @return Read-only reference to the courier name.
   */
  const std::string& name() const { return name_; }

  /**
   * @brief Identifies the courier vehicle type.
   * @return Vehicle type.
   */
  virtual VehicleType vehicle() const = 0;
  /**
   * @brief Reports the maximum supported parcel weight.
   * @return Weight limit in kilograms.
   */
  virtual double maxParcelWeightKg() const = 0;
  /**
   * @brief Reports the maximum supported delivery distance.
   * @return Distance limit in kilometers.
   */
  virtual double maxDistanceKm() const = 0;
  /**
   * @brief Reports the nominal travel speed.
   * @return Speed in kilometers per hour.
   */
  virtual double speedKmh() const = 0;
  /**
   * @brief Reports the maximum simultaneous parcel load.
   * @return Maximum parcel count.
   */
  virtual std::size_t capacity() const = 0;  // parcels carried at the same time

  // True if the parcel is within the vehicle's limits and there is free capacity.
  /**
   * @brief Checks vehicle limits and available capacity for a parcel.
   * @param parcel Parcel being processed.
   * @return True if the parcel can be carried; otherwise false.
   */
  bool canCarry(const Parcel& parcel) const;
  /**
   * @brief Estimates travel time for a parcel.
   * @param parcel Parcel being processed.
   * @return Estimated duration in hours.
   */
  double estimatedHours(const Parcel& parcel) const;

  // Load bookkeeping
  /**
   * @brief Reports the current courier load.
   * @return Number of carried parcels.
   */
  std::size_t load() const { return parcelIds_.size(); }
  /**
   * @brief Provides the identifiers of carried parcels.
   * @return Read-only reference to parcel identifiers.
   */
  const std::vector<std::string>& parcelIds() const { return parcelIds_; }
  /**
   * @brief Adds a parcel identifier to the courier load.
   * @param parcelId Identifier of the parcel.
   */
  void addParcel(const std::string& parcelId);     // throws std::logic_error if full
  /**
   * @brief Removes a parcel identifier from the courier load.
   * @param parcelId Identifier of the parcel.
   * @return True if removed; false if not carried.
   */
  bool removeParcel(const std::string& parcelId);  // false if it was not carried

 private:
  std::string id_;
  std::string name_;
  std::vector<std::string> parcelIds_;
};

/** @brief Represents a bicycle courier. */
class BikeCourier final : public Courier {
 public:
  using Courier::Courier;
  /**
   * @brief Identifies the courier vehicle type.
   * @return Vehicle type.
   */
  VehicleType vehicle() const override { return VehicleType::Bike; }
  /**
   * @brief Reports the maximum supported parcel weight.
   * @return Weight limit in kilograms.
   */
  double maxParcelWeightKg() const override { return 5.0; }
  /**
   * @brief Reports the maximum supported delivery distance.
   * @return Distance limit in kilometers.
   */
  double maxDistanceKm() const override { return 15.0; }
  /**
   * @brief Reports the nominal travel speed.
   * @return Speed in kilometers per hour.
   */
  double speedKmh() const override { return 15.0; }
  /**
   * @brief Reports the maximum simultaneous parcel load.
   * @return Maximum parcel count.
   */
  std::size_t capacity() const override { return 3; }
};

/** @brief Represents a van courier. */
class VanCourier final : public Courier {
 public:
  using Courier::Courier;
  /**
   * @brief Identifies the courier vehicle type.
   * @return Vehicle type.
   */
  VehicleType vehicle() const override { return VehicleType::Van; }
  /**
   * @brief Reports the maximum supported parcel weight.
   * @return Weight limit in kilograms.
   */
  double maxParcelWeightKg() const override { return 500.0; }
  /**
   * @brief Reports the maximum supported delivery distance.
   * @return Distance limit in kilometers.
   */
  double maxDistanceKm() const override { return 500.0; }
  /**
   * @brief Reports the nominal travel speed.
   * @return Speed in kilometers per hour.
   */
  double speedKmh() const override { return 60.0; }
  /**
   * @brief Reports the maximum simultaneous parcel load.
   * @return Maximum parcel count.
   */
  std::size_t capacity() const override { return 30; }
};

/** @brief Represents a drone courier. */
class DroneCourier final : public Courier {
 public:
  using Courier::Courier;
  /**
   * @brief Identifies the courier vehicle type.
   * @return Vehicle type.
   */
  VehicleType vehicle() const override { return VehicleType::Drone; }
  /**
   * @brief Reports the maximum supported parcel weight.
   * @return Weight limit in kilograms.
   */
  double maxParcelWeightKg() const override { return 2.0; }
  /**
   * @brief Reports the maximum supported delivery distance.
   * @return Distance limit in kilometers.
   */
  double maxDistanceKm() const override { return 10.0; }
  /**
   * @brief Reports the nominal travel speed.
   * @return Speed in kilometers per hour.
   */
  double speedKmh() const override { return 80.0; }
  /**
   * @brief Reports the maximum simultaneous parcel load.
   * @return Maximum parcel count.
   */
  std::size_t capacity() const override { return 1; }
};

}  // namespace courier
