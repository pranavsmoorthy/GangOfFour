#ifndef REGISTRY_H_
#define REGISTRY_H_

#include "Drones/drone.h"

#include <memory>
#include <unordered_map>
#include <string>

class DroneRegistry {
    private:
        std::unordered_map<std::string, std::unique_ptr<Drone>> drone_map_;

    public:
        void RegisterPrototype(const std::string& key, std::unique_ptr<Drone> drone) {
            drone_map_.emplace(key, std::move(drone));
        }

        std::unique_ptr<Drone> SpawnDrone(const std::string& key) {
            try {
                return drone_map_.at(key) -> Clone();
            } catch (const std::runtime_error& e) {
                return nullptr;
            }
        }
};

#endif