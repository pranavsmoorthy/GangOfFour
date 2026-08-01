#ifndef GOBLIN_H_
#define GOBLIN_H_

#include "enemy.h"
#include <string>

class Goblin : public Enemy {
    public:
        ~Goblin() override {}

        std::string Attack() override {
            return "Goblin attack";
        }

        int GetHealth() override {
            return 50;
        }
};

#endif