#include "courier/PricingStrategy.hpp"

#include <cmath>
#include <stdexcept>

namespace courier {

namespace {
double roundToCents(double amount) { return std::round(amount * 100.0) / 100.0; }
}  // namespace

double StandardPricing::price(const Parcel& parcel) const {
  return roundToCents(kBaseFee + kPerKg * parcel.weightKg() + kPerKm * parcel.distanceKm());
}

double ExpressPricing::price(const Parcel& parcel) const {
  return roundToCents(standard_.price(parcel) * 1.5 + 5.0);
}

double SameDayPricing::price(const Parcel& parcel) const {
  if (parcel.distanceKm() > kMaxDistanceKm) {
    throw std::domain_error("Same-day delivery is only available up to 50 km");
  }
  return roundToCents(standard_.price(parcel) * 2.0 + 10.0);
}

}  // namespace courier
