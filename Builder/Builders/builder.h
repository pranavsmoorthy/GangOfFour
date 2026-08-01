#ifndef BUILDER_H_
#define BUILDER_H_

#include "../starship.h"

#include <memory>
#include <string>

class StarshipBuilder {
    private:
        std::string hull_, engine_, weapons_;

    public:
        void BuildHull(std::string h) {
            hull_ = h;
        }

        void BuildEngine(std::string e) {
            engine_ = e;
        }

        void BuildWeapon(std::string w) {
            weapons_ = w;
        }

        virtual std::unique_ptr<Starship> GetResult() {
            std::unique_ptr<Starship> ptr = std::make_unique<Starship>();

            ptr -> SetHull(hull_);
            ptr -> SetEngine(engine_);
            ptr -> SetWeapon(weapons_);

            return ptr;
        }
};

#endif