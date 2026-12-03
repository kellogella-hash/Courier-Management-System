#include <memory>
#include <vector>

#include <gtest/gtest.h>
#include "courier/AssignmentStrategy.hpp"
#include "courier/CourierFactory.hpp"

using namespace courier;

namespace {
struct Fleet {
  std::unique_ptr<Courier> bike = CourierFactory::create(VehicleType::Bike, "C1", "Anna");
  std::unique_ptr<Courier> van = CourierFactory::create(VehicleType::Van, "C2", "Bence");
  std::unique_ptr<Courier> drone = CourierFactory::create(VehicleType::Drone, "C3", "Dora");
  std::vector<Courier*> all() const { return {bike.get(), van.get(), drone.get()}; }
};
}  // namespace

TEST(Assignment, least_loaded_prefers_the_emptiest_courier) {
  Fleet fleet;
  fleet.bike->addParcel("X1");  // bike 1/3 full, van 0/30, drone 0/1
  Parcel p("P1", "A", "B", "Addr", 1.0, 5.0);
  LeastLoadedAssignment strategy;
  Courier* chosen = strategy.choose(p, {fleet.bike.get(), fleet.van.get()});
  ASSERT_TRUE(chosen == fleet.van.get());
}

TEST(Assignment, least_loaded_uses_load_ratio_not_absolute_load) {
  Fleet fleet;
  fleet.bike->addParcel("X1");  // 1/3 = 0.33
  for (int i = 0; i < 15; ++i) fleet.van->addParcel("V" + std::to_string(i));  // 15/30 = 0.5
  Parcel p("P1", "A", "B", "Addr", 1.0, 5.0);
  LeastLoadedAssignment strategy;
  ASSERT_TRUE(strategy.choose(p, {fleet.bike.get(), fleet.van.get()}) == fleet.bike.get());
}

TEST(Assignment, strategies_skip_couriers_that_cannot_carry_the_parcel) {
  Fleet fleet;
  Parcel heavy("P1", "A", "B", "Addr", 50.0, 20.0);  // only the van can take it
  ASSERT_TRUE(LeastLoadedAssignment().choose(heavy, fleet.all()) == fleet.van.get());
  ASSERT_TRUE(FastestDeliveryAssignment().choose(heavy, fleet.all()) == fleet.van.get());
}

TEST(Assignment, fastest_prefers_the_drone_for_small_nearby_parcels) {
  Fleet fleet;
  Parcel small("P1", "A", "B", "Addr", 1.0, 5.0);
  ASSERT_TRUE(FastestDeliveryAssignment().choose(small, fleet.all()) == fleet.drone.get());
}

TEST(Assignment, returns_nullptr_when_nobody_can_carry) {
  Fleet fleet;
  Parcel huge("P1", "A", "B", "Addr", 900.0, 20.0);
  ASSERT_TRUE(LeastLoadedAssignment().choose(huge, fleet.all()) == nullptr);
  ASSERT_TRUE(FastestDeliveryAssignment().choose(huge, fleet.all()) == nullptr);
  ASSERT_TRUE(LeastLoadedAssignment().choose(huge, {}) == nullptr);
}
