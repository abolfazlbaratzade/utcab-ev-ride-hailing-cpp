#ifndef UTCAB_SYSTEM_H
#define UTCAB_SYSTEM_H

#include "Car.h"
#include "ChargingStation.h"
#include "Trip.h"
#include "User.h"
#include <iosfwd>
#include <map>
#include <string>
#include <vector>

class System {
public:
    bool loadUsers(const std::string& path);
    bool loadCars(const std::string& path);
    bool loadStations(const std::string& path);
    void run(std::istream& input, std::ostream& output);

private:
    static constexpr int kEmergencyBattery = 10;
    static constexpr int kChargingThreshold = 30;

    std::map<std::string, User> users_;
    std::map<int, Car> cars_;
    std::map<int, ChargingStation> stations_;
    std::map<int, Trip> trips_;
    std::vector<int> waitingQueue_;
    int nextTripId_ = 1;

    User* findUser(const std::string& username);
    Car* findCar(int id);
    Trip* findTrip(int id);
    ChargingStation* findStation(int id);
    bool hasActiveTrip(const std::string& username) const;
    bool findNearestStation(const Point& from, int& stationId, int& portIndex,
                            int& distance) const;
    bool carEligible(const Car& car, const Trip& trip,
                     int& reserveStationId, int& reservePortIndex) const;
    Car* bestCarFor(const Trip& trip, int& stationId, int& portIndex);
    bool assignTrip(Trip& trip, Car& car, int stationId, int portIndex);
    void matchWaitingTrips(std::ostream& output);

    void requestTrip(const std::string& username, int ox, int oy, int dx, int dy, std::ostream& output);
    void cancelTrip(const std::string& username, int tripId, std::ostream& output);
    void chargeWallet(const std::string& username, long long amount, std::ostream& output);
    void userReport(const std::string& username, std::ostream& output);
    void carArrivalOrigin(int carId, std::ostream& output);
    void carArrivalDestination(int carId, std::ostream& output);
    void carArrivalStation(int carId, std::ostream& output);
    void carFullyCharged(int carId, std::ostream& output);
};

#endif