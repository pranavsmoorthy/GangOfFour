#include "systems.h"
#include "computer.h"

#include "Commands/command.h"
#include "Commands/shield.h"
#include "Commands/laser.h"

#include <iostream>
#include <memory>
#include <string>
#include <vector>

int main() {
    auto shipSystems = std::make_shared<ShipSystems>();
    TacticalComputer computer;

    auto raiseShields = std::make_unique<ShieldCommand>(shipSystems);
    auto shootLasers = std::make_unique<LaserCommand>(shipSystems);
    auto shootLasersAgain = std::make_unique<LaserCommand>(shipSystems);

    computer.AddCommand(std::move(raiseShields));
    computer.AddCommand(std::move(shootLasers));
    computer.AddCommand(std::move(shootLasersAgain));

    std::vector<std::string> results = computer.ExecuteAll();

    for (const std::string& r : results) {
        std::cout << r << std::endl;
    }

    return 0;
}