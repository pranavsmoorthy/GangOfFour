#ifndef STAR_H_
#define STAR_H_

#include "../Mediators/tower.h"
#include "base_ship.h"

#include <string>

class StarFighter : public BaseShip {
    public:
        StarFighter(ControlTower* t) : BaseShip(t) {}
};

#endif