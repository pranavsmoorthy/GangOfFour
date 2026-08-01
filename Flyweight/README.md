# Problem Statement: AstroFleet Holographic Asteroid Belt

## Background
The AstroFleet Training Academy uses a massive holographic simulation to teach cadets how to navigate through dense asteroid fields. To create a realistic simulation, the computer needs to render millions of asteroids simultaneously.

Currently, the academy's software engineers are instantiating a new `Asteroid` object for every single rock in the field. Each object stores its 3D model, textures, and physical properties (mass, shape), alongside its specific position and velocity in the simulation. This is causing the system to run out of memory and crash. 

Your task is to optimize the simulation using the **Flyweight** design pattern. You must separate the "intrinsic" state (data that is the same for many asteroids, like the 3D model and textures) from the "extrinsic" state (data that is unique to each asteroid, like position and speed).

## Objective
Design a system where the heavy, shared data of an asteroid is stored only once in a Flyweight object, and the simulation simply passes the unique positional data to that Flyweight when it is time to render.

## Requirements

```mermaid


flowchart LR
  concreteFlyweight1[Concrete Flyweight]
  concreteFlyweight2[Concrete Flyweight]
  client["Client"]

  flyweightFactory --> concreteFlyweight1
  flyweightFactory --> concreteFlyweight2
  client --> flyweightFactory
  client --> finalProduct
  flyweightPool --> sharedData

  flyweightFactory
  concreteFlyweight1
  concreteFlyweight2
  client
  
  subgraph flyweightPool [Flyweight Pool]
    concreteFlyweight1
    concreteFlyweight2
  end

  subgraph finalProduct [Final Product]
    uniqueData[Unique Data]
    sharedData[Shared Data]
  end

```

### 1. The Flyweight (Intrinsic State)
Design an interface or abstract base class named `AsteroidModel`. It must have:
* A pure virtual function `std::string render(int x, int y, int velocity) const`
* A virtual destructor.

### 2. The Concrete Flyweights
Create two concrete classes that inherit from `AsteroidModel`. They represent the shared intrinsic data (the 3D models and textures).
* `IronAsteroid`: 
  * `render(int x, int y, int velocity)` should return exactly: `"Rendering Iron Asteroid (Metallic Texture) at [x, y] moving at [velocity] m/s."`
* `IceAsteroid`:
  * `render(int x, int y, int velocity)` should return exactly: `"Rendering Ice Asteroid (Crystalline Texture) at [x, y] moving at [velocity] m/s."`

### 3. The Flyweight Factory
Design a class named `AsteroidFactory`. It must contain:
* A private data structure (like a `std::unordered_map`) to store and reuse the shared `AsteroidModel` flyweights, mapping a `std::string` type (e.g., "Iron", "Ice") to a `std::shared_ptr<AsteroidModel>`.
* A method `std::shared_ptr<AsteroidModel> getAsteroid(const std::string& type)`. 
  * If the requested type exists in the map, return the existing shared pointer.
  * If it does not exist, instantiate the correct concrete model (`IronAsteroid` or `IceAsteroid`), store it in the map, and return it. (If an unknown type is requested, return `nullptr`).
* A method `size_t getCacheSize() const` that returns the number of flyweights currently stored in the map.

### 4. The Client (Extrinsic State)
Design a class named `AsteroidParticle`. This represents a specific asteroid instance in the simulation.
* It must contain private member variables for extrinsic state: `int x`, `int y`, `int velocity`.
* It must contain a reference to its intrinsic state: `std::shared_ptr<AsteroidModel> model`.
* It must have a constructor to initialize all these values.
* It must have a method `std::string draw() const` that delegates the rendering to the `model`, passing in its extrinsic state (`x`, `y`, `velocity`), and returns the result.

*(Note: Ensure you use modern C++ features, `<string>`, `<unordered_map>`, and `<memory>` inclusions).*

---

## Test Cases

Once you have implemented your classes, use the following `main.cpp` to verify your solution. If your implementation is correct, this program will compile and run without triggering any assertions. 

```cpp
#include <iostream>
#include <cassert>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

// Include your header files here

void runTests() {
    AsteroidFactory factory;
    std::vector<AsteroidParticle> asteroidBelt;
    
    // 1. Create a huge number of asteroids using only two shared models
    for (int i = 0; i < 5000; ++i) {
        // Half iron, half ice
        if (i % 2 == 0) {
            asteroidBelt.emplace_back(100 + i, 200 + i, 50, factory.getAsteroid("Iron"));
        } else {
            asteroidBelt.emplace_back(300 + i, 400 + i, 75, factory.getAsteroid("Ice"));
        }
    }
    
    // 2. Verify that despite 5000 instances, only 2 heavy models exist in memory
    assert(factory.getCacheSize() == 2);
    
    // 3. Test rendering to ensure extrinsic state is passed correctly to the shared intrinsic model
    AsteroidParticle testIron = asteroidBelt[0]; // i = 0 (Iron)
    assert(testIron.draw() == "Rendering Iron Asteroid (Metallic Texture) at [100, 200] moving at 50 m/s.");
    
    AsteroidParticle testIce = asteroidBelt[1]; // i = 1 (Ice)
    assert(testIce.draw() == "Rendering Ice Asteroid (Crystalline Texture) at [301, 401] moving at 75 m/s.");
    
    std::cout << "All test cases passed successfully! You have implemented the Flyweight Pattern." << std::endl;
}

int main() {
    runTests();
    return 0;
}
```