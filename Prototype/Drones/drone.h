#ifndef DRONE_H_
#define DRONE_H_

#include <memory>
#include <string>

class Drone {
    public:
        virtual ~Drone() = 0;
        virtual std::unique_ptr<Drone> Clone() const = 0;
        virtual std::string Report() = 0;
};

Drone::~Drone() {}

#endif