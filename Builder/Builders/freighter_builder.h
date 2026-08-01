#ifndef FREIGHTER_BUILDER_H_
#define FREIGHTER_BUILDER_H_

#include "builder.h"

#include <memory>

class FreighterBuilder : public StarshipBuilder {
    public:
        std::unique_ptr<Starship> GetResult() override {
            std::unique_ptr<Starship> ptr = std::make_unique<Starship>();

            ptr -> SetHull("Reinforced Steel Cargo Bay");
            ptr -> SetEngine("Heavy Plasma Thrusters");
            ptr -> SetWeapon("Deflector Shields");

            return ptr;
        }
};

#endif