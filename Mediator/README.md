# Problem Statement: AstroFleet Orbital Control Tower

## Background
The AstroFleet's primary space station, "Alpha Prime," is a bustling hub of activity. Dozens of ships are constantly arriving, departing, and maneuvering around the station. 

Currently, ships are communicating directly with one another to coordinate docking and launching. A Cargo Freighter has to manually hail every StarFighter in the area to ask them to clear a path. This web of direct communication is chaotic, prone to collisions, and highly coupled—if a new type of ship is introduced, every other ship's code has to be updated to talk to it. 

Your task is to untangle this communication mess by introducing a central authority using the **Mediator** design pattern.

## Objective
Design a system where ships (Colleagues) do not communicate directly with each other. Instead, they send events to a central Control Tower (Mediator), which contains the complex logic to notify the appropriate ships based on the event.

## Requirements

```mermaid

flowchart LR
  client[Client]
  mediator[Mediator]
  colleague[Colleague]
  concreteColleague1[Concrete Colleague]
  concreteColleague1[Concrete Colleague]

  subgraph concreteColleagues[Concrete Colleagues]
    concreteColleague1
    concreteColleague2
  end

  client --> mediator
  mediator --> concreteColleagues
  colleague --> mediator
  colleague --> concreteColleague1
  colleague --> concreteColleague2

```

### 1. The Mediator Interface
Design an interface or abstract base class named `ControlTower`. It must have:
* A pure virtual function `void notify(class BaseShip* sender, const std::string& event)`
* A virtual destructor.
*(Note: You will likely need a forward declaration of `BaseShip` before this class).*

### 2. The Colleague Base Class
Design an abstract base class named `BaseShip`. It must contain:
* A protected pointer to the mediator: `ControlTower* tower`.
* A public string to store the most recent transmission received: `std::string lastMessage`.
* A constructor `BaseShip(ControlTower* t)` that initializes the mediator pointer.
* A method `void send(const std::string& event)` that calls `tower->notify(this, event)`.
* A virtual method `void receive(const std::string& message)` that stores the incoming message into `lastMessage`.
* A virtual destructor.

### 3. The Concrete Colleagues
Create two concrete classes that inherit from `BaseShip`. 
* **`CargoFreighter`**: Has a constructor that simply passes the `ControlTower*` up to the base class.
* **`StarFighter`**: Has a constructor that simply passes the `ControlTower*` up to the base class.

### 4. The Concrete Mediator
Design a concrete class named `StationControl` that inherits from `ControlTower`.
* It must contain pointers to specific ships: `CargoFreighter* freighter` and `StarFighter* fighter`.
* It must have setter methods to register these ships: `setFreighter(CargoFreighter* f)` and `setFighter(StarFighter* f)`.
* It must implement the `notify(BaseShip* sender, const std::string& event)` method with the following logic:
  * If the sender is the **`freighter`** and the event is `"RequestDocking"`, it should call `receive("Clear bay 4")` on the fighter, and `receive("Docking approved")` on the freighter.
  * If the sender is the **`fighter`** and the event is `"EmergencyLaunch"`, it should call `receive("Halt approach, fighter launching")` on the freighter.

*(Note: Ensure you use modern C++ features and standard `<string>` inclusions).*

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
    // 1. Instantiate the Mediator
    auto controlTower = std::make_unique<StationControl>();
    
    // 2. Instantiate the Colleagues, passing the mediator to them
    auto heavyFreighter = std::make_unique<CargoFreighter>(controlTower.get());
    auto interceptor = std::make_unique<StarFighter>(controlTower.get());
    
    // 3. Register the colleagues with the mediator
    controlTower->setFreighter(heavyFreighter.get());
    controlTower->setFighter(interceptor.get());
    
    // 4. Test Scenario A: Freighter requests docking
    // The freighter does NOT talk to the interceptor. It only talks to the tower.
    heavyFreighter->send("RequestDocking");
    
    assert(heavyFreighter->lastMessage == "Docking approved");
    assert(interceptor->lastMessage == "Clear bay 4");
    
    // Clear messages for next test
    heavyFreighter->lastMessage = "";
    interceptor->lastMessage = "";
    
    // 5. Test Scenario B: Fighter initiates an emergency launch
    interceptor->send("EmergencyLaunch");
    
    // The tower intercepts the event and warns the freighter
    assert(heavyFreighter->lastMessage == "Halt approach, fighter launching");
    assert(interceptor->lastMessage == ""); // Fighter didn't get a reply in this scenario
    
    std::cout << "All test cases passed successfully! You have implemented the Mediator Pattern." << std::endl;
}

int main() {
    runTests();
    return 0;
}
```