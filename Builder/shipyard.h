#ifndef SHIPYARD_H_
#define SHIPYARD_H_

#include "./Builders/builder.h"
#include "starship.h"

#include <memory>

class Shipyard {
    public:
        std::unique_ptr<Starship> construct(StarshipBuilder* builder) {
            return builder -> GetResult();
        }
};

#endif