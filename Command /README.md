# Problem Statement: AstroFleet Tactical Command Queue

## Background
During high-stakes space combat, a starship Captain often shouts multiple orders in rapid succession: "Raise shields!", "Fire lasers!", "Evasive maneuvers!". Currently, the bridge's tactical computer is tightly coupled to the ship's physical systems and executes these methods immediately. 

This rigid design prevents the computer from queuing up a sequence of attacks, logging the actions taken, or implementing an "undo" feature. Your task is to refactor the tactical computer to encapsulate these requests as distinct objects using the **Command** design pattern.

## Objective
Design a system where requests (commands) are encapsulated as objects, allowing you to parameterize clients with different requests, queue or log requests, and decouple the object that invokes the operation from the one that knows how to perform it.

## Requirements

```mermaid

flowchart LR
  client[Client]
  invoker[Invoker]
  command[Command]
  receiver[Receiver]
  concreteCommand1[Concrete Command]
  concreteCommand2[Concrete Command]

  subgraph concreteCommands [Concrete Commands]
    concreteCommand1
    concreteCommand2
  end

  client --> invoker
  invoker --> command
  command --> receiver
  command --> concreteCommand1
  command --> concreteCommand2
  receiver --> client

```

### 1. The Receiver
Design a concrete class named `ShipSystems`. This is the class that actually performs the work. It must have:
* A method `std::string activateShields() const` that returns exactly: `"Shields activated!"`
* A method `std::string fireLasers() const` that returns exactly: `"Lasers fired!"`

### 2. The Command Interface
Design an abstract base class named `Command`. It must have:
* A pure virtual function `std::string execute()`
* A virtual destructor.

### 3. The Concrete Commands
Create two concrete classes that inherit from `Command`. They act as a bridge between the invoker and the receiver. 
* Both must have a constructor that accepts a `std::shared_ptr<ShipSystems>` and stores it internally.
* **`ShieldCommand`**: Its `execute()` method must call `activateShields()` on the stored receiver and return the result.
* **`LaserCommand`**: Its `execute()` method must call `fireLasers()` on the stored receiver and return the result.

### 4. The Invoker
Design a concrete class named `TacticalComputer`. This class will store and execute the commands. It must have:
* A private internal data structure to queue commands (e.g., `std::vector<std::unique_ptr<Command>> commandQueue`).
* A method `void addCommand(std::unique_ptr<Command> cmd)` that adds a command to the end of the queue.
* A method `std::vector<std::string> executeAll()`. This method must:
  1. Iterate through the queued commands and call `execute()` on each.
  2. Store the returned strings in a `std::vector<std::string>`.
  3. Clear the command queue (so they aren't executed again).
  4. Return the vector of results.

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
    // 1. Initialize the Receiver and the Invoker
    auto shipSystems = std::make_shared<ShipSystems>();
    TacticalComputer computer;
    
    // 2. The Captain issues commands (Clients creating Concrete Commands)
    auto raiseShields = std::make_unique<ShieldCommand>(shipSystems);
    auto shootLasers = std::make_unique<LaserCommand>(shipSystems);
    auto shootLasersAgain = std::make_unique<LaserCommand>(shipSystems);
    
    // 3. Queue the commands in the Tactical Computer
    computer.addCommand(std::move(raiseShields));
    computer.addCommand(std::move(shootLasers));
    computer.addCommand(std::move(shootLasersAgain));
    
    // 4. Execute the queued commands
    std::vector<std::string> results = computer.executeAll();
    
    // 5. Verify the results and the execution order
    assert(results.size() == 3);
    assert(results[0] == "Shields activated!");
    assert(results[1] == "Lasers fired!");
    assert(results[2] == "Lasers fired!");
    
    // 6. Verify the queue was cleared
    std::vector<std::string> emptyResults = computer.executeAll();
    assert(emptyResults.empty());
    
    std::cout << "All test cases passed successfully! You have implemented the Command Pattern." << std::endl;
}

int main() {
    runTests();
    return 0;
}
```