# Problem Statement: AstroShipyards Custom Fleet

## Background
Following your success at AstroFreight, their sister company "AstroShipyards" has brought you in to fix their manufacturing pipeline. AstroShipyards builds complex custom starships. 

Currently, creating a starship involves a massive constructor with dozens of parameters, many of which are null or irrelevant depending on the type of ship being built. This "telescoping constructor" anti-pattern is making the code unreadable and prone to errors. Your task is to refactor the starship assembly process using the **Builder** design pattern.

## Objective
Design a system that separates the construction of a complex `Starship` object from its representation, allowing the same construction process (the Director) to create different types of ships (the Products).

## Requirements

```mermaid

flowchart LR
  director[Director]
  builder[Builder]
  product[Product]
  concreteBuilder1[Concrete Builder]
  concreteBuilder2[Concrete Builder]
  client[Client]

  subgraph concreteBuilders [Concrete Builders]
    concreteBuilder1
    concreteBuilder2
  end

  client -..-> director
  director --> builder
  builder --> concreteBuilder1
  builder --> concreteBuilder2
  concreteBuilders --> product
  product --> client

```

### 1. The Product
Design a concrete class named `Starship`. It must have:
* Private `std::string` members for `hull`, `engine`, and `weapons`.
* Public setter methods for each of these components.
* A method `std::string getSpecifications() const` that returns a string exactly formatted as: 
  `"Starship Specs - Hull: [hull], Engine: [engine], Weapons: [weapons]"`

### 2. The Builder Interface
Design an abstract base class named `StarshipBuilder`. It must contain:
* A virtual destructor.
* Pure virtual methods to build each part:
  * `void buildHull()`
  * `void buildEngine()`
  * `void buildWeapons()`
* A pure virtual method to retrieve the finished product and transfer ownership: `std::unique_ptr<Starship> getResult()`

### 3. The Concrete Builders
Create two concrete classes that inherit from `StarshipBuilder`. Each should internally manage an instance of a `Starship` being built (e.g., using `std::unique_ptr<Starship>`).

* **`FighterBuilder`**:
  * Hull: `"Titanium Armor"`
  * Engine: `"Twin Ion Engines"`
  * Weapons: `"Laser Cannons"`
* **`FreighterBuilder`**:
  * Hull: `"Reinforced Steel Cargo Bay"`
  * Engine: `"Heavy Plasma Thrusters"`
  * Weapons: `"Deflector Shields"`

### 4. The Director
Design a class named `Shipyard`. It must contain:
* A method `void construct(StarshipBuilder* builder)`. This method dictates the exact sequence of construction. It should call the builder's methods in this specific order: hull, engine, then weapons.

*(Note: Ensure you are using `<memory>`, `<string>`, and modern C++ memory management).*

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
    Shipyard shipyard;
    
    // Test 1: Construct a Fighter
    FighterBuilder fighterBuilder;
    shipyard.construct(&fighterBuilder);
    std::unique_ptr<Starship> fighter = fighterBuilder.getResult();
    
    assert(fighter != nullptr);
    assert(fighter->getSpecifications() == "Starship Specs - Hull: Titanium Armor, Engine: Twin Ion Engines, Weapons: Laser Cannons");
    
    // Test 2: Construct a Freighter
    FreighterBuilder freighterBuilder;
    shipyard.construct(&freighterBuilder);
    std::unique_ptr<Starship> freighter = freighterBuilder.getResult();
    
    assert(freighter != nullptr);
    assert(freighter->getSpecifications() == "Starship Specs - Hull: Reinforced Steel Cargo Bay, Engine: Heavy Plasma Thrusters, Weapons: Deflector Shields");
    
    std::cout << "All test cases passed successfully! You have mastered the Builder Pattern." << std::endl;
}

int main() {
    runTests();
    return 0;
}
```
