#ifndef SHIELDS_H_
#define SHIELDS_H_

#include "department.h"

class ShieldGenerator : public ShipDepartment {
    public:
        void Update(int threat_level) {
            if (threat_level >= 3) {
                status_ = "Shield raised";
            } else {
                status_ = "Shields offline";
            }
        }
};

#endif