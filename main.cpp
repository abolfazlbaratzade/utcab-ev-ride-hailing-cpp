#include "System.h"
#include <iostream>

int main(int argc, char* argv[]) {
    if (argc != 4) return 1;

    System system;
    if (!system.loadUsers(argv[1]) ||
        !system.loadCars(argv[2]) ||
        !system.loadStations(argv[3])) {
        return 1;
    }

    system.run(std::cin, std::cout);
    return 0;
}