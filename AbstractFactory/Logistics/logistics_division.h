#ifndef LOGISTICS_H_
#define LOGISTICS_H_

#include "../Products/vehicle.h"

#include <memory>
#include <string>
#include <iostream>

class LogisticsDivision {
    public:
        virtual ~LogisticsDivision() {
            std::cout << "Removed logistics division";
        }

        virtual std::unique_ptr<Vehicle> CreateVehicle() const = 0;
        
        std::string PlanDelivery() const {
            std::unique_ptr<Vehicle> v_ptr = CreateVehicle();

            std::string s = "Delivery Plan: ";
            s += v_ptr -> DeliverCargo();

            return s;
        };
};

#endif