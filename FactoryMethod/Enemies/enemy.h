#ifndef ENEMY_H_
#define ENEMY_H_

#include <string>

class Enemy {
    public:
        virtual ~Enemy() = 0;

        virtual std::string Attack() = 0;
        virtual int GetHealth() = 0;
};

Enemy::~Enemy() {}

#endif