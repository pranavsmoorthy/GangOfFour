#ifndef CORE_H_
#define CORE_H_

#include "memento.h"

#include <string>
#include <memory>

class Core {
    private:
        int power_level_;
        int temperature_;

    public:
        Core() {
            power_level_ = 0;
            temperature_ = 0;
        }

        void SetParameters(int p, int t) {
            power_level_ = p;
            temperature_ = t;
        }

        std::string GetStatus() const {
            return "Core at Power: " + std::to_string(power_level_) 
                + ", Temp: " + std::to_string(temperature_);
        }

        std::unique_ptr<CoreMemento> Save() {
            return std::make_unique<CoreMemento>(power_level_, temperature_);
        }

        void Restore(const CoreMemento* memento) {
            power_level_ = memento -> power_level_;
            temperature_ = memento -> temperature_;
        }
};

#endif