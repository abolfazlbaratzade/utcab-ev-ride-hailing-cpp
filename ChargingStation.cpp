#include "ChargingStation.h"
#include <utility>

ChargingStation::ChargingStation(int id, std::string name, Point position, int capacity)
    : id_(id), name_(std::move(name)), position_(position),
      ports_(static_cast<std::size_t>(capacity)) {}
int ChargingStation::id() const { return id_; }
const std::string& ChargingStation::name() const { return name_; }
const Point& ChargingStation::position() const { return position_; }
int ChargingStation::freePortIndex() const {
    for (std::size_t i = 0; i < ports_.size(); ++i)
        if (ports_[i].state() == PortState::Free) return static_cast<int>(i);
    return -1;
}
bool ChargingStation::reservePort(int index, int carId) {
    return index >= 0 && static_cast<std::size_t>(index) < ports_.size()
        && ports_[static_cast<std::size_t>(index)].reserveFor(carId);
}
bool ChargingStation::connectCar(int index, int carId) {
    return index >= 0 && static_cast<std::size_t>(index) < ports_.size()
        && ports_[static_cast<std::size_t>(index)].occupyFor(carId);
}
bool ChargingStation::releasePort(int index, int carId) {
    return index >= 0 && static_cast<std::size_t>(index) < ports_.size()
        && ports_[static_cast<std::size_t>(index)].releaseFor(carId);
}
