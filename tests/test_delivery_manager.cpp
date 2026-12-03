#include <memory>
#include <stdexcept>

#include <gtest/gtest.h>
#include "courier/DeliveryManager.hpp"
#include "courier/Notifiers.hpp"

using namespace courier;

TEST(DeliveryManager, ids_are_generated_sequentially) {
  DeliveryManager m;
  ASSERT_EQ(m.addCourier("bike", "Anna").id(), std::string("C1"));
  ASSERT_EQ(m.addCourier("van", "Bence").id(), std::string("C2"));
  ASSERT_EQ(m.createParcel("A", "B", "Addr", 1.0, 2.0).id(), std::string("P1"));
  ASSERT_EQ(m.createParcel("A", "B", "Addr", 1.0, 2.0).id(), std::string("P2"));
  ASSERT_EQ(m.parcels().size(), static_cast<std::size_t>(2));
  ASSERT_EQ(m.couriers().size(), static_cast<std::size_t>(2));
}

TEST(DeliveryManager, invalid_courier_type_does_not_consume_an_id) {
  DeliveryManager m;
  ASSERT_THROW(m.addCourier("rocket", "X"), std::invalid_argument);
  ASSERT_EQ(m.addCourier("van", "Bence").id(), std::string("C1"));
}

TEST(DeliveryManager, assignment_updates_courier_load_and_parcel) {
  DeliveryManager m;
  m.addCourier("van", "Bence");
  m.createParcel("A", "B", "Addr", 10.0, 20.0);
  const Courier* chosen = m.assign("P1");
  ASSERT_TRUE(chosen != nullptr);
  ASSERT_EQ(chosen->id(), std::string("C1"));
  ASSERT_EQ(m.courier("C1").load(), static_cast<std::size_t>(1));
  ASSERT_EQ(m.parcel("P1").courierId(), std::string("C1"));
}

TEST(DeliveryManager, assign_returns_nullptr_when_no_courier_fits) {
  DeliveryManager m;
  m.addCourier("bike", "Anna");
  m.createParcel("A", "B", "Addr", 100.0, 5.0);  // too heavy for a bike
  ASSERT_TRUE(m.assign("P1") == nullptr);
  ASSERT_TRUE(!m.parcel("P1").isAssigned());
}

TEST(DeliveryManager, cannot_assign_twice) {
  DeliveryManager m;
  m.addCourier("van", "Bence");
  m.createParcel("A", "B", "Addr", 1.0, 2.0);
  m.assign("P1");
  ASSERT_THROW(m.assign("P1"), std::logic_error);
  ASSERT_EQ(m.courier("C1").load(), static_cast<std::size_t>(1));
}

TEST(DeliveryManager, pick_up_requires_assignment) {
  DeliveryManager m;
  m.createParcel("A", "B", "Addr", 1.0, 2.0);
  ASSERT_THROW(m.pickUp("P1"), std::logic_error);
  ASSERT_TRUE(m.parcel("P1").status() == ParcelStatus::Created);
}

TEST(DeliveryManager, delivery_frees_the_courier) {
  DeliveryManager m;
  m.addCourier("drone", "Dora");  // capacity 1
  m.createParcel("A", "B", "Addr", 1.0, 2.0);
  m.createParcel("A", "C", "Addr", 1.0, 2.0);
  ASSERT_TRUE(m.assign("P1") != nullptr);
  ASSERT_TRUE(m.assign("P2") == nullptr);  // drone is full
  m.pickUp("P1");
  m.startTransit("P1");
  m.deliver("P1");
  ASSERT_TRUE(m.parcel("P1").status() == ParcelStatus::Delivered);
  ASSERT_EQ(m.courier("C1").load(), static_cast<std::size_t>(0));
  ASSERT_TRUE(m.assign("P2") != nullptr);  // drone is free again
}

TEST(DeliveryManager, failure_frees_the_courier) {
  DeliveryManager m;
  m.addCourier("drone", "Dora");
  m.createParcel("A", "B", "Addr", 1.0, 2.0);
  m.assign("P1");
  m.pickUp("P1");
  m.fail("P1", "Bad weather");
  ASSERT_TRUE(m.parcel("P1").status() == ParcelStatus::Failed);
  ASSERT_EQ(m.courier("C1").load(), static_cast<std::size_t>(0));
}

TEST(DeliveryManager, invalid_transition_through_manager_keeps_courier_busy) {
  DeliveryManager m;
  m.addCourier("van", "Bence");
  m.createParcel("A", "B", "Addr", 1.0, 2.0);
  m.assign("P1");
  ASSERT_THROW(m.deliver("P1"), InvalidTransition);  // not picked up yet
  ASSERT_EQ(m.courier("C1").load(), static_cast<std::size_t>(1));
}

TEST(DeliveryManager, pricing_strategy_can_be_swapped_at_runtime) {
  DeliveryManager m;
  m.createParcel("A", "B", "Addr", 2.0, 10.0);
  ASSERT_NEAR(m.quote("P1"), 6.00, 1e-9);
  m.setPricingStrategy(std::make_unique<ExpressPricing>());
  ASSERT_NEAR(m.quote("P1"), 14.00, 1e-9);
  ASSERT_EQ(m.pricingStrategy().name(), std::string("Express"));
}

TEST(DeliveryManager, assignment_strategy_can_be_swapped_at_runtime) {
  DeliveryManager m;
  m.addCourier("van", "Bence");
  m.addCourier("drone", "Dora");
  m.createParcel("A", "B", "Addr", 1.0, 5.0);
  m.createParcel("A", "B", "Addr", 1.0, 5.0);
  m.setAssignmentStrategy(std::make_unique<FastestDeliveryAssignment>());
  ASSERT_EQ(m.assign("P1")->vehicle() == VehicleType::Drone, true);
  ASSERT_EQ(m.assign("P2")->vehicle() == VehicleType::Van, true);  // drone is now full
}

TEST(DeliveryManager, null_strategies_are_rejected) {
  DeliveryManager m;
  ASSERT_THROW(m.setPricingStrategy(nullptr), std::invalid_argument);
  ASSERT_THROW(m.setAssignmentStrategy(nullptr), std::invalid_argument);
}

TEST(DeliveryManager, observers_are_attached_to_existing_and_new_parcels) {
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
  ASSERT_EQ(log.entries().size(), static_cast<std::size_t>(2));
}

TEST(DeliveryManager, unknown_ids_throw_out_of_range) {
  DeliveryManager m;
  ASSERT_THROW(m.parcel("P99"), std::out_of_range);
  ASSERT_THROW(m.courier("C99"), std::out_of_range);
  ASSERT_THROW(m.assign("P99"), std::out_of_range);
  ASSERT_THROW(m.quote("P99"), std::out_of_range);
}
