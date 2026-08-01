#ifndef PLASMA_H_
#define PLASMA_H_

#include "core.h"
#include <string>

class PlasmaCore : public PowerCore {
    public:
        std::string GeneratePower() {
            return "Plasma Energy";
        }
};

#endif