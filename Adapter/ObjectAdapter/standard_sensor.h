#ifndef STANDARD_H_
#define STANDARD_H_

#include <string>

class StandardSensorGrid {
    public:
        virtual ~StandardSensorGrid() = 0;
        virtual std::string DetectObstacles() = 0;
};

StandardSensorGrid::~StandardSensorGrid() = default;

#endif