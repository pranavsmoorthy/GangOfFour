#include "Observers/department.h"
#include "Observers/weapons.h"
#include "Observers/shields.h"

#include "sensor.h"

#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include <algorithm>

int main() {
    SensorArray sensors;
    WeaponsControl weapons;
    ShieldGenerator shields;
    
    sensors.Attach(&weapons);
    sensors.Attach(&shields);

    sensors.SetThreatLevel(1);
    std::cout << weapons.GetStatus() << std::endl;
    std::cout << shields.GetStatus() << std::endl;

    sensors.SetThreatLevel(3);
    std::cout << weapons.GetStatus() << std::endl;
    std::cout << shields.GetStatus() << std::endl;

    sensors.SetThreatLevel(5);
    std::cout << weapons.GetStatus() << std::endl;
    std::cout << shields.GetStatus() << std::endl;

    return 0;
}