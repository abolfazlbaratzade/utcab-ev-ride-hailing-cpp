# UTCab: Electric Ride-Hailing Simulator (C++)

A command-line simulation of an **electric-car ride-hailing system**, written in object-oriented C++20. Users request trips, the system matches each trip to the best available car, and cars automatically head to charging stations when their battery gets low.

## Features

- **Trip requests** with automatic car assignment, or a waiting queue when no car is eligible
- **Smart matching:** a car is chosen only if it can finish the trip *and* still reach a charging station while keeping an emergency battery reserve
- **Charging management:** ports are reserved in advance, so a car that will run low after a trip already has a port waiting
- **User wallets** with a per-user debt limit, trip cost, and credit top-ups
- **Waiting queue** that is re-checked whenever a car becomes free (after a trip or after charging)
- **Event-driven simulation:** car arrivals are fed in as commands, so the whole system can be tested from plain text input

## How the Rules Work

| Rule | Value |
|---|---|
| Distance | Manhattan distance between points |
| Trip cost | distance x 1000 |
| Emergency battery | 10% (a car must stay at or above this after trip and station detour) |
| Charging threshold | 30% (at or below this, the car goes to charge) |
| Full charge | battery returns to 100% |
| Active trips per user | 1 |

**Car selection for a trip:** among idle cars that stay above the emergency level after driving to the origin, completing the trip, and reaching the nearest free station, the system picks the car **closest to the origin**. Ties are broken by **higher battery**, then by **lower car id**. If the battery at the destination would be at or below the charging threshold, a port at the nearest free station is reserved immediately.

## Design

The code is split into small classes, each with one responsibility:

| Class | Role |
|---|---|
| `Point` | 2D position and Manhattan distance |
| `User` | Wallet balance, debt limit, affordability check |
| `Car` | Position, battery, consumption, and a state machine: `Idle`, `Assigned`, `OnTrip`, `EnRouteStation`, `Charging` |
| `Trip` | Origin, destination, cost, and a state machine: `Waiting`, `Assigned`, `OnTrip`, `Completed`, `Cancelled` |
| `ChargingPort` | Port state machine: `Free`, `Reserved`, `Occupied` |
| `ChargingStation` | A set of ports at a position |
| `System` | Loads data, owns all entities, matches trips, and processes commands |

State transitions are validated inside each class, so invalid events (for example, a car "arriving" at a destination while it is not on a trip) are rejected safely.

## Build

Requires `g++` with C++20 support.

```bash
make        # builds the UTCab executable
make clean  # removes it
```

## Usage

```bash
./UTCab users.csv cars.csv stations.csv < commands.txt
```

The program loads three CSV files, then reads commands from standard input and writes results to standard output. The first line of each CSV is treated as a header and skipped.

### Input files

| File | Columns (in order) |
|---|---|
| `users.csv` | `username, balance, maxDebt` |
| `cars.csv` | `id, model, x, y, battery, consumption` |
| `stations.csv` | `id, name, x, y, capacity` |

### Commands

| Command | Description |
|---|---|
| `request_trip <user> <ox> <oy> <dx> <dy>` | Request a trip |
| `cancel_trip_request <user> <tripId>` | Cancel a trip that is still waiting |
| `charge_wallet <user> <amount>` | Add credit to a wallet |
| `user_report <user>` | Show balance, debt, and trip status |
| `car_arrival_origin <carId>` | Car reached the passenger |
| `car_arrival_destination <carId>` | Car reached the destination (trip is paid and completed) |
| `car_arrival_station <carId>` | Car reached its charging station |
| `car_fully_charged <carId>` | Car finished charging and becomes available |

### Example output messages

```
Trip 1 assigned to car 3.
Your trip with trip id 2 was added to the queue.
Car 3 arrived at origin.
Car 3 arrived at destination.
Car 3 arrived at charging station.
Car 3 is fully charged and ready for service.
```

## Project Structure

```
.
├── main.cpp
├── Point.h
├── User.h / User.cpp
├── Car.h / Car.cpp
├── Trip.h / Trip.cpp
├── ChargingPort.h / ChargingPort.cpp
├── ChargingStation.h / ChargingStation.cpp
├── System.h / System.cpp
└── Makefile
```

## Concepts Practiced

Object-oriented design, encapsulation, state machines, STL containers (`map`, `vector`), file and stream I/O, C++20 features (structured bindings, tuple comparison), and Makefile builds.

## Author

Abolfazl Baratzade, University of Tehran
