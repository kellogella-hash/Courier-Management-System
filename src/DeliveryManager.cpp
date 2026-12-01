#include "courier/DeliveryManager.hpp"

#include <algorithm>
#include <stdexcept>
#include <utility>

#include "courier/CourierFactory.hpp"

namespace courier {

DeliveryManager::DeliveryManager()
    : DeliveryManager(std::make_unique<StandardPricing>(),
                      std::make_unique<LeastLoadedAssignment>()) {}

DeliveryManager::DeliveryManager(std::unique_ptr<PricingStrategy> pricing,
                                 std::unique_ptr<AssignmentStrategy> assignment) {
  setPricingStrategy(std::move(pricing));
  setAssignmentStrategy(std::move(assignment));
}

void DeliveryManager::setPricingStrategy(std::unique_ptr<PricingStrategy> pricing) {
  if (!pricing) throw std::invalid_argument("Pricing strategy must not be null");
  pricing_ = std::move(pricing);
}

void DeliveryManager::setAssignmentStrategy(std::unique_ptr<AssignmentStrategy> assignment) {
  if (!assignment) throw std::invalid_argument("Assignment strategy must not be null");
  assignment_ = std::move(assignment);
}

void DeliveryManager::addObserver(ParcelObserver* observer) {
  if (observer == nullptr) return;
  if (std::find(observers_.begin(), observers_.end(), observer) != observers_.end()) return;
  observers_.push_back(observer);
  for (auto& parcel : parcels_) parcel->attach(observer);
}

const Courier& DeliveryManager::addCourier(const std::string& type, const std::string& name) {
  // Build the courier first: if the factory throws, the id counter is not advanced
  const std::string id = "C" + std::to_string(nextCourierNumber_);
  couriers_.push_back(CourierFactory::create(type, id, name));
  ++nextCourierNumber_;
  return *couriers_.back();
}

const Parcel& DeliveryManager::createParcel(const std::string& sender,
                                            const std::string& recipient,
                                            const std::string& address, double weightKg,
                                            double distanceKm) {
  const std::string id = "P" + std::to_string(nextParcelNumber_);
  auto parcel = std::make_unique<Parcel>(id, sender, recipient, address, weightKg, distanceKm);
  ++nextParcelNumber_;
  for (ParcelObserver* observer : observers_) parcel->attach(observer);
  parcels_.push_back(std::move(parcel));
  return *parcels_.back();
}

const Courier* DeliveryManager::assign(const std::string& parcelId) {
  Parcel& p = findParcel(parcelId);
  if (p.isAssigned()) {
    throw std::logic_error("Parcel " + parcelId + " is already assigned to " + p.courierId());
  }
  if (p.status() != ParcelStatus::Created) {
    throw std::logic_error("Parcel " + parcelId + " can only be assigned while it is Created");
  }

  std::vector<Courier*> candidates;
  candidates.reserve(couriers_.size());
  for (auto& c : couriers_) candidates.push_back(c.get());

  Courier* chosen = assignment_->choose(p, candidates);
  if (chosen == nullptr) return nullptr;

  chosen->addParcel(p.id());
  p.assignCourier(chosen->id());
  return chosen;
}

void DeliveryManager::pickUp(const std::string& parcelId) {
  Parcel& p = findParcel(parcelId);
  if (!p.isAssigned()) {
    throw std::logic_error("Parcel " + parcelId + " must be assigned to a courier before pick-up");
  }
  p.pickUp();
}

void DeliveryManager::startTransit(const std::string& parcelId) {
  findParcel(parcelId).startTransit();
}

void DeliveryManager::deliver(const std::string& parcelId) {
  Parcel& p = findParcel(parcelId);
  p.deliver();
  releaseCourier(p);
}

void DeliveryManager::fail(const std::string& parcelId, const std::string& reason) {
  Parcel& p = findParcel(parcelId);
  p.fail(reason);
  releaseCourier(p);
}

double DeliveryManager::quote(const std::string& parcelId) const {
  return pricing_->price(parcel(parcelId));
}

const Parcel& DeliveryManager::parcel(const std::string& parcelId) const {
  for (const auto& p : parcels_) {
    if (p->id() == parcelId) return *p;
  }
  throw std::out_of_range("No parcel with id '" + parcelId + "'");
}

const Courier& DeliveryManager::courier(const std::string& courierId) const {
  for (const auto& c : couriers_) {
    if (c->id() == courierId) return *c;
  }
  throw std::out_of_range("No courier with id '" + courierId + "'");
}

Parcel& DeliveryManager::findParcel(const std::string& parcelId) {
  return const_cast<Parcel&>(static_cast<const DeliveryManager&>(*this).parcel(parcelId));
}

Courier& DeliveryManager::findCourier(const std::string& courierId) {
  return const_cast<Courier&>(static_cast<const DeliveryManager&>(*this).courier(courierId));
}

std::vector<const Parcel*> DeliveryManager::parcels() const {
  std::vector<const Parcel*> result;
  for (const auto& p : parcels_) result.push_back(p.get());
  return result;
}

std::vector<const Courier*> DeliveryManager::couriers() const {
  std::vector<const Courier*> result;
  for (const auto& c : couriers_) result.push_back(c.get());
  return result;
}

void DeliveryManager::releaseCourier(const Parcel& parcel) {
  if (parcel.isAssigned()) findCourier(parcel.courierId()).removeParcel(parcel.id());
}

}  // namespace courier
