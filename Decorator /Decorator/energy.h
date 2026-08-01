#ifndef ENERGY_H_
#define ENERGY_H_

#include "upgrade.h"

#include <string>
#include <memory>

class EnergyShield : public Upgrade  {
    public:
        EnergyShield(std::unique_ptr<BaseSuit> suit) {
            suit_ = std::move(suit);
        }

        std::string GetDescription() const override {
            return suit_ -> GetDescription() + ", Energy Shield";
        }

        int GetArmorRating() const override {
            return suit_ -> GetArmorRating() + 50;
        }
};

#endif