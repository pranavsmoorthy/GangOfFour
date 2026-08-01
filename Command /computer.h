#ifndef COMPUTER_H_
#define COMPUTER_H_

#include "systems.h"
#include "Commands/command.h"

#include <memory>
#include <string>
#include <vector>

class TacticalComputer {
    private:
        std::vector<std::unique_ptr<Command>> command_queue;

    public:
        void AddCommand(std::unique_ptr<Command> cmd) {
            command_queue.push_back(std::move(cmd));
        }

        std::vector<std::string> ExecuteAll() {
            std::vector<std::string> results;

            while (!command_queue.empty()) {
                results.push_back(command_queue.back() -> execute());
                command_queue.pop_back();
            }

            return results;
        }
};

#endif