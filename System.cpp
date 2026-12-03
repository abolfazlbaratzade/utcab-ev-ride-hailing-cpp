#include "System.h"
#include <algorithm>
#include <fstream>
#include <iostream>
#include <sstream>
#include <tuple>

namespace {
std::vector<std::string> splitCsv(const std::string& line) {
    std::vector<std::string> fields;
    std::stringstream stream(line);
    std::string field;
    while (std::getline(stream, field, ',')) fields.push_back(field);
    return fields;
}
}

bool System::loadUsers(const std::string& path) {
    std::ifstream file(path);
    if (!file) return false;
    std::string line;
    std::getline(file, line);
    while (std::getline(file, line)) {
        auto f = splitCsv(line);
        if (f.size() != 3) return false;
        users_.emplace(f[0], User(f[0], std::stoll(f[1]), std::stoll(f[2])));
    }
    return true;
}

bool System::loadCars(const std::string& path) {
    std::ifstream file(path);
    if (!file) return false;
    std::string line;
    std::getline(file, line);
    while (std::getline(file, line)) {
        auto f = splitCsv(line);
        if (f.size() != 6) return false;
        int id = std::stoi(f[0]);
        cars_.emplace(id, Car(id, f[1], Point(std::stoi(f[2]), std::stoi(f[3])),
                              std::stoi(f[4]), std::stoi(f[5])));
    }
    return true;
}

bool System::loadStations(const std::string& path) {
    std::ifstream file(path);
    if (!file) return false;
    std::string line;
    std::getline(file, line);
    while (std::getline(file, line)) {
        auto f = splitCsv(line);
        if (f.size() != 5) return false;
        int id = std::stoi(f[0]);
        stations_.emplace(id, ChargingStation(id, f[1],
            Point(std::stoi(f[2]), std::stoi(f[3])), std::stoi(f[4])));
    }
    return true;
}

User* System::findUser(const std::string& name) {
    auto it = users_.find(name);
    return it == users_.end() ? nullptr : &it->second;
}

Car* System::findCar(int id) {
    auto it = cars_.find(id);
    return it == cars_.end() ? nullptr : &it->second;
}

Trip* System::findTrip(int id) {
    auto it = trips_.find(id);
    return it == trips_.end() ? nullptr : &it->second;
}

ChargingStation* System::findStation(int id) {
    auto it = stations_.find(id);
    return it == stations_.end() ? nullptr : &it->second;
}

bool System::hasActiveTrip(const std::string& username) const {
    for (const auto& [id, trip] : trips_) {
        (void)id;
        if (trip.username() == username &&
            (trip.state() == TripState::Waiting || trip.state() == TripState::Assigned ||
             trip.state() == TripState::OnTrip)) return true;
    }
    return false;
}

bool System::findNearestStation(const Point& from, int& stationId, int& portIndex,
                                int& distance) const {
    bool found = false;
    for (const auto& [id, station] : stations_) {
        int port = station.freePortIndex();
        if (port < 0) continue;
        int d = from.distanceTo(station.position());
        if (!found || std::tie(d, id) < std::tie(distance, stationId)) {
            found = true;
            stationId = id;
            portIndex = port;
            distance = d;
        }
    }
    return found;
}

bool System::carEligible(const Car& car, const Trip& trip,
                         int& reserveStationId, int& reservePortIndex) const {
    if (!car.isIdle()) return false;
    const int toOrigin = car.position().distanceTo(trip.origin());
    const int tripDistance = trip.distance();
    int nearestId = -1, nearestPort = -1, stationDistance = 0;
    if (!findNearestStation(trip.destination(), nearestId, nearestPort, stationDistance))
        return false;

    const int totalDistance = toOrigin + tripDistance + stationDistance;
    if (car.battery() - totalDistance * car.consumption() < kEmergencyBattery)
        return false;

    const int batteryAtDestination =
        car.battery() - (toOrigin + tripDistance) * car.consumption();
    if (batteryAtDestination <= kChargingThreshold) {
        reserveStationId = nearestId;
        reservePortIndex = nearestPort;
    } else {
        reserveStationId = -1;
        reservePortIndex = -1;
    }
    return true;
}

