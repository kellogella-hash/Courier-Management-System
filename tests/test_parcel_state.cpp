#include <stdexcept>
#include <limits>

#include <gtest/gtest.h>
#include "courier/Parcel.hpp"

using namespace courier;

namespace {
Parcel makeParcel() { return Parcel("P1", "Alice", "Bob", "Egyetem ter 1, Gyor", 2.0, 10.0); }
}  // namespace

TEST(ParcelState, new_parcel_starts_in_created_state) {
  Parcel p = makeParcel();
  ASSERT_TRUE(p.status() == ParcelStatus::Created);
  ASSERT_EQ(p.id(), std::string("P1"));
  ASSERT_NEAR(p.weightKg(), 2.0, 1e-9);
  ASSERT_TRUE(!p.isAssigned());
}

TEST(ParcelState, happy_path_goes_through_every_state) {
  Parcel p = makeParcel();
  p.pickUp();
  ASSERT_TRUE(p.status() == ParcelStatus::PickedUp);
  p.startTransit();
  ASSERT_TRUE(p.status() == ParcelStatus::InTransit);
  p.deliver();
  ASSERT_TRUE(p.status() == ParcelStatus::Delivered);
}

TEST(ParcelState, cannot_skip_states) {
  Parcel p = makeParcel();
  ASSERT_THROW(p.deliver(), InvalidTransition);
  ASSERT_THROW(p.startTransit(), InvalidTransition);
  ASSERT_TRUE(p.status() == ParcelStatus::Created);  // unchanged after rejected actions
}

TEST(ParcelState, cannot_pick_up_twice) {
  Parcel p = makeParcel();
  p.pickUp();
  ASSERT_THROW(p.pickUp(), InvalidTransition);
  ASSERT_TRUE(p.status() == ParcelStatus::PickedUp);
}

TEST(ParcelState, delivered_is_terminal) {
  Parcel p = makeParcel();
  p.pickUp();
  p.startTransit();
  p.deliver();
  ASSERT_THROW(p.pickUp(), InvalidTransition);
  ASSERT_THROW(p.deliver(), InvalidTransition);
  ASSERT_THROW(p.fail("lost"), InvalidTransition);
  ASSERT_TRUE(p.status() == ParcelStatus::Delivered);
  ASSERT_TRUE(p.failureReason().empty());
}

TEST(ParcelState, failure_records_reason_and_is_terminal) {
  Parcel p = makeParcel();
  p.pickUp();
  p.startTransit();
  p.fail("Recipient not at home");
  ASSERT_TRUE(p.status() == ParcelStatus::Failed);
  ASSERT_EQ(p.failureReason(), std::string("Recipient not at home"));
  ASSERT_THROW(p.deliver(), InvalidTransition);
}

TEST(ParcelState, can_fail_from_created_state) {
  Parcel p = makeParcel();
  p.fail("Cancelled by sender");
  ASSERT_TRUE(p.status() == ParcelStatus::Failed);
}

TEST(ParcelState, constructor_rejects_invalid_data) {
  ASSERT_THROW(Parcel("", "A", "B", "Addr", 1.0, 1.0), std::invalid_argument);
  ASSERT_THROW(Parcel("P1", "A", "", "Addr", 1.0, 1.0), std::invalid_argument);
  ASSERT_THROW(Parcel("P1", "A", "B", "", 1.0, 1.0), std::invalid_argument);
  ASSERT_THROW(Parcel("P1", "A", "B", "Addr", 0.0, 1.0), std::invalid_argument);
  ASSERT_THROW(Parcel("P1", "A", "B", "Addr", -3.0, 1.0), std::invalid_argument);
  ASSERT_THROW(Parcel("P1", "A", "B", "Addr", 1.0, -1.0), std::invalid_argument);
}

TEST(ParcelState, courier_can_be_assigned_only_once_and_only_when_created) {
  Parcel p = makeParcel();
  p.assignCourier("C1");
  ASSERT_TRUE(p.isAssigned());
  ASSERT_EQ(p.courierId(), std::string("C1"));
  ASSERT_THROW(p.assignCourier("C2"), std::logic_error);

  Parcel q = makeParcel();
  q.pickUp();
  ASSERT_THROW(q.assignCourier("C1"), std::logic_error);
}

TEST(ParcelState, constructor_rejects_non_finite_values) {
    const double inf = std::numeric_limits<double>::infinity();
    const double nan = std::numeric_limits<double>::quiet_NaN();

    ASSERT_THROW(Parcel("P1", "A", "B", "Addr", inf, 1.0), std::invalid_argument);
    ASSERT_THROW(Parcel("P1", "A", "B", "Addr", nan, 1.0), std::invalid_argument);
    ASSERT_THROW(Parcel("P1", "A", "B", "Addr", 1.0, inf), std::invalid_argument);
    ASSERT_THROW(Parcel("P1", "A", "B", "Addr", 1.0, nan), std::invalid_argument);
}
