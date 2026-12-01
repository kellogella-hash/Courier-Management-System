#include <memory>
#include <stdexcept>

#include "TestFramework.hpp"
#include "courier/DeliveryManager.hpp"
#include "courier/Notifiers.hpp"

using namespace courier;

TEST_CASE(ids_are_generated_sequentially) {
  DeliveryManager m;
  CHECK_EQ(m.addCourier("bike", "Anna").id(), std::string("C1"));
  CHECK_EQ(m.addCourier("van", "Bence").id(), std::string("C2"));
  CHECK_EQ(m.createParcel("A", "B", "Addr", 1.0, 2.0).id(), std::string("P1"));
  CHECK_EQ(m.createParcel("A", "B", "Addr", 1.0, 2.0).id(), std::string("P2"));
  CHECK_EQ(m.parcels().size(), static_cast<std::size_t>(2));
  CHECK_EQ(m.couriers().size(), static_cast<std::size_t>(2));
}

TEST_CASE(invalid_courier_type_does_not_consume_an_id) {
  DeliveryManager m;
  CHECK_THROWS_AS(m.addCourier("rocket", "X"), std::invalid_argument);
  CHECK_EQ(m.addCourier("van", "Bence").id(), std::string("C1"));
}

TEST_CASE(assignment_updates_courier_load_and_parcel) {
  DeliveryManager m;
  m.addCourier("van", "Bence");
  m.createParcel("A", "B", "Addr", 10.0, 20.0);
  const Courier* chosen = m.assign("P1");
  CHECK(chosen != nullptr);
  CHECK_EQ(chosen->id(), std::string("C1"));
  CHECK_EQ(m.courier("C1").load(), static_cast<std::size_t>(1));
  CHECK_EQ(m.parcel("P1").courierId(), std::string("C1"));
}

TEST_CASE(assign_returns_nullptr_when_no_courier_fits) {
  DeliveryManager m;
  m.addCourier("bike", "Anna");
  m.createParcel("A", "B", "Addr", 100.0, 5.0);  // too heavy for a bike
  CHECK(m.assign("P1") == nullptr);
  CHECK(!m.parcel("P1").isAssigned());
}

TEST_CASE(cannot_assign_twice) {
  DeliveryManager m;
  m.addCourier("van", "Bence");
  m.createParcel("A", "B", "Addr", 1.0, 2.0);
  m.assign("P1");
  CHECK_THROWS_AS(m.assign("P1"), std::logic_error);
  CHECK_EQ(m.courier("C1").load(), static_cast<std::size_t>(1));
}

TEST_CASE(pick_up_requires_assignment) {
  DeliveryManager m;
  m.createParcel("A", "B", "Addr", 1.0, 2.0);
  CHECK_THROWS_AS(m.pickUp("P1"), std::logic_error);
  CHECK(m.parcel("P1").status() == ParcelStatus::Created);
}

TEST_CASE(delivery_frees_the_courier) {
  DeliveryManager m;
  m.addCourier("drone", "Dora");  // capacity 1
  m.createParcel("A", "B", "Addr", 1.0, 2.0);
  m.createParcel("A", "C", "Addr", 1.0, 2.0);
  CHECK(m.assign("P1") != nullptr);
  CHECK(m.assign("P2") == nullptr);  // drone is full
  m.pickUp("P1");
  m.startTransit("P1");
  m.deliver("P1");
  CHECK(m.parcel("P1").status() == ParcelStatus::Delivered);
  CHECK_EQ(m.courier("C1").load(), static_cast<std::size_t>(0));
  CHECK(m.assign("P2") != nullptr);  // drone is free again
}

TEST_CASE(failure_frees_the_courier) {
  DeliveryManager m;
  m.addCourier("drone", "Dora");
  m.createParcel("A", "B", "Addr", 1.0, 2.0);
  m.assign("P1");
  m.pickUp("P1");
  m.fail("P1", "Bad weather");
  CHECK(m.parcel("P1").status() == ParcelStatus::Failed);
  CHECK_EQ(m.courier("C1").load(), static_cast<std::size_t>(0));
}

TEST_CASE(invalid_transition_through_manager_keeps_courier_busy) {
  DeliveryManager m;
  m.addCourier("van", "Bence");
  m.createParcel("A", "B", "Addr", 1.0, 2.0);
  m.assign("P1");
  CHECK_THROWS_AS(m.deliver("P1"), InvalidTransition);  // not picked up yet
  CHECK_EQ(m.courier("C1").load(), static_cast<std::size_t>(1));
}

TEST_CASE(pricing_strategy_can_be_swapped_at_runtime) {
  DeliveryManager m;
  m.createParcel("A", "B", "Addr", 2.0, 10.0);
  CHECK_NEAR(m.quote("P1"), 6.00, 1e-9);
  m.setPricingStrategy(std::make_unique<ExpressPricing>());
  CHECK_NEAR(m.quote("P1"), 14.00, 1e-9);
  CHECK_EQ(m.pricingStrategy().name(), std::string("Express"));
}

TEST_CASE(assignment_strategy_can_be_swapped_at_runtime) {
  DeliveryManager m;
  m.addCourier("van", "Bence");
  m.addCourier("drone", "Dora");
  m.createParcel("A", "B", "Addr", 1.0, 5.0);
  m.createParcel("A", "B", "Addr", 1.0, 5.0);
  m.setAssignmentStrategy(std::make_unique<FastestDeliveryAssignment>());
  CHECK_EQ(m.assign("P1")->vehicle() == VehicleType::Drone, true);
  CHECK_EQ(m.assign("P2")->vehicle() == VehicleType::Van, true);  // drone is now full
}

TEST_CASE(null_strategies_are_rejected) {
  DeliveryManager m;
  CHECK_THROWS_AS(m.setPricingStrategy(nullptr), std::invalid_argument);
  CHECK_THROWS_AS(m.setAssignmentStrategy(nullptr), std::invalid_argument);
}

TEST_CASE(observers_are_attached_to_existing_and_new_parcels) {
  DeliveryLog log;
  DeliveryManager m;
  m.addCourier("van", "Bence");
  m.createParcel("A", "B", "Addr", 1.0, 2.0);  // created before the observer
  m.addObserver(&log);
  m.createParcel("A", "C", "Addr", 1.0, 2.0);  // created after the observer
  m.assign("P1");
  m.assign("P2");
  m.pickUp("P1");
  m.pickUp("P2");
  CHECK_EQ(log.entries().size(), static_cast<std::size_t>(2));
}

TEST_CASE(unknown_ids_throw_out_of_range) {
  DeliveryManager m;
  CHECK_THROWS_AS(m.parcel("P99"), std::out_of_range);
  CHECK_THROWS_AS(m.courier("C99"), std::out_of_range);
  CHECK_THROWS_AS(m.assign("P99"), std::out_of_range);
  CHECK_THROWS_AS(m.quote("P99"), std::out_of_range);
}

TEST_MAIN