Car* System::bestCarFor(const Trip& trip, int& stationId, int& portIndex) {
    Car* best = nullptr;
    int bestDistance = 0, bestBattery = 0;
    int bestStation = -1, bestPort = -1;
    for (auto& [id, car] : cars_) {
        int sid = -1, pidx = -1;
        if (!carEligible(car, trip, sid, pidx)) continue;
        int d = car.position().distanceTo(trip.origin());
        if (!best || std::tuple{d, -car.battery(), id} <
                     std::tuple{bestDistance, -bestBattery, best->id()}) {
            best = &car;
            bestDistance = d;
            bestBattery = car.battery();
            bestStation = sid;
            bestPort = pidx;
        }
    }
    stationId = bestStation;
    portIndex = bestPort;
    return best;
}

bool System::assignTrip(Trip& trip, Car& car, int stationId, int portIndex) {
    if (stationId >= 0) {
        ChargingStation* station = findStation(stationId);
        if (!station || !station->reservePort(portIndex, car.id())) return false;
        car.reserveChargingPort(stationId, portIndex);
    }
    car.assignTrip(trip.id());
    trip.assignTo(car.id());
    return true;
}

void System::matchWaitingTrips(std::ostream& output) {
    std::size_t i = 0;
    while (i < waitingQueue_.size()) {
        Trip* trip = findTrip(waitingQueue_[i]);
        if (!trip || trip->state() != TripState::Waiting) {
            waitingQueue_.erase(waitingQueue_.begin() + static_cast<long>(i));
            continue;
        }
        int stationId = -1, portIndex = -1;
        Car* car = bestCarFor(*trip, stationId, portIndex);
        if (!car) { ++i; continue; }
        if (!assignTrip(*trip, *car, stationId, portIndex)) { ++i; continue; }
        output << "Trip " << trip->id() << " assigned to car " << car->id() << ".\n";
        waitingQueue_.erase(waitingQueue_.begin() + static_cast<long>(i));
    }
}

void System::requestTrip(const std::string& username, int ox, int oy, int dx, int dy,
                         std::ostream& output) {
    User* user = findUser(username);
    if (!user) return;
    if (hasActiveTrip(username)) {
        output << "You already have a trip in the system.\n";
        return;
    }
    Point origin(ox, oy), destination(dx, dy);
    long long cost = static_cast<long long>(origin.distanceTo(destination)) * kCostPerDistance;
    if (!user->canAfford(cost)) {
        output << "There is not enough credit in your balance.\n";
        return;
    }
    const int id = nextTripId_++;
    trips_.emplace(id, Trip(id, username, origin, destination));
    Trip& trip = trips_.at(id);

    int stationId = -1, portIndex = -1;
    Car* car = bestCarFor(trip, stationId, portIndex);
    if (car && assignTrip(trip, *car, stationId, portIndex)) {
        output << "Trip " << id << " assigned to car " << car->id() << ".\n";
    } else {
        waitingQueue_.push_back(id);
        output << "Your trip with trip id " << id << " was added to the queue.\n";
    }
}

void System::cancelTrip(const std::string& username, int tripId, std::ostream& output) {
    Trip* trip = findTrip(tripId);
    if (!trip || trip->username() != username || trip->state() != TripState::Waiting) {
        output << "Trip cannot be canceled.\n";
        return;
    }
    trip->cancel();
    waitingQueue_.erase(std::remove(waitingQueue_.begin(), waitingQueue_.end(), tripId),
                        waitingQueue_.end());
    output << "Trip " << tripId << " canceled successfully.\n";
}

void System::chargeWallet(const std::string& username, long long amount, std::ostream& output) {
    if (User* user = findUser(username)) user->charge(amount);
    output << "Credit successfully added to your balance.\n";
}

