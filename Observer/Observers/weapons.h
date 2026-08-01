#ifndef WEAPONS_H_
#define WEAPONS_H_

#include "department.h"

class WeaponsControl : public ShipDepartment {
    public:
        void Update(int threat_level) {
            if (threat_level >= 5) {
                status_ = "Weapons armed";
            } else {
                status_ = "Weapons on standby.";
            }
        }
};

#endif