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
/** @brief Creates couriers of the requested vehicle type. */
class CourierFactory {
 public:
  /**
   * @brief Creates a courier of the requested vehicle type.
   * @param type Requested vehicle type or vehicle name.
   * @param id Unique object identifier.
   * @param name Courier name.
   * @return Owning pointer to the new courier.
   */
  static std::unique_ptr<Courier> create(VehicleType type, std::string id, std::string name);

  // Accepts "bike", "van" or "drone" (case-insensitive).
  /**
   * @brief Creates a courier of the requested vehicle type.
   * @param type Requested vehicle type or vehicle name.
   * @param id Unique object identifier.
   * @param name Courier name.
   * @return Owning pointer to the new courier.
   */
  static std::unique_ptr<Courier> create(const std::string& type, std::string id,
                                         std::string name);

  // Throws std::invalid_argument for unknown names.
  /**
   * @brief Parses a case-insensitive vehicle name.
   * @param text Vehicle name to parse.
   * @return Corresponding vehicle type.
   */
  static VehicleType parseVehicleType(const std::string& text);
};

}  // namespace courier
