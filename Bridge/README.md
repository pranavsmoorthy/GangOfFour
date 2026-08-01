# Problem Statement: AstroFleet Power and Systems Bridge

## Background
The AstroFleet engineering corps is facing a "class explosion" crisis. The newest line of starships features various main systems (like Weapons and Shields) and can be outfitted with different types of power cores (like Plasma and Antimatter).

Initially, junior engineers tried to use standard inheritance, creating classes like `PlasmaWeaponsSystem`, `AntimatterWeaponsSystem`, `PlasmaShieldSystem`, and `AntimatterShieldSystem`. As new systems and power cores are invented, this hierarchy is growing exponentially and becoming impossible to maintain. 

Your task is to solve this Cartesian product problem by refactoring the architecture using the **Bridge** design pattern.

## Objective
Decouple the ship's systems (the Abstraction) from the power cores (the Implementation) so that the two hierarchies can vary and be extended independently.

## Requirements

```mermaid

flowchart TD
    client[Client]
    abstraction[Abstraction]
    refinedAbstraction1[Refined Abstraction]
    refinedAbstraction2[Refined Abstraction]
    implementor[Implementor]
    concreteImplementor1[Concrete Implementor]
    concreteImplementor2[Concrete Implementor]

    subgraph refinedAbstractions[Refined Abstractions]
        refinedAbstraction1
        refinedAbstraction2
    end

    subgraph concreteImplementors[Concrete Implementors]
        concreteImplementor1
        concreteImplementor2
    end

    client --> abstraction
    abstraction --> refinedAbstraction1
    abstraction --> refinedAbstraction2
    refinedAbstractions --> implementor
    implementor --> concreteImplementor1
    implementor --> concreteImplementor2
    concreteImplementors --> client

```

### 1. The Implementor (Power Source)
Design an interface or abstract base class named `PowerCore`. It must have:
* A pure virtual function `std::string generatePower() const`
* A virtual destructor.

### 2. The Concrete Implementors
Create two concrete classes that inherit from `PowerCore`:
* `PlasmaCore`: `generatePower()` should return `"Plasma Energy"`.
* `AntimatterCore`: `generatePower()` should return `"Antimatter Energy"`.

### 3. The Abstraction (Ship System)
Design an abstract base class named `ShipSystem`. It must contain:
* A protected member variable representing the bridge to the implementor (e.g., `std::shared_ptr<PowerCore> powerSource`).
* A constructor that accepts and assigns this power source.
* A pure virtual function `std::string operate() const`.
* A virtual destructor.

### 4. The Refined Abstractions
Create two concrete classes that inherit from `ShipSystem`. They should use their inherited power source to perform operations.
* `WeaponsSystem`: `operate()` should return a string formatted as: `"Firing weapons powered by: [Result of powerSource->generatePower()]"`
* `ShieldSystem`: `operate()` should return a string formatted as: `"Raising shields powered by: [Result of powerSource->generatePower()]"`

*(Note: Ensure you use modern C++ features and standard `<string>` and `<memory>` inclusions).*

---

## Test Cases

Once you have implemented your classes, use the following `main.cpp` to verify your solution. If your implementation is correct, this program will compile and run without triggering any assertions. 

```cpp
#include <iostream>
#include <cassert>
#include <memory>
#include <string>

// Include your header files here

void runTests() {
    // 1. Create the power cores (Implementors)
    std::shared_ptr<PowerCore> plasma = std::make_shared<PlasmaCore>();
    std::shared_ptr<PowerCore> antimatter = std::make_shared<AntimatterCore>();
    
    // 2. Bridge them with the systems (Abstractions)
    std::unique_ptr<ShipSystem> plasmaWeapons = std::make_unique<WeaponsSystem>(plasma);
    std::unique_ptr<ShipSystem> antimatterWeapons = std::make_unique<WeaponsSystem>(antimatter);
    std::unique_ptr<ShipSystem> plasmaShields = std::make_unique<ShieldSystem>(plasma);
    std::unique_ptr<ShipSystem> antimatterShields = std::make_unique<ShieldSystem>(antimatter);
    
    // 3. Test operations
    assert(plasmaWeapons->operate() == "Firing weapons powered by: Plasma Energy");
    assert(antimatterWeapons->operate() == "Firing weapons powered by: Antimatter Energy");
    
    assert(plasmaShields->operate() == "Raising shields powered by: Plasma Energy");
    assert(antimatterShields->operate() == "Raising shields powered by: Antimatter Energy");
    
    std::cout << "All test cases passed successfully! You have implemented the Bridge Pattern." << std::endl;
}

int main() {
    runTests();
    return 0;
}
```
