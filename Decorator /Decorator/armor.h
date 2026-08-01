#ifndef ARMOR_H_
#define ARMOR_H_

#include "upgrade.h"

#include <string>
#include <memory>

class Armor : public Upgrade  {
    public:
        Armor(std::unique_ptr<BaseSuit> suit) {
            suit_ = std::move(suit);
        }

        std::string GetDescription() const override {
            return suit_ -> GetDescription() + ", Armor Plating";
        }

        int GetArmorRating() const override {
            return suit_ -> GetArmorRating() + 25;
        }
};

#endif