#ifndef CORE_H_
#define CORE_H_

#include <string>

class PowerCore {
    public:
        virtual ~PowerCore() = 0;
        virtual std::string GeneratePower() = 0;
};

PowerCore::~PowerCore() = default;

#endif