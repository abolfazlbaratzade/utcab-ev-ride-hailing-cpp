#ifndef UTCAB_TRIP_H
#define UTCAB_TRIP_H

#include "Point.h"
#include <string>

inline constexpr long long kCostPerDistance = 1000;

enum class TripState { Waiting, Assigned, OnTrip, Completed, Cancelled };

class Trip {
public:
    Trip(int id, std::string username, Point origin, Point destination);
    int id() const;
    const std::string& username() const;
    const Point& origin() const;
    const Point& destination() const;
    TripState state() const;
    int carId() const;
    int distance() const;
    long long cost() const;
    void assignTo(int carId);
    void begin();
    void complete();
    void cancel();

private:
    int id_;
    std::string username_;
    Point origin_;
    Point destination_;
    TripState state_;
    int carId_;
};

#endif