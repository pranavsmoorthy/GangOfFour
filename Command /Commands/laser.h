#ifndef LASER_COMMAND_H_
#define LASER_COMMAND_H_

#include "../systems.h"
#include "command.h"

#include <memory>
#include <string>

class LaserCommand : public Command {
    public:
        LaserCommand(std::shared_ptr<ShipSystems> sys) {
            system_ = std::move(sys);
        }

        std::string execute() {
            return system_ -> FireLasers();
        }
};

#endif