#ifndef SHIELD_COMMAND_H_
#define SHIELD_COMMAND_H_

#include "../systems.h"
#include "command.h"

#include <memory>
#include <string>

class ShieldCommand : public Command {
    public:
        ShieldCommand(std::shared_ptr<ShipSystems> sys) {
            system_ = std::move(sys);
        }

        std::string execute() {
            return system_ -> ActivateShields();
        }
};

#endif