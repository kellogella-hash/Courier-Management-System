#pragma once

#include <string>

namespace courier {

// The lifecycle stages a parcel can be in.
enum class ParcelStatus { Created, PickedUp, InTransit, Delivered, Failed };

// Human-readable name, e.g. "In transit".
/**
 * @brief Converts an enumeration value to a readable name.
 * @param status Parcel status to convert.
 * @return Human-readable name.
 */
std::string toString(ParcelStatus status);

}  // namespace courier
