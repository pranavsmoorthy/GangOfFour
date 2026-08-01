# Problem Statement: AstroFleet Modular Power Grid

## Background
AstroFleet starships are marvels of modular engineering. A ship is made up of complex subsystems (like Weapon Bays or Engineering Decks), which are in turn made up of smaller subsystems or individual parts (like a single Laser Cannon or an Energy Relay).

The Chief Engineer needs a way to calculate the total power draw of the ship. Currently, they have to write different code to iterate through individual parts versus complex subsystems, leading to a tangled mess of type-checking. Your task is to unify this structure using the **Composite** design pattern.

## Objective
Design a system where individual ship parts (Leaves) and complex subsystems (Composites) share the same interface. This will allow the ship's computer to calculate the power draw of any component, whether it's a single tiny relay or an entire deck, using the exact same method call.

## Requirements

```mermaid

flowchart TD
    client[Client]
    component[Component]
    leaf1[Leaf]
    leaf2[Leaf]
    composite1[Composite]
    leaf3[Leaf]
    composite2[Composite]
    ...[...]

    client --> component
    component --> leaf1
    component --> leaf2
    component --> composite1
    composite1 --> leaf3
    composite1 --> composite2
    composite2 --> ...

```

### 1. The Component Interface
Design an abstract base class named `ShipComponent`. It must have:
* A pure virtual function `std::string getName() const`
* A pure virtual function `int getPowerDraw() const`
* A virtual destructor.

### 2. The Leaf (Individual Part)
Design a concrete class named `BasicPart` that inherits from `ShipComponent`. 
* It must have a constructor `BasicPart(const std::string& name, int powerDraw)`.
* It should return its specific name and power draw when the respective interface methods are called.

### 3. The Composite (Complex Subsystem)
Design a concrete class named `Subsystem` that inherits from `ShipComponent`.
* It must have a constructor `Subsystem(const std::string& name)`.
* It must internally manage a collection of child components (e.g., `std::vector<std::unique_ptr<ShipComponent>>`).
* It must have a method `void addComponent(std::unique_ptr<ShipComponent> component)` to add a child to its collection.
* When `getName()` is called, it should just return its own name.
* When `getPowerDraw()` is called, it must iterate through all its child components, sum up their power draws, and return the total.

*(Note: Ensure you use modern C++ features, `<string>`, `<vector>`, and `<memory>` inclusions).*

---

## Test Cases

Once you have implemented your classes, use the following `main.cpp` to verify your solution. If your implementation is correct, this program will compile and run without triggering any assertions. 

```cpp
#include <iostream>
#include <cassert>
#include <memory>
#include <string>
#include <vector>

// Include your header files here

void runTests() {
    // 1. Create individual parts (Leaves)
    auto laser1 = std::make_unique<BasicPart>("Port Laser", 150);
    auto laser2 = std::make_unique<BasicPart>("Starboard Laser", 150);
    auto targeting = std::make_unique<BasicPart>("Targeting Computer", 50);
    
    auto lifeSupport = std::make_unique<BasicPart>("Life Support", 300);
    auto hyperdrive = std::make_unique<BasicPart>("Hyperdrive", 5000);

    // 2. Create a smaller Subsystem (Composite) and add parts to it
    auto weaponsBay = std::make_unique<Subsystem>("Forward Weapons Bay");
    weaponsBay->addComponent(std::move(laser1));
    weaponsBay->addComponent(std::move(laser2));
    weaponsBay->addComponent(std::move(targeting));
    
    // Test the Weapons Bay isolated power draw (150 + 150 + 50)
    assert(weaponsBay->getName() == "Forward Weapons Bay");
    assert(weaponsBay->getPowerDraw() == 350);

    // 3. Create the main Ship (Composite) and add both parts and subsystems
    auto starship = std::make_unique<Subsystem>("USS Voyager");
    starship->addComponent(std::move(weaponsBay)); // Adding a composite
    starship->addComponent(std::move(lifeSupport)); // Adding a leaf
    starship->addComponent(std::move(hyperdrive));  // Adding a leaf
    
    // Test the total ship power draw (350 + 300 + 5000)
    assert(starship->getName() == "USS Voyager");
    assert(starship->getPowerDraw() == 5650);

    std::cout << "All test cases passed successfully! You have implemented the Composite Pattern." << std::endl;
}

int main() {
    runTests();
    return 0;
}
```