#include "ChargingPort.h"

ChargingPort::ChargingPort() : state_(PortState::Free), carId_(-1) {}

PortState ChargingPort::state() const { return state_; }

int ChargingPort::carId() const { return carId_; }

bool ChargingPort::reserveFor(int carId) {
    if (state_ != PortState::Free) return false;
    state_ = PortState::Reserved;
    carId_ = carId;
    return true;
}

bool ChargingPort::occupyFor(int carId) {
    if (state_ != PortState::Reserved || carId_ != carId) return false;
    state_ = PortState::Occupied;
    return true;
}

bool ChargingPort::releaseFor(int carId) {
    if (state_ != PortState::Occupied || carId_ != carId) return false;
    state_ = PortState::Free;
    carId_ = -1;
    return true;
}