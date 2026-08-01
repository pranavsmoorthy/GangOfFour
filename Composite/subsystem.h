#ifndef SUBSYSTEM_H_
#define SUBSYSTEM_H_

#include "component.h"

#include <string>
#include <memory>
#include <vector>
#include <algorithm>

class Subsystem : public ShipComponent {
    private:
        std::vector<std::unique_ptr<ShipComponent>> components_;

    public:
        Subsystem(const std::string& name) {
            name_ = name;
            components_.reserve(0);
        }

        std::string GetName() const override {
            return name_;
        }

        int GetPowerDraw() const override {
            int power = 0;

            for (const auto& c : components_) {
                power += c -> GetPowerDraw();
            }

            return power;
        }

        void AddComponent(std::unique_ptr<ShipComponent> component) {
            components_.push_back(std::move(component));
        }
};

#endif