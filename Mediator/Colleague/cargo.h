#ifndef CARGO_H_
#define CARGO_H_

#include "../Mediators/tower.h"
#include "base_ship.h"

#include <string>

class CargoFreighter : public BaseShip {
    public:
        CargoFreighter(ControlTower* t) : BaseShip(t) {}
};

#endif