#include "Abstractions/system.h"
#include "Abstractions/shields.h"
#include "Abstractions/weapons.h"

#include "Implementors/core.h"
#include "Implementors/antimatter_core.h"
#include "Implementors/plasma_core.h"

#include <memory>
#include <iostream>

int main() {
    std::unique_ptr<ShipSystem> sys = std::make_unique<WeaponsSystem>(std::make_shared<PlasmaCore>());
    std::cout << sys -> Operate();

    return 0;
}