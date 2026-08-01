# Problem Statement: AstroNavCore Singleton

## Background
Welcome to the flagship of the AstroFleet. You have been assigned to fix a critical bug in the ship's navigation software. The ship relies on a central navigational computer called the "AstroNavCore" to calculate hyperspace jumps. 

Currently, different ship modules (weapons, engines, life support) are accidentally instantiating their own separate copies of the `AstroNavCore`. This results in conflicting jump coordinates, causing the ship to attempt to jump to multiple sectors simultaneously—a catastrophic scenario. Your task is to secure the navigational core using the **Singleton** design pattern.

## Objective
Design the `AstroNavCore` class so that it is impossible to create more than one instance of it, and provide a global point of access to this single instance.

## Requirements

```mermaid

flowchart TD
    client1[Client]
    client2[Client]
    client3[Client]
    singleton[Singleton]

    client1 --> singleton
    client2 --> singleton
    client3 --> singleton

```

### 1. The Singleton Class (`AstroNavCore`)
Design a concrete class named `AstroNavCore`. It must enforce the following strict constraints:
* **No Direct Instantiation**: The constructor must be inaccessible from outside the class.
* **No Copying**: You must explicitly delete the copy constructor to prevent cloning of the core.
* **No Assignment**: You must explicitly delete the copy assignment operator (`operator=`).
* **Global Access Point**: Implement a static method `static AstroNavCore& getInstance()` that returns a reference to the single, static instance of the class. (Use standard C++ "Meyers' Singleton" implementation).

### 2. Class Functionality
The `AstroNavCore` should also maintain state to prove it is a single shared instance:
* A private `std::string` member named `destination`, initialized to `"Earth"`.
* A public method `void setDestination(const std::string& dest)` to update the destination.
* A public method `std::string getDestination() const` to retrieve the current destination.

*(Note: Ensure you use modern C++ features and standard `<string>` inclusions).*

---

## Test Cases

Once you have implemented your class, use the following `main.cpp` to verify your solution. If your implementation is correct, this program will compile and run without triggering any assertions. 

*Note: If you attempt to compile code like `AstroNavCore core;` or `AstroNavCore copy = AstroNavCore::getInstance();`, your compiler should throw an error, proving your Singleton is secure!*

```cpp
#include <iostream>
#include <cassert>
#include <string>

// Include your header files here

void runTests() {
    // Access the core and set a new jump destination
    AstroNavCore& navSystem1 = AstroNavCore::getInstance();
    assert(navSystem1.getDestination() == "Earth"); // Default state
    
    navSystem1.setDestination("Alpha Centauri");
    
    // Some other module accesses the core
    AstroNavCore& navSystem2 = AstroNavCore::getInstance();
    
    // Both references should reflect the new state, as they are the same object
    assert(navSystem2.getDestination() == "Alpha Centauri");
    
    // Verify that both references point to the exact same memory address
    assert(&navSystem1 == &navSystem2);
    
    std::cout << "All test cases passed successfully! You have secured the AstroNavCore with the Singleton Pattern." << std::endl;
}

int main() {
    runTests();
    return 0;
}
```