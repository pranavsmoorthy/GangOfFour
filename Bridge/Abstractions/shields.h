#ifndef SHIELD_H_
#define SHIELD_H_

#include "system.h"

#include <string>
#include <memory>

class ShieldSystem : public ShipSystem {
    public:
        std::string Operate() const override {
            return "Shield powered by: " + power_source_ -> GeneratePower();
        }
};

#endif