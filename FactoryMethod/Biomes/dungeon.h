#ifndef DUNGEON_H_
#define DUNGEON_H_

#include "biome.h"

#include "../Enemies/enemy.h"
#include "../Enemies/skeleton.h"

#include <memory>
#include <string>

class DungeonBiome : public Biome {
    public:
        ~DungeonBiome() override {}

        std::unique_ptr<Enemy> SpawnEnemy() const override {
            return std::make_unique<Skeleton>();
        }
};

#endif