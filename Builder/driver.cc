#include "Builders/builder.h"
#include "Builders/fighter_builder.h"
#include "Builders/freighter_builder.h"

#include "shipyard.h"
#include "starship.h"

#include <iostream>
#include <memory>

int main() {
    Shipyard* shipyard = new Shipyard();

    StarshipBuilder* ge = new StarshipBuilder();
    StarshipBuilder* fi = new FighterBuilder();
    StarshipBuilder* fr = new FreighterBuilder();

    ge -> BuildEngine("aswjdsa");
    ge -> BuildHull("dkdkdd");
    ge -> BuildWeapon("dkadkd");

    std::unique_ptr<Starship> generic = shipyard -> construct(ge);
    std::unique_ptr<Starship> fighter = shipyard -> construct(fi);
    std::unique_ptr<Starship> freighter = shipyard -> construct(fr);

    std::cout << generic -> GetSpecifications() << std::endl;
    std::cout << fighter -> GetSpecifications() << std::endl;
    std::cout << freighter -> GetSpecifications() << std::endl;

    return 0;
}