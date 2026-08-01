#include "factory.h"
#include "particle.h"

#include "Flyweights/model.h"
#include "Flyweights/ice.h"
#include "Flyweights/iron.h"

#include <iostream>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

int main() {
    std::unique_ptr<AsteroidFactory> factory = std::make_unique<AsteroidFactory>();

    factory -> AddToPool("Ice", std::make_shared<IceAsteroid>());
    factory -> AddToPool("Iron", std::make_shared<IronAsteroid>());

    std::vector<AsteroidParticle> asteroid_belt;

    for (int i = 0; i < 5000; i++) {
        if (i % 2 == 0) {
            asteroid_belt.emplace_back(100 + i, 200 + i, 50, factory -> GetAsteroid("Iron"));
        } else {
            asteroid_belt.emplace_back(300 + i, 400 + i, 65, factory -> GetAsteroid("Ice"));
        }
    }

    for (const auto& a : asteroid_belt) {
        std::cout << a.Draw() << std::endl;
    }

    std::cout << "Asteroid Model Pool Size: " << factory -> GetPoolSize() << std::endl;

    return 0;
}