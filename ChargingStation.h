#ifndef UTCAB_CHARGING_STATION_H
#define UTCAB_CHARGING_STATION_H

#include "ChargingPort.h"
#include "Point.h"
#include <string>
#include <vector>

class ChargingStation {
public:
    ChargingStation(int id, std::string name, Point position, int capacity);
    int id() const;
    const std::string& name() const;
    const Point& position() const;
    int freePortIndex() const;
    bool reservePort(int index, int carId);
    bool connectCar(int index, int carId);
    bool releasePort(int index, int carId);
private:
    int id_;
    std::string name_;
    Point position_;
    std::vector<ChargingPort> ports_;
};

#endif