#ifndef DS_H_
#define DS_H_

#include "logistics_division.h"
#include "../Products/vehicle.h"
#include "../Products/star_freighter.h"

#include <memory>

class DeepSpaceDivision : public LogisticsDivision {
    public:
        std::unique_ptr<Vehicle> CreateVehicle() const override {
            return std::make_unique<StarFreighter>();
        }
};

#endif