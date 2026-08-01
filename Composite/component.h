#ifndef COMPONENT_H_
#define COMPONENT_H_

#include <string>

class ShipComponent {
    protected:
        std::string name_;

    public:
        virtual ~ShipComponent() = 0;
        virtual std::string GetName() const = 0;
        virtual int GetPowerDraw() const = 0;
};

ShipComponent::~ShipComponent() = default;

#endif