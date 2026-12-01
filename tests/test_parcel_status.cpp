#include "TestFramework.hpp"
#include "courier/ParcelStatus.hpp"

using courier::ParcelStatus;
using courier::toString;

TEST_CASE(status_names_are_human_readable) {
  CHECK_EQ(toString(ParcelStatus::Created), std::string("Created"));
  CHECK_EQ(toString(ParcelStatus::PickedUp), std::string("Picked up"));
  CHECK_EQ(toString(ParcelStatus::InTransit), std::string("In transit"));
  CHECK_EQ(toString(ParcelStatus::Delivered), std::string("Delivered"));
  CHECK_EQ(toString(ParcelStatus::Failed), std::string("Failed"));
}

TEST_MAIN
