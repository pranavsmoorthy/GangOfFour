#include "adapter.h"
#include "external_sensor.h"
#include "standard_sensor.h"

#include <string>
#include <iostream>
#include <memory>

int main() {
    std::unique_ptr<Adapter> adapter = std::make_unique<Adapter>(std::make_shared<ExternalRadar>());
    std::cout << adapter -> DetectObstacles();

    return 0;
}