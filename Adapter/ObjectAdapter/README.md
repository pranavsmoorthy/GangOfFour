# Problem Statement: Alien Sensor Grid Object Adapter

## Background
During a deep-space skirmish, your AstroFleet vessel salvaged an incredibly advanced Alien Radar system. The ship's captain wants to plug this new tech into the ship's standard navigational sensor grid to help detect hidden asteroids and enemy vessels.

However, the ship's computer expects all sensors to strictly implement the modern `StandardSensorGrid` interface. The alien technology, of course, has a completely different API, and since the code is compiled alien binary, you cannot modify it. You need to integrate the alien radar into the modern system. This time, you must use the **Object Adapter** design pattern, relying on object *composition* rather than multiple inheritance.

## Objective
Design an adapter that implements the modern target interface and wraps the legacy behavior by holding an instance (or a pointer to an instance) of the Adaptee.

## Requirements

```mermaid

flowchart TD
    target[Target]
    adapter[Adapter]
    adaptee[Adaptee]
    client[Client]

    target --> adapter
    adapter -.-> adaptee
    adapter --> client
    client --> target

```

### 1. The Target Interface
Design an interface or abstract base class named `StandardSensorGrid`. It must have:
* A pure virtual function `std::string detectObstacles()`
* A virtual destructor.

### 2. The Adaptee (External/Alien Code)
Design a concrete class named `AlienRadar`. This represents the incompatible code you cannot change. It must contain:
* A concrete method `std::string pingQuantumField() const`. It should return a string exactly formatted as: `"Quantum anomalies detected."`

### 3. The Object Adapter
Design a concrete class named `AlienRadarAdapter`. 
* It must inherit **publicly** from `StandardSensorGrid` to satisfy the ship computer's type requirements.
* It must **compose** the adaptee. It should contain a private member variable that is a pointer to an `AlienRadar` object (e.g., `std::shared_ptr<AlienRadar>` or `AlienRadar*`). 
* It must have a constructor that accepts this pointer and initializes the member variable.
* It must override `detectObstacles()`. Inside this method, it should call `pingQuantumField()` on the contained `AlienRadar` instance and return the result.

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
    // 1. Instantiate the Adaptee (the alien tech)
    std::shared_ptr<AlienRadar> alienTech = std::make_shared<AlienRadar>();
    
    // 2. Instantiate the Adapter, passing the Adaptee into it via composition
    // The ship's computer strictly interacts with the StandardSensorGrid interface
    std::unique_ptr<StandardSensorGrid> shipSensors = std::make_unique<AlienRadarAdapter>(alienTech);
    
    // 3. The computer attempts a standard scan
    std::string scanResult = shipSensors->detectObstacles();
    
    // 4. The Object Adapter should have successfully delegated the call to the alien tech
    assert(scanResult == "Quantum anomalies detected.");
    
    std::cout << "All test cases passed successfully! You have implemented the Object Adapter Pattern." << std::endl;
}

int main() {
    runTests();
    return 0;
}
```