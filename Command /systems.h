#ifndef SYSTEMS_H_
#define SYSTEMS_H_

#include <string>

class ShipSystems {
    public:
        std::string ActivateShields() {
            return "Activated shields";
        }

        std::string FireLasers() {
            return "Lasers fired";
        }
};

#endif