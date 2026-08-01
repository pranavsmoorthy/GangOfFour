#ifndef MINER_H_
#define MINER_H_

#include "drone.h"

#include <memory>
#include <string>

class MinerDrone : public Drone {
    private:
        int serial_number_;

    public:
        ~MinerDrone() override {}

        MinerDrone(int serial) {
            serial_number_ = serial;
        }

        std::unique_ptr<Drone> Clone() const override {
            return std::make_unique<MinerDrone>(serial_number_);
        }

        std::string Report() override {
            return "Miner Drone: " + std::to_string(serial_number_);
        }
}; 

#endif