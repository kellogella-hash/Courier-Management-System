#include <stdexcept>

#include <gtest/gtest.h>
#include "courier/CourierFactory.hpp"

using namespace courier;

TEST(CourierFactory, factory_creates_the_requested_vehicle_type) {
  auto bike = CourierFactory::create(VehicleType::Bike, "C1", "Anna");
  auto van = CourierFactory::create(VehicleType::Van, "C2", "Bence");
  auto drone = CourierFactory::create(VehicleType::Drone, "C3", "Dora");
  ASSERT_TRUE(bike->vehicle() == VehicleType::Bike);
  ASSERT_TRUE(van->vehicle() == VehicleType::Van);
  ASSERT_TRUE(drone->vehicle() == VehicleType::Drone);
  ASSERT_EQ(bike->name(), std::string("Anna"));
  ASSERT_EQ(van->id(), std::string("C2"));
}

TEST(CourierFactory, factory_accepts_names_case_insensitively) {
  ASSERT_TRUE(CourierFactory::create("VAN", "C1", "X")->vehicle() == VehicleType::Van);
  ASSERT_TRUE(CourierFactory::create("Bike", "C2", "Y")->vehicle() == VehicleType::Bike);
  ASSERT_TRUE(CourierFactory::create("drone", "C3", "Z")->vehicle() == VehicleType::Drone);
}

TEST(CourierFactory, factory_rejects_unknown_types) {
  ASSERT_THROW(CourierFactory::create("rocket", "C1", "X"), std::invalid_argument);
  ASSERT_THROW(CourierFactory::parseVehicleType(""), std::invalid_argument);
}

TEST(CourierFactory, courier_rejects_empty_id_or_name) {
  ASSERT_THROW(CourierFactory::create(VehicleType::Van, "", "X"), std::invalid_argument);
  ASSERT_THROW(CourierFactory::create(VehicleType::Van, "C1", ""), std::invalid_argument);
}

TEST(CourierFactory, can_carry_respects_weight_and_distance_limits) {
  auto drone = CourierFactory::create(VehicleType::Drone, "C1", "Dora");
  Parcel light("P1", "A", "B", "Addr", 1.5, 5.0);
  Parcel heavy("P2", "A", "B", "Addr", 3.0, 5.0);
  Parcel far("P3", "A", "B", "Addr", 1.0, 25.0);
  ASSERT_TRUE(drone->canCarry(light));
  ASSERT_TRUE(!drone->canCarry(heavy));
  ASSERT_TRUE(!drone->canCarry(far));
}

TEST(CourierFactory, capacity_is_enforced) {
  auto drone = CourierFactory::create(VehicleType::Drone, "C1", "Dora");  // capacity 1
  Parcel p("P1", "A", "B", "Addr", 1.0, 1.0);
  drone->addParcel("P1");
  ASSERT_EQ(drone->load(), static_cast<std::size_t>(1));
  ASSERT_TRUE(!drone->canCarry(p));
  ASSERT_THROW(drone->addParcel("P2"), std::logic_error);
}

TEST(CourierFactory, removing_parcels_frees_capacity) {
  auto bike = CourierFactory::create(VehicleType::Bike, "C1", "Anna");
  bike->addParcel("P1");
  bike->addParcel("P2");
  ASSERT_TRUE(bike->removeParcel("P1"));
  ASSERT_TRUE(!bike->removeParcel("P1"));  // already removed
  ASSERT_EQ(bike->load(), static_cast<std::size_t>(1));
}

TEST(CourierFactory, estimated_time_depends_on_vehicle_speed) {
  auto bike = CourierFactory::create(VehicleType::Bike, "C1", "Anna");  // 15 km/h
  auto van = CourierFactory::create(VehicleType::Van, "C2", "Bence");   // 60 km/h
  Parcel p("P1", "A", "B", "Addr", 1.0, 15.0);
  ASSERT_NEAR(bike->estimatedHours(p), 1.0, 1e-9);
  ASSERT_NEAR(van->estimatedHours(p), 0.25, 1e-9);
}
