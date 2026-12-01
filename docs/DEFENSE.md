# Oral defense guide (10 minutes)

Before the defense, build the project once and keep two terminals open: one in `build/`
for `ctest` and the demo, and one in the project root for `git log`.

## Timeline

| Time | Section | What to show |
|---|---|---|
| 0:00–1:00 | Problem | What the system does |
| 1:00–3:00 | Architecture | Class diagram in README, folder structure, library + app + tests |
| 3:00–7:00 | Design patterns | One minute per pattern, with the code open |
| 7:00–8:30 | Demo + tests | `./courier_app --demo`, then `ctest` |
| 8:30–9:30 | Build + Git | `CMakeLists.txt`, `git log --oneline` |
| 9:30–10:00 | Summary | What you would add next |

## Script

**1. Problem (1 min)**
"My project is a courier and delivery management system. A company has couriers with different
vehicles (bikes, vans and drones). The system registers parcels, chooses a suitable courier,
calculates the price, tracks each parcel until it is delivered, and notifies the customer whenever
the status changes."

**2. Architecture (2 min)**
"All business logic is in a static library, `courier_core`. The console application and the unit
tests both link against it, so the tests exercise exactly the code the application uses, and the
user interface contains no business logic. `DeliveryManager` is the single entry point (a Facade):
the UI only talks to it."

**3. Design patterns (4 min)**

- **State** (`ParcelState.hpp`): "A parcel can only move Created → Picked up → In transit →
  Delivered, or to Failed. Instead of a big `switch` on a status variable, every state is a class
  that knows its legal next steps. A legal action returns the next state; an illegal one throws
  `InvalidTransition`. The `Parcel` just delegates. To add a new state such as 'Returned to sender',
  I add one class and don't have to touch the existing ones."
- **Strategy** (`PricingStrategy.hpp`, `AssignmentStrategy.hpp`): "Pricing has three algorithms,
  and courier selection has two. They share an interface, so `DeliveryManager` holds a pointer to
  the interface and can swap the algorithm at runtime. That's the Open/Closed Principle: a new
  pricing rule is a new class, not another `if`."
- **Observer** (`ParcelObserver.hpp`, `Notifiers.hpp`): "When a parcel changes status, it notifies
  every attached observer: one sends the customer a message, another writes an audit log. The
  parcel only knows the interface, so I could add an e-mail or statistics observer without
  changing `Parcel`."
- **Factory** (`CourierFactory.hpp`): "Client code asks for a courier by type, e.g. 'van', and
  receives a `unique_ptr<Courier>`. The factory is the only place that knows the concrete classes."

**4. Demo and tests (1.5 min)**
Run `./courier_app --demo` and point out:
- section 3: the same parcel priced with three strategies, and same-day refused for 90 km
- section 4: the drone chosen by "fastest", the van and the bike by "least loaded"
- section 5: customer messages appear automatically (Observer)
- section 6: delivering twice is rejected (State)

Then run `ctest --output-on-failure`: 7 unit test programs plus the demo smoke test, all passing.

**5. Build and Git (1 min)**
Open `CMakeLists.txt`: C++17, warnings enabled, in-source builds refused, library + app, and each
`tests/test_*.cpp` automatically becomes a CTest test. Run `git log --oneline` to show one commit
per feature. The GitHub Actions workflow (`.github/workflows/ci.yml`) builds and tests on Linux and Windows on every push; show the green check mark on GitHub.

**6. Summary (30 s)**
"Next I would add saving to a file, real distance calculation from addresses, and a
'return to sender' state."

## Likely questions and answers

**Why State instead of an enum and a `switch`?**
With a `switch`, every action needs its own `switch` over every status, so a new status means
editing all of them. With State, the rules for a status live in one class. Illegal transitions are
handled in one place (`ParcelState::reject`).

**Why do the state methods return the next state instead of changing the parcel themselves?**
If a state object replaced itself inside the parcel, it would be destroyed while its own method
was still running. Returning the next state lets the `Parcel` do the swap safely. It also keeps the
state classes independent of `Parcel`.

**What is the difference between State and Strategy? They look similar.**
They have the same structure, but the intent differs. With Strategy, the *client* chooses the
algorithm from outside (`setPricingStrategy`). With State, the *object itself* changes its state
as a result of its own actions, and each state decides which state comes next.

**Is your Factory the GoF "Factory Method"?**
It is a *simple factory*: one static creation function. GoF Factory Method uses a virtual creation
method that subclasses override. A simple factory is enough here because there is only one way to
create couriers. If different regions needed different courier sets, I would turn it into Factory
Method or Abstract Factory.

**Why didn't you use Singleton for `DeliveryManager`?**
A Singleton is global state: it makes testing harder, because every test would share the same
instance, and it hides dependencies. Each test creates its own `DeliveryManager`, so the tests are
independent.

**Why `std::unique_ptr`?**
It expresses ownership: `DeliveryManager` owns its couriers, parcels and strategies, and memory is
freed automatically (RAII). Observers are raw pointers because the manager does *not* own them.

**Why does a failed transition not notify the observers?**
The state method throws *before* the parcel changes anything, so nothing happens and there is
nothing to report. `rejected_transition_sends_no_notification` tests this.

**Why your own test framework instead of GoogleTest?**
It has no external dependency, so the project builds offline with only CMake and a compiler.
The tests are still registered with CTest. Switching to GoogleTest would only mean replacing the
macros and adding `FetchContent` in CMake.

**How does CMake find the tests?**
`file(GLOB ... tests/test_*.cpp)` followed by a `foreach` loop that creates an executable and
calls `add_test` for each file. A new test file is picked up automatically (`CONFIGURE_DEPENDS`).

**What happens if no courier can take a parcel?**
The strategy returns `nullptr`, `assign` returns `nullptr`, and the parcel stays unassigned. It
cannot be picked up until it is assigned.

**How would you add a new vehicle, e.g. a cargo bike?**
Add a `CargoBikeCourier` class with its limits, a value in `VehicleType`, and one line in
`CourierFactory`. The strategies, the manager and the UI do not change.

**How would you add a new pricing rule, e.g. a weekend discount?**
Add a `WeekendPricing` class implementing `PricingStrategy` and a test for it. Nothing else
changes.
