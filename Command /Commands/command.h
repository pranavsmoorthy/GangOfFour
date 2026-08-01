#ifndef COMMAND_H_
#define COMMAND_H_

#include "../systems.h"

#include <memory>
#include <string>

class Command {
    protected:
        std::shared_ptr<ShipSystems> system_;

    public:
        virtual ~Command() = 0;
        virtual std::string execute() = 0;
};

Command::~Command() = default;

#endif