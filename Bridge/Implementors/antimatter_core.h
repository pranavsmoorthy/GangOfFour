#ifndef ANTIMATTER_H_
#define ANTIMATTER_H_

#include "core.h"
#include <string>

class AntimatterCore : public PowerCore {
    public:
        std::string GeneratePower() {
            return "Antimatter Energy";
        }
};

#endif