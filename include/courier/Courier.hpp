#pragma once

#include <cstddef>
#include <string>
#include <vector>

#include "courier/Parcel.hpp"

namespace courier {

enum class VehicleType { Bike, Van, Drone };

std::string toString(VehicleType type);

// Abstract courier. Concrete couriers differ only in their vehicle limits,
// which they provide by overriding the pure virtual functions below.
// Couriers are created through CourierFactory.
class Courier {
 public:
  Courier(std::string id, std::string name);
  virtual ~Courier() = default;

  const std::string& id() const { return id_; }
  const std::string& name() const { return name_; }

  virtual VehicleType vehicle() const = 0;
  virtual double maxParcelWeightKg() const = 0;
  virtual double maxDistanceKm() const = 0;
  virtual double speedKmh() const = 0;
  virtual std::size_t capacity() const = 0;  // parcels carried at the same time

  // True if the parcel is within the vehicle's limits and there is free capacity.
  bool canCarry(const Parcel& parcel) const;
  double estimatedHours(const Parcel& parcel) const;

  // Load bookkeeping
  std::size_t load() const { return parcelIds_.size(); }
  const std::vector<std::string>& parcelIds() const { return parcelIds_; }
  void addParcel(const std::string& parcelId);     // throws std::logic_error if full
  bool removeParcel(const std::string& parcelId);  // false if it was not carried

 private:
  std::string id_;
  std::string name_;
  std::vector<std::string> parcelIds_;
};

class BikeCourier final : public Courier {
 public:
  using Courier::Courier;
  VehicleType vehicle() const override { return VehicleType::Bike; }
  double maxParcelWeightKg() const override { return 5.0; }
  double maxDistanceKm() const override { return 15.0; }
  double speedKmh() const override { return 15.0; }
  std::size_t capacity() const override { return 3; }
};

class VanCourier final : public Courier {
 public:
  using Courier::Courier;
  VehicleType vehicle() const override { return VehicleType::Van; }
  double maxParcelWeightKg() const override { return 500.0; }
  double maxDistanceKm() const override { return 500.0; }
  double speedKmh() const override { return 60.0; }
  std::size_t capacity() const override { return 30; }
};

class DroneCourier final : public Courier {
 public:
  using Courier::Courier;
  VehicleType vehicle() const override { return VehicleType::Drone; }
  double maxParcelWeightKg() const override { return 2.0; }
  double maxDistanceKm() const override { return 10.0; }
  double speedKmh() const override { return 80.0; }
  std::size_t capacity() const override { return 1; }
};

}  // namespace courier
