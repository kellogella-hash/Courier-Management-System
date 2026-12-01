#include <stdexcept>

#include "TestFramework.hpp"
#include "courier/CourierFactory.hpp"

using namespace courier;

TEST_CASE(factory_creates_the_requested_vehicle_type) {
  auto bike = CourierFactory::create(VehicleType::Bike, "C1", "Anna");
  auto van = CourierFactory::create(VehicleType::Van, "C2", "Bence");
  auto drone = CourierFactory::create(VehicleType::Drone, "C3", "Dora");
  CHECK(bike->vehicle() == VehicleType::Bike);
  CHECK(van->vehicle() == VehicleType::Van);
  CHECK(drone->vehicle() == VehicleType::Drone);
  CHECK_EQ(bike->name(), std::string("Anna"));
  CHECK_EQ(van->id(), std::string("C2"));
}

TEST_CASE(factory_accepts_names_case_insensitively) {
  CHECK(CourierFactory::create("VAN", "C1", "X")->vehicle() == VehicleType::Van);
  CHECK(CourierFactory::create("Bike", "C2", "Y")->vehicle() == VehicleType::Bike);
  CHECK(CourierFactory::create("drone", "C3", "Z")->vehicle() == VehicleType::Drone);
}

TEST_CASE(factory_rejects_unknown_types) {
  CHECK_THROWS_AS(CourierFactory::create("rocket", "C1", "X"), std::invalid_argument);
  CHECK_THROWS_AS(CourierFactory::parseVehicleType(""), std::invalid_argument);
}

TEST_CASE(courier_rejects_empty_id_or_name) {
  CHECK_THROWS_AS(CourierFactory::create(VehicleType::Van, "", "X"), std::invalid_argument);
  CHECK_THROWS_AS(CourierFactory::create(VehicleType::Van, "C1", ""), std::invalid_argument);
}

TEST_CASE(can_carry_respects_weight_and_distance_limits) {
  auto drone = CourierFactory::create(VehicleType::Drone, "C1", "Dora");
  Parcel light("P1", "A", "B", "Addr", 1.5, 5.0);
  Parcel heavy("P2", "A", "B", "Addr", 3.0, 5.0);
  Parcel far("P3", "A", "B", "Addr", 1.0, 25.0);
  CHECK(drone->canCarry(light));
  CHECK(!drone->canCarry(heavy));
  CHECK(!drone->canCarry(far));
}

TEST_CASE(capacity_is_enforced) {
  auto drone = CourierFactory::create(VehicleType::Drone, "C1", "Dora");  // capacity 1
  Parcel p("P1", "A", "B", "Addr", 1.0, 1.0);
  drone->addParcel("P1");
  CHECK_EQ(drone->load(), static_cast<std::size_t>(1));
  CHECK(!drone->canCarry(p));
  CHECK_THROWS_AS(drone->addParcel("P2"), std::logic_error);
}

TEST_CASE(removing_parcels_frees_capacity) {
  auto bike = CourierFactory::create(VehicleType::Bike, "C1", "Anna");
  bike->addParcel("P1");
  bike->addParcel("P2");
  CHECK(bike->removeParcel("P1"));
  CHECK(!bike->removeParcel("P1"));  // already removed
  CHECK_EQ(bike->load(), static_cast<std::size_t>(1));
}

TEST_CASE(estimated_time_depends_on_vehicle_speed) {
  auto bike = CourierFactory::create(VehicleType::Bike, "C1", "Anna");  // 15 km/h
  auto van = CourierFactory::create(VehicleType::Van, "C2", "Bence");   // 60 km/h
  Parcel p("P1", "A", "B", "Addr", 1.0, 15.0);
  CHECK_NEAR(bike->estimatedHours(p), 1.0, 1e-9);
  CHECK_NEAR(van->estimatedHours(p), 0.25, 1e-9);
}

TEST_MAIN
