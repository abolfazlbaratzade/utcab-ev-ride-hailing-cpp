#ifndef UTCAB_CHARGING_PORT_H
#define UTCAB_CHARGING_PORT_H

enum class PortState { Free, Reserved, Occupied };

class ChargingPort {
public:
    ChargingPort();
    PortState state() const;
    int carId() const;
    bool reserveFor(int carId);
    bool occupyFor(int carId);
    bool releaseFor(int carId);
private:
    PortState state_;
    int carId_;
};

#endif