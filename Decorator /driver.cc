#include "Component/base.h"
#include "Component/standard.h"

#include "Decorator/upgrade.h"
#include "Decorator/armor.h"
#include "Decorator/energy.h"

#include <iostream>
#include <memory>
#include <string>

int main() {
    std::unique_ptr<BaseSuit> suit = std::make_unique<StandardSuit>();
    std::cout << suit -> GetDescription() << " " << suit -> GetArmorRating() << std::endl;

    suit = std::make_unique<Armor>(std::move(suit));
    std::cout << suit -> GetDescription() << " " << suit -> GetArmorRating() << std::endl;

    suit = std::make_unique<EnergyShield>(std::move(suit));
    std::cout << suit -> GetDescription() << " " << suit -> GetArmorRating() << std::endl;

    return 0;
}