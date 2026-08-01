#ifndef BIOME_H_
#define BIOME_H_

#include "../Enemies/enemy.h"

#include <memory>
#include <string>

class Biome {
    public:
        virtual ~Biome() = 0;
        virtual std::unique_ptr<Enemy> SpawnEnemy() const = 0;
        
        std::string TriggerEncounter() {
            std::unique_ptr<Enemy> ptr = SpawnEnemy();
            return "Encounter Started: " + ptr -> Attack();
        }
};

Biome::~Biome() {}

#endif