#include "Biomes/biome.h"
#include "Biomes/dungeon.h"
#include "Biomes/forest.h"

#include <iostream>
#include <memory>

int main() {
    Biome* du = new DungeonBiome();
    Biome* fo = new ForestBiome();

    std::cout << du -> TriggerEncounter() << std::endl;
    std::cout << fo -> TriggerEncounter() << std::endl;

    return 0;
}