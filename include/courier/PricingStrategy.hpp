#pragma once

#include <string>

#include "courier/Parcel.hpp"

namespace courier {

// STRATEGY PATTERN: interchangeable pricing algorithms.
//
// DeliveryManager holds a PricingStrategy and can swap it at runtime
// (e.g. switch the whole shop to express pricing) without any if/else on a
// "pricing mode" flag. Each algorithm is a small class that is tested on its own.
class PricingStrategy {
 public:
  virtual ~PricingStrategy() = default;
  virtual std::string name() const = 0;
  virtual double price(const Parcel& parcel) const = 0;  // EUR, rounded to cents
};

// 3.00 EUR base + 0.50 EUR/kg + 0.20 EUR/km
class StandardPricing final : public PricingStrategy {
 public:
  static constexpr double kBaseFee = 3.0;
  static constexpr double kPerKg = 0.5;
  static constexpr double kPerKm = 0.2;

  std::string name() const override { return "Standard"; }
  double price(const Parcel& parcel) const override;
};

// Standard price x 1.5 + 5.00 EUR priority fee
class ExpressPricing final : public PricingStrategy {
 public:
  std::string name() const override { return "Express"; }
  double price(const Parcel& parcel) const override;

 private:
  StandardPricing standard_;
};

// Standard price x 2 + 10.00 EUR; only available up to 50 km
// (throws std::domain_error beyond that).
class SameDayPricing final : public PricingStrategy {
 public:
  static constexpr double kMaxDistanceKm = 50.0;

  std::string name() const override { return "Same-day"; }
  double price(const Parcel& parcel) const override;

 private:
  StandardPricing standard_;
};

}  // namespace courier
