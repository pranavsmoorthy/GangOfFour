#ifndef FOREST_H_
#define FOREST_H_

#include "biome.h"

#include "../Enemies/enemy.h"
#include "../Enemies/goblin.h"

#include <memory>
#include <string>

class ForestBiome : public Biome {
    public:
        ~ForestBiome() override {}

        std::unique_ptr<Enemy> SpawnEnemy() const override {
            return std::make_unique<Goblin>();
        }
};

#endif