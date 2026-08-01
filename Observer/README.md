# Problem Statement: AstroFleet Deep Space Sensor Array

## Background
The AstroFleet cruiser *Vanguard* is patrolling a dangerous sector of deep space. At the heart of the ship is the Long-Range Sensor Array, which constantly scans for anomalies, pirate ships, and space weather. 

Currently, whenever the sensor array detects a change in the sector's threat level, the sensor software has to manually invoke functions on the Weapons system, the Shield generator, and the Bridge UI to alert them. This tight coupling means that if a new system (like the Medical Bay) needs to know about threat levels, the core sensor code must be rewritten. Your task is to decouple the sensor array from the ship's subsystems using the **Observer** design pattern.

## Objective
Design a one-to-many dependency between objects so that when the subject (the Sensor Array) changes state, all its dependents (the Ship Departments) are notified and updated automatically.

## Requirements

```mermaid

flowchart LR
    subject[Subject]
    observer[Observer]
    concreteObserver[Concrete Observer]
    concreteSubject1[Concrete Subject]
    concreteSubject2[Concrete Subject]

    subgraph concreteSubjects[Concrete Subjects]
        concreteSubject1
        concreteSubject2
    end

    subject --> concreteSubject1
    subject --> concreteSubject2
    subject --> observer
    observer --> concreteObserver
    concreteObserver --> concreteSubjects

```

### 1. The Observer Interface
Design an interface or abstract base class named `ShipDepartment`. It must have:
* A pure virtual function `void update(int threatLevel)`
* A virtual destructor.

### 2. The Subject
Design a concrete class named `SensorArray`. It must have:
* A private integer variable `currentThreatLevel` (initialized to 0).
* A private collection to store pointers to registered observers (e.g., `std::vector<ShipDepartment*> observers`).
* A method `void attach(ShipDepartment* department)` to add an observer to the list.
* A method `void detach(ShipDepartment* department)` to remove an observer from the list.
* A method `void notify()` that iterates through the `observers` list and calls `update(currentThreatLevel)` on each one.
* A method `void setThreatLevel(int level)` that updates the internal `currentThreatLevel` and immediately calls `notify()`.

### 3. The Concrete Observers
Create two concrete classes that inherit from `ShipDepartment`. Both should maintain a private `std::string status` that updates based on the threat level, and a public getter `std::string getStatus() const`.

* **`WeaponsControl`**:
  * In its `update(int threatLevel)` method:
    * If `threatLevel >= 5`, set status to exactly: `"Weapons armed!"`
    * Otherwise, set status to exactly: `"Weapons on standby."`
* **`ShieldGenerator`**:
  * In its `update(int threatLevel)` method:
    * If `threatLevel >= 3`, set status to exactly: `"Shields raised!"`
    * Otherwise, set status to exactly: `"Shields offline."`

*(Note: Ensure you use modern C++ features, `<string>`, and `<vector>` inclusions. For this exercise, raw pointers in the observer list are acceptable to represent the subscription relationship without taking ownership).*

---

## Test Cases

Once you have implemented your classes, use the following `main.cpp` to verify your solution. If your implementation is correct, this program will compile and run without triggering any assertions. 

```cpp
#include <iostream>
#include <cassert>
#include <memory>
#include <string>
#include <vector>
#include <algorithm> // For std::remove if needed in detach()

// Include your header files here

void runTests() {
    // 1. Initialize the Subject and Observers
    SensorArray sensors;
    WeaponsControl weapons;
    ShieldGenerator shields;
    
    // 2. Attach observers to the subject
    sensors.attach(&weapons);
    sensors.attach(&shields);
    
    // 3. Condition Green (Threat Level 1)
    sensors.setThreatLevel(1);
    assert(weapons.getStatus() == "Weapons on standby.");
    assert(shields.getStatus() == "Shields offline.");
    
    // 4. Condition Yellow (Threat Level 3 - Shields up, Weapons hold)
    sensors.setThreatLevel(3);
    assert(weapons.getStatus() == "Weapons on standby.");
    assert(shields.getStatus() == "Shields raised!");
    
    // 5. Condition Red (Threat Level 5 - Shields up, Weapons armed)
    sensors.setThreatLevel(5);
    assert(weapons.getStatus() == "Weapons armed!");
    assert(shields.getStatus() == "Shields raised!");
    
    // 6. Test Detaching (Weapons system goes offline/detaches)
    sensors.detach(&weapons);
    
    // 7. Stand down (Threat Level 0)
    sensors.setThreatLevel(0);
    
    // Shields should receive the update and go offline
    assert(shields.getStatus() == "Shields offline.");
    
    // Weapons was detached, so it should NOT receive the update. 
    // It is stuck in its last known state.
    assert(weapons.getStatus() == "Weapons armed!"); 
    
    std::cout << "All test cases passed successfully! You have implemented the Observer Pattern." << std::endl;
}

int main() {
    runTests();
    return 0;
}
```