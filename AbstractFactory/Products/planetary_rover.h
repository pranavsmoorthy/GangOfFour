#ifndef ROVER_H_
#define ROVER_H_

#include "vehicle.h"

#include <iostream>
#include <string>

class PlanetaryRover : public Vehicle {
    public:
        ~PlanetaryRover() override {
            std::cout << "Removed rover";
        }    

        std::string DeliverCargo() override {
            return "Delivering cargo across rugged planetary terrain.";
        }

        int GetCapacity() override {
            return 500;
        }
};

#endif