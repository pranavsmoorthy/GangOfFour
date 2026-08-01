#include "Logistics/logistics_division.h"
#include "Logistics/deep_space_division.h"
#include "Logistics/land_division.h"

#include "Products/vehicle.h"

#include <memory>
#include <iostream>

int main() {
    std::unique_ptr<LogisticsDivision> deep_space = std::make_unique<DeepSpaceDivision>();
    std::unique_ptr<LogisticsDivision> land = std::make_unique<LandDivision>();

    std::cout << deep_space -> PlanDelivery() << std::endl;
    std::cout << land -> PlanDelivery() << std::endl;

    std::unique_ptr<Vehicle> freighter = deep_space -> CreateVehicle();
    std::unique_ptr<Vehicle> rover = land -> CreateVehicle();

    std::cout << freighter -> GetCapacity() << std::endl;
    std::cout << rover -> GetCapacity() << std::endl;

    return 0;
}