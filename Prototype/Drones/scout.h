#ifndef SCOUT_H_
#define SCOUT_H_

#include "drone.h"

#include <memory>
#include <string>

class ScoutDrone : public Drone {
    private:
        int serial_number_;

    public:
        ~ScoutDrone() override {}

        ScoutDrone(int serial) {
            serial_number_ = serial;
        }

        std::unique_ptr<Drone> Clone() const override {
            return std::make_unique<ScoutDrone>(serial_number_);
        }

        std::string Report() override {
            return "Scout Drone: " + std::to_string(serial_number_);
        }
}; 

#endif