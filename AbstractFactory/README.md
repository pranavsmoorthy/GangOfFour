# Problem Statement: The Intergalactic Logistics Simulator

## Background
You have been hired as the lead system architect for "AstroFreight," an intergalactic logistics company. AstroFreight handles deliveries across different environments, primarily operating in Deep Space and on Planetary Surfaces. 

Currently, the system is tightly coupled to specific vehicle types. Every time a new vehicle is added, the core dispatch code has to be modified, leading to bugs and rigid code. Your task is to refactor the vehicle creation process using the **Factory Method** design pattern.

## Objective
Design a system where the exact class of the vehicle being created is determined by the specific logistics division (the "Creator"), rather than the core dispatch system.

## Requirements

```mermaid

flowchart LR
  abstractFactory[Abstract Factory]
  concreteFactory1[Concrete Factory]
  concreteFactory2[Concrete Factory]
  client[Client]

  subgraph concreteFactories[Concrete Factories]
    concreteFactory1
    concreteFactory2
  end

  abstractFactory --> concreteFactory1
  abstractFactory --> concreteFactory2
  concreteFactories ---> client

```

### 1. The Products (Vehicles)
Design an interface or abstract base class named `Vehicle`. It must have:
* A pure virtual function `std::string deliverCargo()`
* A pure virtual function `int getCapacity()`
* A virtual destructor.

Create two concrete product classes that inherit from `Vehicle`:
* `StarFreighter`: 
  * `deliverCargo()` should return `"Delivering cargo through deep space via warp drive."`
  * `getCapacity()` should return `10000`.
* `PlanetaryRover`:
  * `deliverCargo()` should return `"Delivering cargo across rugged planetary terrain."`
  * `getCapacity()` should return `500`.

### 2. The Creators (Logistics Divisions)
Design an abstract base class named `LogisticsDivision`. It must contain:
* **The Factory Method**: A pure virtual function `std::unique_ptr<Vehicle> createVehicle() const`
* A concrete function `std::string planDelivery() const` that operates on a `Vehicle`. This method should call `createVehicle()`, then call `deliverCargo()` on the created vehicle, and return a string in the format: `"Delivery Plan: [Result of vehicle->deliverCargo()]"`.

Create two concrete creator classes that inherit from `LogisticsDivision`:
* `DeepSpaceDivision`: Its factory method should instantiate and return a `StarFreighter`.
* `SurfaceDivision`: Its factory method should instantiate and return a `PlanetaryRover`.

*(Note: Ensure you are using `<memory>`, `<string>`, and modern C++ memory management practices).*