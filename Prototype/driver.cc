#include "registry.h"

#include "Drones/drone.h"
#include "Drones/mining.h"
#include "Drones/scout.h"

#include <iostream>
#include <memory>
#include <string>

int main() {
    std::unique_ptr<DroneRegistry> registry = std::make_unique<DroneRegistry>();

    registry -> RegisterPrototype("mining", std::make_unique<MinerDrone>(93283));
    registry -> RegisterPrototype("scout", std::make_unique<ScoutDrone>(38483));

    std::cout << registry -> SpawnDrone("mining") -> Report() << std::endl;
    std::cout << registry -> SpawnDrone("mining") -> Report() << std::endl;
    std::cout << registry -> SpawnDrone("scout") -> Report() << std::endl;

    return 0;
}