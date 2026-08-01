# Problem Statement: Fantasy RPG Enemy Spawner

## Background
You are building the core encounter system for a new fantasy role-playing game called "Realms of Mythos." The game features various environments (biomes) where players encounter different types of enemies. 

Currently, the game's central `GameEngine` class contains a massive `switch` statement to determine which enemy to spawn based on the current environment. This makes adding new biomes and enemies a nightmare. You need to decentralize this logic using the **Factory Method** design pattern.

## Objective
Design a system where the exact class of the enemy being spawned is determined by the specific biome (the "Creator"), keeping the encounter logic decoupled from the concrete enemy types.

## Requirements

```mermaid

flowchart TD
  abstractCreator[Abstract Creator]
  concreteCreator1[Concrete Creator]
  concreteCreator2[Concrete Creator]
  abstractProduct[Abstract Product]
  concreteProduct1[Concrete Product]
  concreteProduct2[Concrete Product]
  client[Client]

  subgraph concreteCreators[Concrete Creators]
    concreteCreator1
    concreteCreator2
  end

  subgraph concreteProducts[Concrete Products]
    concreteProduct1
    concreteProduct2
  end

  abstractCreator --> concreteCreator1
  abstractCreator --> concreteCreator2
  concreteCreators --> abstractProduct
  abstractProduct --> concreteProduct1
  abstractProduct --> concreteProduct2
  client --> concreteCreators
  concreteProducts --> client

```

### 1. The Products (Enemies)
Design an interface or abstract base class named `Enemy`. It must have:
* A pure virtual function `std::string attack()`
* A pure virtual function `int getHealth()`
* A virtual destructor.

Create two concrete product classes that inherit from `Enemy`:
* `Goblin`: 
  * `attack()` should return `"The Goblin strikes with a rusty dagger!"`
  * `getHealth()` should return `50`.
* `Skeleton`:
  * `attack()` should return `"The Skeleton fires a bone arrow!"`
  * `getHealth()` should return `80`.

### 2. The Creators (Biomes)
Design an abstract base class named `Biome`. It must contain:
* **The Factory Method**: A pure virtual function `std::unique_ptr<Enemy> spawnEnemy() const`
* A concrete function `std::string triggerEncounter() const` that operates on an `Enemy`. This method should call `spawnEnemy()`, then call `attack()` on the created enemy, and return a string in the format: `"Encounter started: [Result of enemy->attack()]"`.

Create two concrete creator classes that inherit from `Biome`:
* `ForestBiome`: Its factory method should instantiate and return a `Goblin`.
* `DungeonBiome`: Its factory method should instantiate and return a `Skeleton`.

*(Note: Ensure you are using `<memory>`, `<string>`, and modern C++ memory management practices).*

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
    // Test 1: ForestBiome spawns a Goblin
    std::unique_ptr<Biome> forest = std::make_unique<ForestBiome>();
    std::unique_ptr<Enemy> forestEnemy = forest->spawnEnemy();
    
    assert(forestEnemy->getHealth() == 50);
    assert(forestEnemy->attack() == "The Goblin strikes with a rusty dagger!");
    assert(forest->triggerEncounter() == "Encounter started: The Goblin strikes with a rusty dagger!");
    
    // Test 2: DungeonBiome spawns a Skeleton
    std::unique_ptr<Biome> dungeon = std::make_unique<DungeonBiome>();
    std::unique_ptr<Enemy> dungeonEnemy = dungeon->spawnEnemy();
    
    assert(dungeonEnemy->getHealth() == 80);
    assert(dungeonEnemy->attack() == "The Skeleton fires a bone arrow!");
    assert(dungeon->triggerEncounter() == "Encounter started: The Skeleton fires a bone arrow!");
    
    std::cout << "All test cases passed successfully! You have implemented the Factory Method pattern." << std::endl;
}

int main() {
    runTests();
    return 0;
}
```