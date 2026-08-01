# Problem Statement: AstroFleet Quantum Core Diagnostics

## Background
The engineering team on the AstroFleet vessel *Endeavor* is conducting stress tests on the ship's experimental Quantum Drive Core. The core is highly volatile; adjusting its power output and containment temperature can easily lead to a destabilization cascade. 

To prevent the ship from blowing up, the engineers need a system to save the exact configuration of the core before a test, and instantly roll back to that safe state if things go wrong. However, the core's internal state is highly classified and fragile—external systems shouldn't be able to read or modify the saved configuration data directly. Your task is to implement this "save and restore" functionality securely using the **Memento** design pattern.

## Objective
Design a system where an object's internal state can be captured and externalized without violating encapsulation, allowing the object to be restored to this state later.

## Requirements

```mermaid

flowchart LR
    caretaker[Caretaker]
    originator[Originator]
    memento1[Memento]
    memento2[Memento]

    subgraph mementos[Mementos]
        memento1
        memento2
    end

    caretaker --> mementos
    originator --> memento1
    originator --> memento2

```

### 1. The Memento
Design a class named `CoreMemento`. This object will store the snapshot of the core.
* It must contain private `int` variables for `powerLevel` and `temperature`.
* It must have a constructor to initialize these values.
* **Crucial:** To enforce encapsulation, the state inside `CoreMemento` must be completely inaccessible to the outside world, *except* for the `QuantumCore` class. (Hint: Use the `friend class` keyword in C++).

### 2. The Originator
Design a class named `QuantumCore`. This is the system being tested.
* It must have private `int` variables for `powerLevel` and `temperature`.
* It must have a method `void setParameters(int power, int temp)` to change its state.
* It must have a method `std::string getStatus() const` that returns a string formatted exactly as: `"Core at Power: [powerLevel], Temp: [temperature]"`
* **The Save Method**: `std::unique_ptr<CoreMemento> save()` that creates and returns a new memento containing the current state.
* **The Restore Method**: `void restore(const CoreMemento* memento)` that reads the state from the passed memento and overwrites its own current state.

### 3. The Caretaker
Design a class named `DiagnosticSystem`. This class manages the test backups.
* It must contain a private data structure to store a history of mementos (e.g., `std::vector<std::unique_ptr<CoreMemento>> history`).
* It must have a method `void backup(QuantumCore& core)`. This method should call `save()` on the core and store the resulting memento in the history.
* It must have a method `void undo(QuantumCore& core)`. This method should:
  1. Check if the history is empty. If it is, do nothing.
  2. Take the most recent memento from the history.
  3. Call `restore()` on the core using this memento.
  4. Remove the memento from the history.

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
    QuantumCore core;
    DiagnosticSystem diagnostics;
    
    // 1. Initial safe state
    core.setParameters(10, 100);
    assert(core.getStatus() == "Core at Power: 10, Temp: 100");
    
    // Save state before pushing limits
    diagnostics.backup(core);
    
    // 2. Push to warning levels
    core.setParameters(50, 500);
    assert(core.getStatus() == "Core at Power: 50, Temp: 500");
    
    // Save state again
    diagnostics.backup(core);
    
    // 3. Push to critical destabilization!
    core.setParameters(120, 2000);
    assert(core.getStatus() == "Core at Power: 120, Temp: 2000");
    
    // 4. Undo to previous state (Warning levels)
    diagnostics.undo(core);
    assert(core.getStatus() == "Core at Power: 50, Temp: 500");
    
    // 5. Undo again to initial safe state
    diagnostics.undo(core);
    assert(core.getStatus() == "Core at Power: 10, Temp: 100");
    
    // 6. Try to undo when history is empty (should safely do nothing)
    diagnostics.undo(core);
    assert(core.getStatus() == "Core at Power: 10, Temp: 100");
    
    std::cout << "All test cases passed successfully! You have implemented the Memento Pattern." << std::endl;
}

int main() {
    runTests();
    return 0;
}
```