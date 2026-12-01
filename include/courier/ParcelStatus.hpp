#pragma once

#include <string>

namespace courier {

// The lifecycle stages a parcel can be in.
enum class ParcelStatus { Created, PickedUp, InTransit, Delivered, Failed };

// Human-readable name, e.g. "In transit".
std::string toString(ParcelStatus status);

}  // namespace courier
