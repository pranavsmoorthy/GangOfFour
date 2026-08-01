#ifndef ADAPTER_H_
#define ADAPTER_H_

#include "external_sensor.h"
#include "standard_sensor.h"

#include <string>
#include <memory>

class Adapter : public StandardSensorGrid {
    private:
        std::shared_ptr<ExternalRadar> ext;

    public:
        Adapter(const std::shared_ptr<ExternalRadar>& other) {
            ext = std::move(other);
        }

        std::string DetectObstacles() {
            return ext -> Ping();
        }
};

#endif