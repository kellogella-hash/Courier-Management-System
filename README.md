# Courier / Delivery Management System

A C++17 console application for managing couriers and parcel deliveries. It was
written for the *Production Software Engineering* course and shows the use of
**design patterns**, a **CMake** build, **Git** version control and **unit tests**.

## Features

- Register couriers with different vehicles (bike, van, drone), each with its own weight, distance, speed and capacity limits
- Create parcels (sender, recipient, address, weight, distance)
- Automatically assign a suitable courier (least loaded or fastest delivery)
- Track each parcel through its lifecycle: `Created → Picked up → In transit → Delivered` (or `Failed`)
- Quote delivery prices (standard, express, same-day)
- Notify the customer and keep an audit log on every status change

## Build and run

Requirements: a C++17 compiler (GCC, Clang or MSVC) and CMake 3.16 or newer.

```bash
mkdir build && cd build
cmake ..
cmake --build .
ctest --output-on-failure      # run all unit tests
./courier_app --demo           # scripted demonstration of all features
./courier_app                  # interactive menu
```

Useful options: `-DCMAKE_BUILD_TYPE=Release`, `-DCOURIER_BUILD_TESTS=OFF`.

## Project structure

```
courier-system/
├── CMakeLists.txt            build configuration (library, app, tests)
├── include/courier/          public headers
│   ├── Parcel.hpp            parcel (State context + Observer subject)
│   ├── ParcelState.hpp       State pattern: lifecycle states
│   ├── ParcelStatus.hpp      status enum
│   ├── ParcelObserver.hpp    Observer interface
│   ├── Notifiers.hpp         concrete observers (customer messages, log)
│   ├── Courier.hpp           abstract courier + Bike/Van/Drone
│   ├── CourierFactory.hpp    Factory pattern
│   ├── PricingStrategy.hpp   Strategy pattern: pricing
│   ├── AssignmentStrategy.hpp Strategy pattern: choosing a courier
│   └── DeliveryManager.hpp   Facade: the single entry point
├── src/                      implementations
├── app/main.cpp              console user interface
├── tests/                    unit tests (one executable per file, run by CTest)
└── docs/DEFENSE.md           notes for the oral defensep
```

The domain logic is built as a static library (`courier_core`), which both the
application and the tests link against. The user interface contains no business logic.

## Design patterns

```mermaid
classDiagram
    class DeliveryManager {
      +addCourier(type, name)
      +createParcel(...)
      +assign(parcelId)
      +pickUp / startTransit / deliver / fail
      +quote(parcelId)
      +setPricingStrategy()
      +setAssignmentStrategy()
    }
    class Parcel {
      -state_ : ParcelState
      -observers_ : ParcelObserver*[]
      +pickUp() / startTransit() / deliver() / fail()
      +attach() / detach()
    }
    class ParcelState { <<abstract>> }
    class ParcelObserver { <<interface>> +onStatusChanged() }
    class Courier { <<abstract>> +canCarry() +estimatedHours() }
    class CourierFactory { +create(type, id, name)$ }
    class PricingStrategy { <<interface>> +price(parcel) }
    class AssignmentStrategy { <<interface>> +choose(parcel, couriers) }

    DeliveryManager o-- Parcel
    DeliveryManager o-- Courier
    DeliveryManager --> CourierFactory : uses
    DeliveryManager o-- PricingStrategy
    DeliveryManager o-- AssignmentStrategy
    Parcel o-- ParcelState
    Parcel --> ParcelObserver : notifies
    ParcelState <|-- CreatedState
    ParcelState <|-- PickedUpState
    ParcelState <|-- InTransitState
    ParcelState <|-- DeliveredState
    ParcelState <|-- FailedState
    ParcelObserver <|.. CustomerNotifier
    ParcelObserver <|.. DeliveryLog
    Courier <|-- BikeCourier
    Courier <|-- VanCourier
    Courier <|-- DroneCourier
    CourierFactory ..> Courier : creates
    PricingStrategy <|.. StandardPricing
    PricingStrategy <|.. ExpressPricing
    PricingStrategy <|.. SameDayPricing
    AssignmentStrategy <|.. LeastLoadedAssignment
    AssignmentStrategy <|.. FastestDeliveryAssignment
```

