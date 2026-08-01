#include "Mediators/tower.h"

#include "Colleague/base_ship.h"
#include "Colleague/cargo.h"
#include "Colleague/fighter.h"

#include <iostream>
#include <memory>
#include <string>

int main() {
    auto controlTower = std::make_unique<ControlTower>();
    
    auto heavyFreighter = std::make_unique<CargoFreighter>(controlTower.get());
    auto interceptor = std::make_unique<StarFighter>(controlTower.get());

    controlTower -> SetFreighter(heavyFreighter.get());
    controlTower -> SetFighter(interceptor.get());

    heavyFreighter -> Send("RequestDocking");

    std::cout << heavyFreighter -> GetLastMessage() << std::endl;
    std::cout << interceptor -> GetLastMessage() << std::endl;

    interceptor -> Send("EmergencyLaunch");

    std::cout << heavyFreighter -> GetLastMessage() << std::endl;
    std::cout << interceptor -> GetLastMessage() << std::endl;

    return 0;
}