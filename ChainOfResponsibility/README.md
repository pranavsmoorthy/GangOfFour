# Problem Statement: AstroFleet Command Authorization Protocol

## Background
The bridge of the AstroFleet flagship is descending into chaos. Currently, every single operational request—from replacing a blown fuse in the cafeteria to initiating a self-destruct sequence—is being routed directly to the Captain. The Captain is overwhelmed, and critical decisions are being delayed by trivial paperwork.

You need to establish a proper chain of command. A request should first be evaluated by an Ensign; if it's too complex, it passes to a Commander, and only the most critical requests should reach the Captain. Your task is to implement this command structure using the **Chain of Responsibility** design pattern.

## Objective
Design a system where a request is passed along a chain of handlers. Upon receiving a request, each handler decides either to process it or to pass it to the next handler in the chain.

## Requirements

```mermaid

flowchart LR
  client[Client]
  handler[Handler]
  concreteHandler1[Concrete Handler]
  concreteHandler2[Concrete Handler]
  successor[Successor]

  subgraph concreteHandlers [Concrete Handler]
    concreteHandler1
    concreteHandler2
  end

  client --> handler
  handler --> concreteHandler1
  handler --> concreteHandler2
  handler --> successor
  handler --> handler

```

### 1. The Request Object
Design a simple `struct` named `Request`. It must have:
* A `std::string description`
* An `int severity`

### 2. The Handler Interface
Design an abstract base class named `Officer`. It must contain:
* A protected member variable representing the next handler in the chain: `std::shared_ptr<Officer> nextOfficer`.
* A public method `void setNext(std::shared_ptr<Officer> next)` that assigns the given pointer to `nextOfficer`.
* A pure virtual function `std::string handleRequest(const Request& request)`.
* A virtual destructor.

### 3. The Concrete Handlers
Create three concrete classes that inherit from `Officer`. In their `handleRequest` implementations, if the officer cannot handle the request, they must check if `nextOfficer` exists. If it does, they delegate the request to it. If it doesn't (end of the chain), they must return the string: `"Request ignored: [description]"`.

* **`Ensign`**:
  * Can handle requests with `severity <= 1`.
  * If handled, returns exactly: `"Ensign handled: [description]"`
* **`Commander`**:
  * Can handle requests with `severity == 2`.
  * If handled, returns exactly: `"Commander handled: [description]"`
* **`Captain`**:
  * Can handle requests with `severity >= 3`.
  * If handled, returns exactly: `"Captain handled: [description]"`

*(Note: Ensure you use modern C++ features, `<string>`, and `<memory>` inclusions).*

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
    // 1. Instantiate the chain of command
    auto ensign = std::make_shared<Ensign>();
    auto commander = std::make_shared<Commander>();
    auto captain = std::make_shared<Captain>();
    
    // 2. Link the chain: Ensign -> Commander -> Captain
    ensign->setNext(commander);
    commander->setNext(captain);
    
    // 3. Create requests
    Request routineReq{"Replicate Earl Grey Tea", 1};
    Request tacticalReq{"Raise Deflector Shields", 2};
    Request criticalReq{"Initiate Warp Sequence", 5};
    Request unhandledReq{"Alien Artifact Analysis", 2}; // We will test this on a broken chain
    
    // 4. Test the fully linked chain (Requests always enter at the Ensign level)
    assert(ensign->handleRequest(routineReq) == "Ensign handled: Replicate Earl Grey Tea");
    assert(ensign->handleRequest(tacticalReq) == "Commander handled: Raise Deflector Shields");
    assert(ensign->handleRequest(criticalReq) == "Captain handled: Initiate Warp Sequence");
    
    // 5. Test an incomplete chain (Request enters at Ensign, but Commander has no next handler)
    auto badEnsign = std::make_shared<Ensign>();
    auto badCommander = std::make_shared<Commander>();
    badEnsign->setNext(badCommander);
    // Notice: Captain is NOT linked here!
    
    // The Ensign passes it, the Commander can't handle a severity 5, and there is no next officer!
    assert(badEnsign->handleRequest(criticalReq) == "Request ignored: Initiate Warp Sequence");
    
    std::cout << "All test cases passed successfully! You have implemented the Chain of Responsibility Pattern." << std::endl;
}

int main() {
    runTests();
    return 0;
}
```