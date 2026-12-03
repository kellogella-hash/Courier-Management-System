#pragma once

#include <string>

#include "courier/Parcel.hpp"

namespace courier {

// STRATEGY PATTERN: interchangeable pricing algorithms.
//
// DeliveryManager holds a PricingStrategy and can swap it at runtime
// (e.g. switch the whole shop to express pricing) without any if/else on a
// "pricing mode" flag. Each algorithm is a small class that is tested on its own.
/** @brief Interface for interchangeable parcel pricing strategies. */
class PricingStrategy {
 public:
  /**
   * @brief Destroys the polymorphic object.
   */
  virtual ~PricingStrategy() = default;
  /**
   * @brief Returns the name of this object.
   * @return Display name of the strategy.
   */
  virtual std::string name() const = 0;
  /**
   * @brief Calculates the delivery price using this pricing policy.
   * @param parcel Parcel being processed.
   * @return Price in euros, rounded to cents.
   */
  virtual double price(const Parcel& parcel) const = 0;  // EUR, rounded to cents
};

// 3.00 EUR base + 0.50 EUR/kg + 0.20 EUR/km
/** @brief Calculates standard delivery charges. */
class StandardPricing final : public PricingStrategy {
 public:
 /** @brief Fixed base fee for standard delivery. */
  static constexpr double kBaseFee = 3.0;
  /** @brief Additional delivery charge per kilogram. */
  static constexpr double kPerKg = 0.5;
  /** @brief Additional delivery charge per kilometre. */
  static constexpr double kPerKm = 0.2;

  /**
   * @brief Returns the name of this object.
   * @return Display name of the strategy.
   */
  std::string name() const override { return "Standard"; }
  /**
   * @brief Calculates the delivery price using this pricing policy.
   * @param parcel Parcel being processed.
   * @return Price in euros, rounded to cents.
   */
  double price(const Parcel& parcel) const override;
};

// Standard price x 1.5 + 5.00 EUR priority fee
/** @brief Calculates express delivery charges. */
class ExpressPricing final : public PricingStrategy {
 public:
  /**
   * @brief Returns the name of this object.
   * @return Display name of the strategy.
   */
  std::string name() const override { return "Express"; }
  /**
   * @brief Calculates the delivery price using this pricing policy.
   * @param parcel Parcel being processed.
   * @return Price in euros, rounded to cents.
   */
  double price(const Parcel& parcel) const override;

 private:
  StandardPricing standard_;
};

// Standard price x 2 + 10.00 EUR; only available up to 50 km
// (throws std::domain_error beyond that).
/** @brief Calculates pricing for same-day parcel deliveries. */
class SameDayPricing final : public PricingStrategy {
 public:
  /** @brief Maximum distance in kilometres for same-day delivery. */
  static constexpr double kMaxDistanceKm = 50.0;

  /**
   * @brief Returns the name of this object.
   * @return Display name of the strategy.
   */
  std::string name() const override { return "Same-day"; }
  /**
   * @brief Calculates the delivery price using this pricing policy.
   * @param parcel Parcel being processed.
   * @return Price in euros, rounded to cents.
   */
  double price(const Parcel& parcel) const override;

 private:
  StandardPricing standard_;
};

}  // namespace courier
