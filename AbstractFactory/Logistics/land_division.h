#ifndef DS_L_
#define DS_L_

#include "logistics_division.h"
#include "../Products/vehicle.h"
#include "../Products/planetary_rover.h"

#include <memory>

class LandDivision : public LogisticsDivision {
    public:
        std::unique_ptr<Vehicle> CreateVehicle() const override {
            return std::make_unique<PlanetaryRover>();
        }
};

#endif