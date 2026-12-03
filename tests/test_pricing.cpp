#include <memory>
#include <stdexcept>
#include <vector>

#include <gtest/gtest.h>
#include "courier/PricingStrategy.hpp"

using namespace courier;

namespace {
Parcel parcel(double kg, double km) { return Parcel("P1", "A", "B", "Addr", kg, km); }
}  // namespace

TEST(Pricing, standard_price_formula) {
  StandardPricing pricing;
  ASSERT_NEAR(pricing.price(parcel(2.0, 10.0)), 6.00, 1e-9);  // 3 + 1 + 2
  ASSERT_NEAR(pricing.price(parcel(1.0, 0.0)), 3.50, 1e-9);   // 3 + 0.5 + 0
}

TEST(Pricing, express_price_formula) {
  ExpressPricing pricing;
  ASSERT_NEAR(pricing.price(parcel(2.0, 10.0)), 14.00, 1e-9);  // 6 * 1.5 + 5
}

TEST(Pricing, same_day_price_formula) {
  SameDayPricing pricing;
  ASSERT_NEAR(pricing.price(parcel(2.0, 10.0)), 22.00, 1e-9);  // 6 * 2 + 10
}

TEST(Pricing, same_day_is_limited_to_50_km) {
  SameDayPricing pricing;
  ASSERT_NEAR(pricing.price(parcel(1.0, 50.0)), 37.00, 1e-9);  // exactly at the limit is OK
  ASSERT_THROW(pricing.price(parcel(1.0, 50.5)), std::domain_error);
}

TEST(Pricing, prices_are_rounded_to_cents) {
  StandardPricing pricing;
  // 3 + 0.5*0.333 + 0.2*0.333 = 3.2331 -> 3.23
  ASSERT_NEAR(pricing.price(parcel(0.333, 0.333)), 3.23, 1e-9);
}

TEST(Pricing, strategies_are_interchangeable_through_the_interface) {
  std::vector<std::unique_ptr<PricingStrategy>> strategies;
  strategies.push_back(std::make_unique<StandardPricing>());
  strategies.push_back(std::make_unique<ExpressPricing>());
  strategies.push_back(std::make_unique<SameDayPricing>());

  const Parcel p = parcel(4.0, 20.0);
  double previous = 0.0;
  for (const auto& strategy : strategies) {
    const double price = strategy->price(p);
    ASSERT_TRUE(price > previous);  // each service level costs more than the previous one
    previous = price;
  }
  ASSERT_EQ(strategies[1]->name(), std::string("Express"));
}
