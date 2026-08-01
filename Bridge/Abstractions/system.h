#ifndef SYSTEM_H_
#define SYSTEM_H_

#include "../Implementors/core.h"

#include <string>
#include <memory>

class ShipSystem {
    protected:
        std::shared_ptr<PowerCore> power_source_;

    public:
        ShipSystem(const std::shared_ptr<PowerCore>&& core) {
            power_source_ = std::move(core);
        }

        virtual ~ShipSystem() = 0;
        virtual std::string Operate() const = 0;
};

ShipSystem::~ShipSystem() = default;

#endif