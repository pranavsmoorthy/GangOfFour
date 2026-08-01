#ifndef STAR_FREIGHT_H_
#define STAR_FREIGHT_H_

#include "vehicle.h"

#include <iostream>
#include <string>

class StarFreighter : public Vehicle {
    public:
        ~StarFreighter() override {
            std::cout << "Removed freighter";
        }

        std::string DeliverCargo() override {
            return "Delivering cargo through deep space via warp drive.";
        }

        int GetCapacity() override {
            return 10000;
        }
};

#endif