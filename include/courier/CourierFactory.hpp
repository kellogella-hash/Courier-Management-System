#pragma once

#include <memory>
#include <string>

#include "courier/Courier.hpp"

namespace courier {

// FACTORY PATTERN (simple factory)
//
// The only place in the program that knows the concrete courier classes.
// Client code asks for "a van courier" and gets back a std::unique_ptr<Courier>,
// so it depends only on the abstract Courier interface. Adding a new vehicle
// type means adding one class and one line here; no client code changes.
class CourierFactory {
 public:
  static std::unique_ptr<Courier> create(VehicleType type, std::string id, std::string name);

  // Accepts "bike", "van" or "drone" (case-insensitive).
  static std::unique_ptr<Courier> create(const std::string& type, std::string id,
                                         std::string name);

  // Throws std::invalid_argument for unknown names.
  static VehicleType parseVehicleType(const std::string& text);
};

}  // namespace courier
