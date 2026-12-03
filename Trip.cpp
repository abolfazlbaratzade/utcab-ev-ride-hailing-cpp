#include "Trip.h"
#include <utility>

Trip::Trip(int id, std::string username, Point origin, Point destination)
    : id_(id), username_(std::move(username)), origin_(origin),
      destination_(destination), state_(TripState::Waiting), carId_(-1) {}

int Trip::id() const { return id_; }
const std::string& Trip::username() const { return username_; }
const Point& Trip::origin() const { return origin_; }
const Point& Trip::destination() const { return destination_; }
TripState Trip::state() const { return state_; }
int Trip::carId() const { return carId_; }
int Trip::distance() const { return origin_.distanceTo(destination_); }
long long Trip::cost() const { return static_cast<long long>(distance()) * kCostPerDistance; }
void Trip::assignTo(int carId) { carId_ = carId; state_ = TripState::Assigned; }
void Trip::begin() { state_ = TripState::OnTrip; }
void Trip::complete() { state_ = TripState::Completed; }
void Trip::cancel() { state_ = TripState::Cancelled; }