#ifndef BASIC_H_
#define BASIC_H_

#include "component.h"
#include <string>

class BasicPart : public ShipComponent {
    private:
        int power_draw_;

    public:
        BasicPart(const std::string& name, int power_draw) {
            name_ = name;
            power_draw_ = power_draw;
        }

        std::string GetName() const override {
            return name_;
        }

        int GetPowerDraw() const override {
            return power_draw_;
        }
};

#endif