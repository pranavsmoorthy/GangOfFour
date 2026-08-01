# Problem Statement: AstroFleet Space Suit Upgrades

## Background
AstroFleet "Away Teams" face unpredictable and hazardous environments on alien planets. Depending on the mission, a standard-issue space suit might need extra armor, a jetpack, or an energy shield. 

Originally, the quartermaster tried to design a specific suit class for every possible combination (e.g., `StandardSuitWithArmor`, `StandardSuitWithArmorAndShield`, `StandardSuitWithShield`), but this quickly became unmanageable. You need a system where operatives can dynamically "snap on" new modules to their base suit at runtime. Your task is to implement this modular upgrade system using the **Decorator** design pattern.

## Objective
Design a system where you can attach additional responsibilities (upgrades) to an object (the space suit) dynamically. Decorators provide a flexible alternative to subclassing for extending functionality.

## Requirements

```mermaid

flowchart TD
  component[Component]
  client[Client]
  concreteComponent1[Concrete Component]
  concreteComponent2[Concrete Component]
  decorator[Decorator]
  concreteDecorator1[Concrete Decorator]
  concreteDecorator2[Concrete Decorator]

  subgraph concreteComponents [Concrete Components]
    concreteComponent1
    concreteComponent2
  end

  subgraph concreteDecorators [Concrete Decorators]
    concreteDecorator1
    concreteDecorator2
  end

  client --> decorator
  component --> concreteComponent1;
  component --> concreteComponent2;
  component --> decorator
  decorator --> concreteDecorator1
  decorator --> concreteDecorator2

```

### 1. The Component Interface
Design an abstract base class named `SpaceSuit`. It must have:
* A pure virtual function `std::string getDescription() const`
* A pure virtual function `int getArmorRating() const`
* A virtual destructor.

### 2. The Concrete Component (Base Suit)
Design a concrete class named `StandardSuit` that inherits from `SpaceSuit`.
* `getDescription()` should return `"Standard Suit"`.
* `getArmorRating()` should return `10`.

### 3. The Decorator Base Class
Design an abstract class named `SuitUpgrade` that inherits from `SpaceSuit`.
* It must internally manage a wrapped `SpaceSuit` object using a `std::unique_ptr<SpaceSuit>`.
* It must have a constructor that takes ownership of a `std::unique_ptr<SpaceSuit>` and assigns it to its internal member.
* It must implement the `getDescription()` and `getArmorRating()` methods by simply delegating the calls to the wrapped object (e.g., `return wrappedSuit->getArmorRating();`).

### 4. The Concrete Decorators
Create two concrete upgrade classes that inherit from `SuitUpgrade`. They must call the base class constructor to pass along the wrapped suit.

* **`ArmorPlating`**:
  * `getDescription()` should return `[Wrapped Suit Description] + ", Armor Plating"`.
  * `getArmorRating()` should return `[Wrapped Suit Armor Rating] + 25`.
* **`EnergyShield`**:
  * `getDescription()` should return `[Wrapped Suit Description] + ", Energy Shield"`.
  * `getArmorRating()` should return `[Wrapped Suit Armor Rating] + 50`.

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
    // 1. Issue a standard suit
    std::unique_ptr<SpaceSuit> mySuit = std::make_unique<StandardSuit>();
    
    assert(mySuit->getDescription() == "Standard Suit");
    assert(mySuit->getArmorRating() == 10);
    
    // 2. Add Armor Plating to the suit
    // We transfer ownership of mySuit into the ArmorPlating decorator, 
    // and reassign the result back to mySuit.
    mySuit = std::make_unique<ArmorPlating>(std::move(mySuit));
    
    assert(mySuit->getDescription() == "Standard Suit, Armor Plating");
    assert(mySuit->getArmorRating() == 35); // 10 + 25
    
    // 3. Add an Energy Shield over the armored suit
    mySuit = std::make_unique<EnergyShield>(std::move(mySuit));
    
    assert(mySuit->getDescription() == "Standard Suit, Armor Plating, Energy Shield");
    assert(mySuit->getArmorRating() == 85); // 35 + 50
    
    std::cout << "All test cases passed successfully! You have implemented the Decorator Pattern." << std::endl;
}

int main() {
    runTests();
    return 0;
}
```