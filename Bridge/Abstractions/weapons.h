#ifndef WEAPONS_H_
#define WEAPONS_H_

#include "system.h"

#include <string>
#include <memory>

class WeaponsSystem : public ShipSystem {
    public:
        std::string Operate() const override {
            return "Weapons powered by: " + power_source_ -> GeneratePower();
        }
};

#endif