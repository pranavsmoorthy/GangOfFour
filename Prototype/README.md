# Problem Statement: AstroDrones Swarm Deployment

## Background
Expanding on your stellar reputation, you have been contracted by "AstroDrones," a company that deploys massive automated swarms for planetary exploration. 

The drones are highly complex to initialize, requiring expensive calibration and boot-up sequences. Creating each drone from scratch using standard constructors is creating a massive bottleneck in deployment times. You need a way to fully initialize a single "prototype" drone of each type, and then rapidly copy it to build out the swarm. Your task is to refactor the drone creation process using the **Prototype** design pattern.

## Objective
Design a system where new drones are created by cloning existing, pre-configured instances (prototypes) rather than instantiating and configuring new ones from scratch.

## Requirements

```mermaid

flowchart LR
  prototype[Prototype]
  concretePrototype1[Concrete Prototype]
  concretePrototype2[Concrete Prototype]
  client[Client]

  subgraph concretePrototypes[Concrete Prototypes]
    concretePrototype1
    concretePrototype2
  end

  prototype --> concretePrototype1
  prototype --> concretePrototype2
  concretePrototypes --> client
  client --> prototype

```

### 1. The Prototype Interface
Design an abstract base class named `Drone`. It must have:
* A pure virtual function `std::unique_ptr<Drone> clone() const`
* A pure virtual function `void setSerial(int serial)`
* A pure virtual function `std::string report() const`
* A virtual destructor.

### 2. The Concrete Prototypes
Create two concrete classes that inherit from `Drone`:
* `ScoutDrone`:
  * Should maintain an internal `int` for its serial number.
  * `clone()` should return a `std::unique_ptr<Drone>` containing a deep copy of itself.
  * `report()` should return a string exactly formatted as: `"Scout Drone #[serial] mapping terrain."`
* `MiningDrone`:
  * Should maintain an internal `int` for its serial number.
  * `clone()` should return a `std::unique_ptr<Drone>` containing a deep copy of itself.
  * `report()` should return a string exactly formatted as: `"Mining Drone #[serial] extracting minerals."`

### 3. The Prototype Registry (The Client)
Design a class named `DroneRegistry`. It must contain:
* A private data structure (like a `std::unordered_map`) to store prototypes, mapping a `std::string` key to a `std::unique_ptr<Drone>`.
* A method `void registerPrototype(const std::string& key, std::unique_ptr<Drone> prototype)` to add a new prototype to the registry.
* A method `std::unique_ptr<Drone> spawnDrone(const std::string& key, int newSerial)`. This method should:
  1. Find the prototype matching the key.
  2. Call `clone()` on the prototype.
  3. Set the new serial number on the cloned drone using `setSerial()`.
  4. Return the cloned drone.
  *(If the key is not found, return `nullptr`).*

*(Note: Ensure you are using `<memory>`, `<string>`, `<unordered_map>`, and modern C++ memory management).*

---

## Test Cases

Once you have implemented your classes, use the following `main.cpp` to verify your solution. If your implementation is correct, this program will compile and run without triggering any assertions.

Code output
File generated successfully.

```cpp
#include <iostream>
#include <cassert>
#include <memory>
#include <string>
#include <unordered_map>

// Include your header files here

void runTests() {
    DroneRegistry registry;
    
    // Create and register prototypes
    std::unique_ptr<Drone> baseScout = std::make_unique<ScoutDrone>();
    baseScout->setSerial(0); // Default serial for prototype
    
    std::unique_ptr<Drone> baseMiner = std::make_unique<MiningDrone>();
    baseMiner->setSerial(0); // Default serial for prototype
    
    registry.registerPrototype("Scout", std::move(baseScout));
    registry.registerPrototype("Miner", std::move(baseMiner));
    
    // Spawn clones
    std::unique_ptr<Drone> scout1 = registry.spawnDrone("Scout", 101);
    std::unique_ptr<Drone> scout2 = registry.spawnDrone("Scout", 102);
    std::unique_ptr<Drone> miner1 = registry.spawnDrone("Miner", 505);
    
    // Assertions
    assert(scout1 != nullptr);
    assert(scout1->report() == "Scout Drone #101 mapping terrain.");
    
    assert(scout2 != nullptr);
    assert(scout2->report() == "Scout Drone #102 mapping terrain.");
    
    assert(miner1 != nullptr);
    assert(miner1->report() == "Mining Drone #505 extracting minerals.");
    
    // Verify that a non-existent prototype returns nullptr
    assert(registry.spawnDrone("Combat", 999) == nullptr);
    
    std::cout << "All test cases passed successfully! You have mastered the Prototype Pattern." << std::endl;
}

int main() {
    runTests();
    return 0;
}
```