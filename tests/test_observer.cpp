#include <sstream>

#include "TestFramework.hpp"
#include "courier/Notifiers.hpp"
#include "courier/Parcel.hpp"

using namespace courier;

namespace {
Parcel makeParcel() { return Parcel("P7", "Alice", "Bob", "Addr", 1.0, 3.0); }
}  // namespace

TEST_CASE(log_records_every_transition) {
  DeliveryLog log;
  Parcel p = makeParcel();
  p.attach(&log);
  p.pickUp();
  p.startTransit();
  p.deliver();
  CHECK_EQ(log.entries().size(), static_cast<std::size_t>(3));
  CHECK_EQ(log.entries()[0], std::string("P7: Created -> Picked up"));
  CHECK_EQ(log.entries()[2], std::string("P7: In transit -> Delivered"));
}

TEST_CASE(customer_notifier_writes_message_to_recipient) {
  std::ostringstream out;
  CustomerNotifier notifier(out);
  Parcel p = makeParcel();
  p.attach(&notifier);
  p.pickUp();
  CHECK_EQ(notifier.messagesSent(), static_cast<std::size_t>(1));
  CHECK(out.str().find("Bob") != std::string::npos);
  CHECK(out.str().find("Picked up") != std::string::npos);
}

TEST_CASE(failure_notification_includes_reason) {
  std::ostringstream out;
  CustomerNotifier notifier(out);
  Parcel p = makeParcel();
  p.attach(&notifier);
  p.fail("Address not found");
  CHECK(out.str().find("Address not found") != std::string::npos);
}

TEST_CASE(multiple_observers_are_all_notified) {
  std::ostringstream out;
  CustomerNotifier notifier(out);
  DeliveryLog log;
  Parcel p = makeParcel();
  p.attach(&notifier);
  p.attach(&log);
  p.pickUp();
  CHECK_EQ(notifier.messagesSent(), static_cast<std::size_t>(1));
  CHECK_EQ(log.entries().size(), static_cast<std::size_t>(1));
}

TEST_CASE(attaching_twice_does_not_duplicate_notifications) {
  DeliveryLog log;
  Parcel p = makeParcel();
  p.attach(&log);
  p.attach(&log);
  p.pickUp();
  CHECK_EQ(log.entries().size(), static_cast<std::size_t>(1));
}

TEST_CASE(detached_observer_is_no_longer_notified) {
  DeliveryLog log;
  Parcel p = makeParcel();
  p.attach(&log);
  p.pickUp();
  p.detach(&log);
  p.startTransit();
  CHECK_EQ(log.entries().size(), static_cast<std::size_t>(1));
}

TEST_CASE(rejected_transition_sends_no_notification) {
  DeliveryLog log;
  Parcel p = makeParcel();
  p.attach(&log);
  try {
    p.deliver();  // illegal from Created
  } catch (const InvalidTransition&) {
  }
  CHECK(log.entries().empty());
}

TEST_MAIN