void System::userReport(const std::string& username, std::ostream& output) {
    User* user = findUser(username);
    if (!user) return;
    output << "Username: " << user->username() << '\n'
           << "Balance: " << user->balance() << '\n'
           << "Debt: " << user->debt() << '\n';
    for (const auto& [id, trip] : trips_) {
        if (trip.username() != username) continue;
        if (trip.state() == TripState::Waiting) {
            output << "Status: Waiting in queue (Trip ID: " << id << ")\n";
            return;
        }
        if (trip.state() == TripState::Assigned || trip.state() == TripState::OnTrip) {
            output << "Status: On trip (Trip ID: " << id << ", Car ID: "
                   << trip.carId() << ")\n";
            return;
        }
    }
    output << "Status: Idle\n";
}

void System::carArrivalOrigin(int carId, std::ostream& output) {
    Car* car = findCar(carId);
    if (!car) { output << "Car " << carId << " not found.\n"; return; }
    if (car->state() != CarState::Assigned) {
        output << "Car " << carId << " is not en route to any origin.\n"; return;
    }
    Trip* trip = findTrip(car->activeTripId());
    if (!trip || !car->arriveAtOrigin(trip->origin())) return;
    trip->begin();
    output << "Car " << carId << " arrived at origin.\n";
}

void System::carArrivalDestination(int carId, std::ostream& output) {
    Car* car = findCar(carId);
    if (!car) { output << "Car " << carId << " not found.\n"; return; }
    if (car->state() != CarState::OnTrip) {
        output << "Car " << carId << " is not on any trip.\n"; return; }
    Trip* trip = findTrip(car->activeTripId());
    if (!trip) return;
    const long long cost = trip->cost();
    const std::string username = trip->username();
    User* user = findUser(username);
    if (!car->arriveAtDestination(trip->destination())) return;
    if (user) user->pay(cost);
    trip->complete();

    output << "Car " << carId << " arrived at destination.\n";
    if (car->battery() <= kChargingThreshold) {
        car->beginChargingRoute();
    } else {
        matchWaitingTrips(output);
    }
}

void System::carArrivalStation(int carId, std::ostream& output) {
    Car* car = findCar(carId);
    if (!car) { output << "Car " << carId << " not found.\n"; return; }
    if (car->state() != CarState::EnRouteStation) {
        output << "Car " << carId << " is not en route to any charging station.\n"; return;
    }
    ChargingStation* station = findStation(car->reservedStationId());
    if (!station || !car->arriveAtStation(station->position()) ||
        !station->connectCar(car->reservedPortIndex(), carId)) return;
    output << "Car " << carId << " arrived at charging station.\n";
}

void System::carFullyCharged(int carId, std::ostream& output) {
    Car* car = findCar(carId);
    if (!car) { output << "Car " << carId << " not found.\n"; return; }
    if (car->state() != CarState::Charging) {
        output << "Car " << carId << " is not charging.\n"; return;
    }
    int sid = car->reservedStationId(), pidx = car->reservedPortIndex();
    ChargingStation* station = findStation(sid);
    if (station) station->releasePort(pidx, carId);
    car->finishCharging();
    output << "Car " << carId << " is fully charged and ready for service.\n";
    matchWaitingTrips(output);
}

void System::run(std::istream& input, std::ostream& output) {
    std::string line;
    while (std::getline(input, line)) {
        if (line.empty()) continue;
        std::istringstream command(line);
        std::string op, username;
        if (!(command >> op)) continue;
        if (op == "request_trip") {
            int ox, oy, dx, dy;
            if (command >> username >> ox >> oy >> dx >> dy) {
                requestTrip(username, ox, oy, dx, dy, output);
            }
        } else if (op == "cancel_trip_request") {
            int id;
            if (command >> username >> id) cancelTrip(username, id, output);
        } else if (op == "charge_wallet") {
            long long amount;
            if (command >> username >> amount) chargeWallet(username, amount, output);
        } else if (op == "user_report") {
            if (command >> username) userReport(username, output);
        } else if (op == "car_arrival_origin" || op == "car_arrival_destination" ||
                   op == "car_arrival_station" || op == "car_fully_charged") {
            int id;
            if (!(command >> id)) continue;
            if (op == "car_arrival_origin") carArrivalOrigin(id, output);
            else if (op == "car_arrival_destination") carArrivalDestination(id, output);
            else if (op == "car_arrival_station") carArrivalStation(id, output);
            else carFullyCharged(id, output);
        }
    }
}