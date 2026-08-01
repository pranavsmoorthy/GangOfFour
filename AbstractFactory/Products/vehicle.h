#ifndef VEHICLE_H_
#define VEHICLE_H_

#include <string>
#include <iostream>

class Vehicle {
    public:;
        virtual ~Vehicle() {
            std::cout << "Removed";
        }

        virtual std::string DeliverCargo() = 0;
        virtual int GetCapacity() = 0;
};

#endif