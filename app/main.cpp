// Courier / Delivery Management System - console application
//
//   courier_app           interactive menu
//   courier_app --demo    scripted demonstration of every feature
//   courier_app --help    usage

#include <iomanip>
#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>

#include "courier/DeliveryManager.hpp"
#include "courier/Notifiers.hpp"

using namespace courier;

namespace {

struct EndOfInput {};

std::string trim(const std::string& s) {
  const auto first = s.find_first_not_of(" \t\r\n");
  if (first == std::string::npos) return "";
  const auto last = s.find_last_not_of(" \t\r\n");
  return s.substr(first, last - first + 1);
}

std::string ask(const std::string& label) {
  std::cout << label;
  std::string line;
  if (!std::getline(std::cin, line)) throw EndOfInput{};
  return trim(line);
}

double askNumber(const std::string& label) {
  while (true) {
    const std::string text = ask(label);
    try {
      std::size_t used = 0;
      const double value = std::stod(text, &used);
      if (used == text.size()) return value;
    } catch (const std::exception&) {
    }
    std::cout << "  Please enter a number.\n";
  }
}

std::string money(double amount) {
  std::ostringstream out;
  out << std::fixed << std::setprecision(2) << amount << " EUR";
  return out.str();
}

void printParcels(const DeliveryManager& m) {
  if (m.parcels().empty()) {
    std::cout << "  (no parcels)\n";
    return;
  }
  std::cout << "  " << std::left << std::setw(5) << "ID" << std::setw(12) << "Recipient"
            << std::setw(9) << "kg" << std::setw(9) << "km" << std::setw(12) << "Status"
            << "Courier\n";
  for (const Parcel* p : m.parcels()) {
    std::cout << "  " << std::left << std::setw(5) << p->id() << std::setw(12) << p->recipient()
              << std::setw(9) << p->weightKg() << std::setw(9) << p->distanceKm()
              << std::setw(12) << toString(p->status())
              << (p->isAssigned() ? p->courierId() : std::string("-")) << '\n';
  }
}

void printCouriers(const DeliveryManager& m) {
  if (m.couriers().empty()) {
    std::cout << "  (no couriers)\n";
    return;
  }
  std::cout << "  " << std::left << std::setw(5) << "ID" << std::setw(10) << "Name"
            << std::setw(8) << "Vehicle" << std::setw(10) << "Max kg" << std::setw(10)
            << "Max km" << "Load\n";
  for (const Courier* c : m.couriers()) {
    std::cout << "  " << std::left << std::setw(5) << c->id() << std::setw(10) << c->name()
              << std::setw(8) << toString(c->vehicle()) << std::setw(10)
              << c->maxParcelWeightKg() << std::setw(10) << c->maxDistanceKm() << c->load()
              << "/" << c->capacity() << '\n';
  }
}

std::unique_ptr<PricingStrategy> pricingFromChoice(const std::string& choice) {
  if (choice == "1") return std::make_unique<StandardPricing>();
  if (choice == "2") return std::make_unique<ExpressPricing>();
  if (choice == "3") return std::make_unique<SameDayPricing>();
  throw std::invalid_argument("Unknown pricing option '" + choice + "'");
}

std::unique_ptr<AssignmentStrategy> assignmentFromChoice(const std::string& choice) {
  if (choice == "1") return std::make_unique<LeastLoadedAssignment>();
  if (choice == "2") return std::make_unique<FastestDeliveryAssignment>();
  throw std::invalid_argument("Unknown assignment option '" + choice + "'");
}

void reportAssignment(const DeliveryManager& m, const std::string& parcelId,
                      const Courier* chosen) {
  if (chosen == nullptr) {
    std::cout << "  No courier can take parcel " << parcelId << " right now.\n";
  } else {
    std::cout << "  " << parcelId << " -> " << chosen->name() << " (" << toString(chosen->vehicle())
              << ", strategy: " << m.assignmentStrategy().name() << ")\n";
  }
}

// ---------------------------------------------------------------- demo

void heading(const std::string& title) { std::cout << "\n=== " << title << " ===\n"; }

int runDemo() {
  CustomerNotifier notifier(std::cout);
  DeliveryLog log;
  DeliveryManager m;
  m.addObserver(&notifier);
  m.addObserver(&log);

  heading("1. Factory: registering couriers");
  m.addCourier("bike", "Anna");
  m.addCourier("van", "Bence");
  m.addCourier("drone", "Dora");
  printCouriers(m);

  heading("2. Creating parcels");
  m.createParcel("Shop Kft", "Bob", "Baross ut 5, Gyor", 1.2, 4.0);
  m.createParcel("Shop Kft", "Csilla", "Fo ter 2, Sopron", 25.0, 90.0);
  m.createParcel("Eva", "Gabor", "Arpad ut 10, Gyor", 3.0, 8.0);
  printParcels(m);

  heading("3. Strategy: quoting P1 with each pricing strategy");
  for (const std::string option : {"1", "2", "3"}) {
    m.setPricingStrategy(pricingFromChoice(option));
    std::cout << "  " << std::left << std::setw(10) << m.pricingStrategy().name()
              << money(m.quote("P1")) << '\n';
  }
  try {
    std::cout << "  Same-day for P2 (90 km): ";
    std::cout << money(m.quote("P2")) << '\n';
  } catch (const std::domain_error& e) {
    std::cout << "not possible - " << e.what() << '\n';
  }
  m.setPricingStrategy(std::make_unique<StandardPricing>());

  heading("4. Strategy: assigning couriers");
  m.setAssignmentStrategy(std::make_unique<FastestDeliveryAssignment>());
  reportAssignment(m, "P1", m.assign("P1"));
  m.setAssignmentStrategy(std::make_unique<LeastLoadedAssignment>());
  reportAssignment(m, "P2", m.assign("P2"));
  reportAssignment(m, "P3", m.assign("P3"));
  printCouriers(m);

  heading("5. State + Observer: moving parcels through their lifecycle");
  m.pickUp("P1");
  m.startTransit("P1");
  m.deliver("P1");
  m.pickUp("P2");
  m.startTransit("P2");
  m.pickUp("P3");
  m.fail("P3", "Recipient not at home");

  heading("6. State: an illegal transition is rejected");
  try {
    m.pickUp("P1");  // already delivered
  } catch (const InvalidTransition& e) {
    std::cout << "  Rejected: " << e.what() << '\n';
  }

  heading("7. Final overview");
  printParcels(m);
  printCouriers(m);

  heading("8. Delivery log (Observer)");
  for (const auto& entry : log.entries()) std::cout << "  " << entry << '\n';
  std::cout << "  Customer messages sent: " << notifier.messagesSent() << '\n';
  return 0;
}

// ---------------------------------------------------------------- interactive

void printMenu() {
  std::cout << "\n--- Courier Management ---\n"
               " 1) Add courier            6) List parcels\n"
               " 2) Create parcel          7) List couriers\n"
               " 3) Assign courier         8) Change pricing strategy\n"
               " 4) Update parcel status   9) Change assignment strategy\n"
               " 5) Price quote            0) Exit\n";
}

void updateStatus(DeliveryManager& m) {
  const std::string id = ask("  Parcel id: ");
  const std::string action = ask("  Action [1] pick up  [2] start transit  [3] deliver  [4] fail: ");
  if (action == "1") {
    m.pickUp(id);
  } else if (action == "2") {
    m.startTransit(id);
  } else if (action == "3") {
    m.deliver(id);
  } else if (action == "4") {
    m.fail(id, ask("  Reason: "));
  } else {
    throw std::invalid_argument("Unknown action '" + action + "'");
  }
}

int runInteractive() {
  CustomerNotifier notifier(std::cout);
  DeliveryManager m;
  m.addObserver(&notifier);

  while (true) {
    printMenu();
    try {
      const std::string choice = ask("Choice: ");
      if (choice == "0") return 0;
      if (choice == "1") {
        const std::string type = ask("  Type (bike/van/drone): ");
        const std::string name = ask("  Name: ");
        const Courier& c = m.addCourier(type, name);
        std::cout << "  Added courier " << c.id() << '\n';
      } else if (choice == "2") {
        const std::string sender = ask("  Sender: ");
        const std::string recipient = ask("  Recipient: ");
        const std::string address = ask("  Address: ");
        const double kg = askNumber("  Weight (kg): ");
        const double km = askNumber("  Distance (km): ");
        const Parcel& p = m.createParcel(sender, recipient, address, kg, km);
        std::cout << "  Created parcel " << p.id() << '\n';
      } else if (choice == "3") {
        const std::string id = ask("  Parcel id: ");
        reportAssignment(m, id, m.assign(id));
      } else if (choice == "4") {
        updateStatus(m);
      } else if (choice == "5") {
        const std::string id = ask("  Parcel id: ");
        std::cout << "  " << m.pricingStrategy().name() << " price: " << money(m.quote(id))
                  << '\n';
      } else if (choice == "6") {
        printParcels(m);
      } else if (choice == "7") {
        printCouriers(m);
      } else if (choice == "8") {
        m.setPricingStrategy(
            pricingFromChoice(ask("  [1] Standard  [2] Express  [3] Same-day: ")));
        std::cout << "  Pricing is now " << m.pricingStrategy().name() << '\n';
      } else if (choice == "9") {
        m.setAssignmentStrategy(
            assignmentFromChoice(ask("  [1] Least loaded  [2] Fastest delivery: ")));
        std::cout << "  Assignment is now " << m.assignmentStrategy().name() << '\n';
      } else {
        std::cout << "  Unknown option.\n";
      }
    } catch (const EndOfInput&) {
      std::cout << '\n';
      return 0;
    } catch (const std::exception& e) {
      std::cout << "  Error: " << e.what() << '\n';
    }
  }
}

}  // namespace

int main(int argc, char* argv[]) {
  const std::string arg = argc > 1 ? argv[1] : "";
  if (arg == "--help" || arg == "-h") {
    std::cout << "Usage: courier_app [--demo]\n";
    return 0;
  }
  try {
    return arg == "--demo" ? runDemo() : runInteractive();
  } catch (const std::exception& e) {
    std::cerr << "Fatal error: " << e.what() << '\n';
    return 1;
  }
}
