#include "basic.h"
#include "component.h"
#include "subsystem.h"

#include <iostream>
#include <cassert>
#include <memory>
#include <string>
#include <vector>

void runTests() {
    // 1. Create individual parts (Leaves)
    auto laser1 = std::make_unique<BasicPart>("Port Laser", 150);
    auto laser2 = std::make_unique<BasicPart>("Starboard Laser", 150);
    auto targeting = std::make_unique<BasicPart>("Targeting Computer", 50);
    
    auto lifeSupport = std::make_unique<BasicPart>("Life Support", 300);
    auto hyperdrive = std::make_unique<BasicPart>("Hyperdrive", 5000);

    // 2. Create a smaller Subsystem (Composite) and add parts to it
    auto weaponsBay = std::make_unique<Subsystem>("Forward Weapons Bay");
    weaponsBay->AddComponent(std::move(laser1));
    weaponsBay->AddComponent(std::move(laser2));
    weaponsBay->AddComponent(std::move(targeting));
    
    // Test the Weapons Bay isolated power draw (150 + 150 + 50)
    assert(weaponsBay->GetName() == "Forward Weapons Bay");
    assert(weaponsBay->GetPowerDraw() == 350);

    // 3. Create the main Ship (Composite) and add both parts and subsystems
    auto starship = std::make_unique<Subsystem>("USS Voyager");
    starship->AddComponent(std::move(weaponsBay)); // Adding a composite
    starship->AddComponent(std::move(lifeSupport)); // Adding a leaf
    starship->AddComponent(std::move(hyperdrive));  // Adding a leaf
    
    // Test the total ship power draw (350 + 300 + 5000)
    assert(starship->GetName() == "USS Voyager");
    assert(starship->GetPowerDraw() == 5650);

    std::cout << "All test cases passed successfully! You have implemented the Composite Pattern." << std::endl;
}

int main() {
    runTests();
    return 0;
}