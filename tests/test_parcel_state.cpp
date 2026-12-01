#include <stdexcept>
#include <limits>

#include "TestFramework.hpp"
#include "courier/Parcel.hpp"

using namespace courier;

namespace {
Parcel makeParcel() { return Parcel("P1", "Alice", "Bob", "Egyetem ter 1, Gyor", 2.0, 10.0); }
}  // namespace

TEST_CASE(new_parcel_starts_in_created_state) {
  Parcel p = makeParcel();
  CHECK(p.status() == ParcelStatus::Created);
  CHECK_EQ(p.id(), std::string("P1"));
  CHECK_NEAR(p.weightKg(), 2.0, 1e-9);
  CHECK(!p.isAssigned());
}

TEST_CASE(happy_path_goes_through_every_state) {
  Parcel p = makeParcel();
  p.pickUp();
  CHECK(p.status() == ParcelStatus::PickedUp);
  p.startTransit();
  CHECK(p.status() == ParcelStatus::InTransit);
  p.deliver();
  CHECK(p.status() == ParcelStatus::Delivered);
}

TEST_CASE(cannot_skip_states) {
  Parcel p = makeParcel();
  CHECK_THROWS_AS(p.deliver(), InvalidTransition);
  CHECK_THROWS_AS(p.startTransit(), InvalidTransition);
  CHECK(p.status() == ParcelStatus::Created);  // unchanged after rejected actions
}

TEST_CASE(cannot_pick_up_twice) {
  Parcel p = makeParcel();
  p.pickUp();
  CHECK_THROWS_AS(p.pickUp(), InvalidTransition);
  CHECK(p.status() == ParcelStatus::PickedUp);
}

TEST_CASE(delivered_is_terminal) {
  Parcel p = makeParcel();
  p.pickUp();
  p.startTransit();
  p.deliver();
  CHECK_THROWS_AS(p.pickUp(), InvalidTransition);
  CHECK_THROWS_AS(p.deliver(), InvalidTransition);
  CHECK_THROWS_AS(p.fail("lost"), InvalidTransition);
  CHECK(p.status() == ParcelStatus::Delivered);
  CHECK(p.failureReason().empty());
}

TEST_CASE(failure_records_reason_and_is_terminal) {
  Parcel p = makeParcel();
  p.pickUp();
  p.startTransit();
  p.fail("Recipient not at home");
  CHECK(p.status() == ParcelStatus::Failed);
  CHECK_EQ(p.failureReason(), std::string("Recipient not at home"));
  CHECK_THROWS_AS(p.deliver(), InvalidTransition);
}

TEST_CASE(can_fail_from_created_state) {
  Parcel p = makeParcel();
  p.fail("Cancelled by sender");
  CHECK(p.status() == ParcelStatus::Failed);
}

TEST_CASE(constructor_rejects_invalid_data) {
  CHECK_THROWS_AS(Parcel("", "A", "B", "Addr", 1.0, 1.0), std::invalid_argument);
  CHECK_THROWS_AS(Parcel("P1", "A", "", "Addr", 1.0, 1.0), std::invalid_argument);
  CHECK_THROWS_AS(Parcel("P1", "A", "B", "", 1.0, 1.0), std::invalid_argument);
  CHECK_THROWS_AS(Parcel("P1", "A", "B", "Addr", 0.0, 1.0), std::invalid_argument);
  CHECK_THROWS_AS(Parcel("P1", "A", "B", "Addr", -3.0, 1.0), std::invalid_argument);
  CHECK_THROWS_AS(Parcel("P1", "A", "B", "Addr", 1.0, -1.0), std::invalid_argument);
}

TEST_CASE(courier_can_be_assigned_only_once_and_only_when_created) {
  Parcel p = makeParcel();
  p.assignCourier("C1");
  CHECK(p.isAssigned());
  CHECK_EQ(p.courierId(), std::string("C1"));
  CHECK_THROWS_AS(p.assignCourier("C2"), std::logic_error);

  Parcel q = makeParcel();
  q.pickUp();
  CHECK_THROWS_AS(q.assignCourier("C1"), std::logic_error);
}

TEST_CASE(constructor_rejects_non_finite_values) {
    const double inf = std::numeric_limits<double>::infinity();
    const double nan = std::numeric_limits<double>::quiet_NaN();

    CHECK_THROWS_AS(Parcel("P1", "A", "B", "Addr", inf, 1.0), std::invalid_argument);
    CHECK_THROWS_AS(Parcel("P1", "A", "B", "Addr", nan, 1.0), std::invalid_argument);
    CHECK_THROWS_AS(Parcel("P1", "A", "B", "Addr", 1.0, inf), std::invalid_argument);
    CHECK_THROWS_AS(Parcel("P1", "A", "B", "Addr", 1.0, nan), std::invalid_argument);
}
TEST_MAIN