| Pattern | Classes | Problem it solves |
|---|---|---|
| **State** | `ParcelState`, `CreatedState`, `PickedUpState`, `InTransitState`, `DeliveredState`, `FailedState` | Only some status changes are legal (you cannot deliver a parcel that was never picked up). Each state class knows its own legal transitions, so `Parcel` has no `switch` on its status and illegal actions are rejected in one consistent way. |
| **Strategy** (×2) | `PricingStrategy` + 3 implementations; `AssignmentStrategy` + 2 implementations | Pricing and courier selection have several interchangeable algorithms. They can be swapped at runtime (`setPricingStrategy`) and a new one can be added without changing existing code (Open/Closed Principle). Each algorithm is tested on its own. |
| **Observer** | `ParcelObserver`, `CustomerNotifier`, `DeliveryLog` | Several parts of the system must react to status changes. The parcel notifies a list of observers through an interface, so it does not depend on notification or logging code. |
| **Factory** | `CourierFactory` | Client code asks for a courier by type and receives a `std::unique_ptr<Courier>`. Only the factory knows the concrete classes, so adding a vehicle type does not affect clients. |
| **Facade** | `DeliveryManager` | One simple interface for the UI that hides the cooperation of all the other classes and keeps the courier load consistent with the parcel lifecycle. |

### Parcel lifecycle (State pattern)

```mermaid
stateDiagram-v2
    [*] --> Created
    Created --> PickedUp : pickUp()
    PickedUp --> InTransit : startTransit()
    InTransit --> Delivered : deliver()
    Created --> Failed : fail()
    PickedUp --> Failed : fail()
    InTransit --> Failed : fail()
    Delivered --> [*]
    Failed --> [*]
```

## Business rules

| Vehicle | Max weight | Max distance | Speed | Parcels at once |
|---|---|---|---|---|
| Bike | 5 kg | 15 km | 15 km/h | 3 |
| Van | 500 kg | 500 km | 60 km/h | 30 |
| Drone | 2 kg | 10 km | 80 km/h | 1 |

| Pricing | Formula |
|---|---|
| Standard | 3.00 EUR + 0.50 EUR/kg + 0.20 EUR/km |
| Express | Standard × 1.5 + 5.00 EUR |
| Same-day | Standard × 2 + 10.00 EUR (only up to 50 km) |

- A parcel must be assigned to a courier before it can be picked up.
- A delivered or failed parcel frees its place in the courier's capacity.

## Testing

The project uses GoogleTest as its automated testing framework, integrated with CMake and CTest. GoogleTest is obtained through CMake FetchContent during initial configuration.

The test suite contains 51 GoogleTest test cases and one application smoke test, with all 52 tests passing successfully.

| Test file | What it covers |
|---|---|
| `test_parcel_status` | status names |
| `test_parcel_state` | legal and illegal transitions, terminal states, input validation |
| `test_courier_factory` | factory creation, unknown types, vehicle limits, capacity |
| `test_pricing` | each pricing formula, same-day limit, rounding, interchangeability |
| `test_observer` | notifications, multiple observers, attach/detach, no notification on rejected transitions |
| `test_assignment` | both assignment strategies, couriers that cannot carry, no courier available |
| `test_delivery_manager` | integration of all parts, runtime strategy swapping, courier release |
| `app_demo` | smoke test: the full scripted demo must run successfully |

Continuous integration: `.github/workflows/ci.yml` (GitHub Actions) builds the project and runs all tests on Linux and Windows on every push.


## API Documentation

The public interfaces and classes are documented using Doxygen, including function descriptions, parameters and return values where applicable.

To generate the HTML documentation, run the following command from the project root:

    doxygen Doxyfile

Open `docs/generated/html/index.html` in a web browser to view the generated documentation.

Documentation generation has been verified with zero Doxygen warnings.

## Code Coverage

Code coverage was measured using GCC and GCOV 16.2.0 after executing the complete automated test suite.

| Source file | Line coverage |
|---|---:|
| AssignmentStrategy.cpp | 100.00% |
| Courier.cpp | 93.33% |
| CourierFactory.cpp | 95.00% |
| DeliveryManager.cpp | 96.88% |
| Notifiers.cpp | 100.00% |
| Parcel.cpp | 100.00% |
| ParcelState.cpp | 100.00% |
| ParcelStatus.cpp | 92.31% |
| PricingStrategy.cpp | 100.00% |
| **Overall source coverage** | **97.37%** |

The test suite executes 259 of 266 executable source lines. Coverage is calculated across the nine implementation files in `src/`, excluding external libraries, header files and test code.

### Quality Assurance Results

- GoogleTest cases: 51 passed.
- Application smoke tests: 1 passed.
- Total tests: 52/52 passed.
- Test success rate: 100%.
- Source-code line coverage: 97.37%.
- Doxygen documentation warnings: 0.
- Automated build and test execution through CMake and CTest.

## Version control

Every feature was developed and committed separately (see `git log --oneline`).
