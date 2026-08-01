#ifndef STARSHIP_H_
#define STARSHIP_H_

#include <string>

class Starship {
    private:
        std::string hull_, engine_, weapons_;

    public:
        void SetHull(std::string h) {
            hull_ = h;
        }

        void SetEngine(std::string e) {
            engine_ = e;
        }

        void SetWeapon(std::string w) {
            weapons_ = w;
        }

        std::string GetSpecifications() {
            return "Starship Specs - Hull: " + hull_
                 + ", Engine: " + engine_ 
                 + ", Weapons: " + weapons_;
        }
};

#endif