#include <gtest/gtest.h>
#include "courier/ParcelStatus.hpp"

using courier::ParcelStatus;
using courier::toString;

TEST(ParcelStatus, status_names_are_human_readable) {
  ASSERT_EQ(toString(ParcelStatus::Created), std::string("Created"));
  ASSERT_EQ(toString(ParcelStatus::PickedUp), std::string("Picked up"));
  ASSERT_EQ(toString(ParcelStatus::InTransit), std::string("In transit"));
  ASSERT_EQ(toString(ParcelStatus::Delivered), std::string("Delivered"));
  ASSERT_EQ(toString(ParcelStatus::Failed), std::string("Failed"));
}
