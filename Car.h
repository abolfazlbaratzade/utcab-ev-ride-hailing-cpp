#ifndef UTCAB_CAR_H
#define UTCAB_CAR_H

#include "Point.h"
#include <string>

enum class CarState { Idle, Assigned, OnTrip, EnRouteStation, Charging };

class Car {
public:
    Car(int id, std::string model, Point position, int battery, int consumption);

    int id() const;
    const std::string& model() const;
    const Point& position() const;
    int battery() const;
    int consumption() const;
    CarState state() const;
    bool isIdle() const;

    void assignTrip(int tripId);
    void reserveChargingPort(int stationId, int portIndex);
    bool arriveAtOrigin(const Point& origin);
    bool arriveAtDestination(const Point& destination);
    void beginChargingRoute();
    bool arriveAtStation(const Point& stationPosition);
    bool finishCharging();

    int activeTripId() const;
    int reservedStationId() const;
    int reservedPortIndex() const;

private:
    int id_;
    std::string model_;
    Point position_;
    int battery_;
    int consumption_;
    CarState state_;
    int activeTripId_;
    int stationId_;
    int portIndex_;

    void consumeDistance(int distance);
};

#endif