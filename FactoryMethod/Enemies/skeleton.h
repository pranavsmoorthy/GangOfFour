#ifndef SKELETON_H_
#define SKELETON_H_

#include "enemy.h"
#include <string>

class Skeleton : public Enemy {
    public: 
        ~Skeleton() override {}

        std::string Attack() override {
            return "Skeleton attack";
        }

        int GetHealth() override {
            return 80;
        }
};

#endif