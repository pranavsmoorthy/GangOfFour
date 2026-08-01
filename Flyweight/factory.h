#ifndef FACTORY_H_
#define FACTORY_H_

#include "Flyweights/model.h"

#include <memory>
#include <string>
#include <unordered_map>

class AsteroidFactory {
    private:
        std::unordered_map<std::string, std::shared_ptr<AsteroidModel>> pool_;

    public:
        std::shared_ptr<AsteroidModel> GetAsteroid(const std::string& type) {
            auto it = pool_.find(type);

            if (it != pool_.end()) {
                return (it -> second);
            } else {
                return nullptr;
            }
        }

        void AddToPool(const std::string& type, std::shared_ptr<AsteroidModel> asteroid) {
            if (pool_.find(type) == pool_.end()) {
                pool_.insert({type, std::move(asteroid)});
            }
        }

        std::size_t GetPoolSize() {
            return pool_.size();
        }
};

#endif