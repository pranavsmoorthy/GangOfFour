#ifndef FIGHTER_BUILDER_H_
#define FIGHTER_BUILDER_H_

#include "builder.h"

#include <memory>

class FighterBuilder : public StarshipBuilder {
    public:
        std::unique_ptr<Starship> GetResult() override {
            std::unique_ptr<Starship> ptr = std::make_unique<Starship>();

            ptr -> SetHull("Titanium Armor");
            ptr -> SetEngine("Twin Ion Engines");
            ptr -> SetWeapon("Titanium Armor");

            return ptr;
        }
};

#endif