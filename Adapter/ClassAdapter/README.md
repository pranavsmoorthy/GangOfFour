# Problem Statement: Legacy Earth Radio Adapter

## Background
During a recent deep-space expedition, an AstroFleet vessel salvaged an ancient Earth artifact: a 20th-century analog radio. The engineering team wants to wire it into the ship's main communication array as a backup broadcasting system.

However, the ship's computer expects all communication devices to strictly implement the modern standard interface, whereas the ancient radio operates using completely different, outdated analog protocols. You need to integrate the legacy radio into the modern system without modifying the original legacy code. To achieve this in C++, you will use the **Class Adapter** design pattern.

## Objective
Design an adapter that implements the modern target interface and wraps the legacy behavior. **Crucially, because this is a *Class Adapter* (rather than an Object Adapter), your adapter must use C++ multiple inheritance** to inherit both the interface of the target and the implementation of the legacy class.

## Requirements

```mermaid

flowchart LR
    target[Target]
    adaptee[Adaptee]
    adapter[Adapter]
    client[Client]

    target --> adapter
    adaptee --> adapter
    adapter --> client
    client --> target

```

### 1. The Target Interface
Design an interface or abstract base class named `ModernCommInterface`. It must have:
* A pure virtual function `std::string sendTransmission(const std::string& message)`
* A virtual destructor.

### 2. The Adaptee (Legacy Code)
Design a concrete class named `LegacyRadio`. This represents the old, incompatible code you cannot change. It must contain:
* A concrete method `std::string transmitAnalogSignal(const std::string& data) const`. It should return a string exactly formatted as: `"Analog signal: [data]"`

### 3. The Class Adapter
Design a concrete class named `RadioAdapter`. 
* It must inherit **publicly** from `ModernCommInterface` to satisfy the modern system's type requirements.
* It must inherit **privately** from `LegacyRadio` to gain access to the legacy implementation (this multiple inheritance is the defining trait of a Class Adapter).
* It must override `sendTransmission(const std::string& message)`. Inside this method, it should call the inherited `transmitAnalogSignal()` method, pass the message, and return the result.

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
    // The ship's computer strictly interacts with the ModernCommInterface
    std::unique_ptr<ModernCommInterface> commSystem = std::make_unique<RadioAdapter>();
    
    // The computer attempts to send a standard digital transmission
    std::string testMessage = "AstroFleet Mayday";
    std::string result = commSystem->sendTransmission(testMessage);
    
    // The Class Adapter should have successfully translated the call to the legacy method
    assert(result == "Analog signal: AstroFleet Mayday");
    
    std::cout << "All test cases passed successfully! You have implemented the Class Adapter Pattern." << std::endl;
}

int main() {
    runTests();
    return 0;
}
```