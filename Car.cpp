#include "Car.h"
#include <utility>

Car::Car(int id, std::string model, Point position, int battery, int consumption)
    : id_(id), model_(std::move(model)), position_(position), battery_(battery),
      consumption_(consumption), state_(CarState::Idle), activeTripId_(-1),
      stationId_(-1), portIndex_(-1) {}

int Car::id() const { return id_; }
const std::string& Car::model() const { return model_; }
const Point& Car::position() const { return position_; }
int Car::battery() const { return battery_; }
int Car::consumption() const { return consumption_; }
CarState Car::state() const { return state_; }
bool Car::isIdle() const { return state_ == CarState::Idle; }

void Car::consumeDistance(int distance) {
    battery_ -= distance * consumption_;
}

void Car::assignTrip(int tripId) {
    activeTripId_ = tripId;
    state_ = CarState::Assigned;
}

void Car::reserveChargingPort(int stationId, int portIndex) {
    stationId_ = stationId;
    portIndex_ = portIndex;
}

bool Car::arriveAtOrigin(const Point& origin) {
    if (state_ != CarState::Assigned) return false;
    consumeDistance(position_.distanceTo(origin));
    position_ = origin;
    state_ = CarState::OnTrip;
    return true;
}

bool Car::arriveAtDestination(const Point& destination) {
    if (state_ != CarState::OnTrip) return false;
    consumeDistance(position_.distanceTo(destination));
    position_ = destination;
    state_ = CarState::Idle;
    activeTripId_ = -1;
    return true;
}

void Car::beginChargingRoute() {
    state_ = CarState::EnRouteStation;
}

bool Car::arriveAtStation(const Point& stationPosition) {
    if (state_ != CarState::EnRouteStation) return false;
    consumeDistance(position_.distanceTo(stationPosition));
    position_ = stationPosition;
    state_ = CarState::Charging;
    return true;
}

bool Car::finishCharging() {
    if (state_ != CarState::Charging) return false;
    battery_ = 100;
    state_ = CarState::Idle;
    stationId_ = -1;
    portIndex_ = -1;
    return true;
}

int Car::activeTripId() const { return activeTripId_; }
int Car::reservedStationId() const { return stationId_; }
int Car::reservedPortIndex() const { return portIndex_; }