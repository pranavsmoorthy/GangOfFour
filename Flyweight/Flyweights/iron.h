#ifndef IRON_H_
#define IRON_H_

#include <string>
#include "model.h"

class IronAsteroid : public AsteroidModel {
    public:
        std::string Render(int x, int y, int velocity) {
            return 
                "Rendering Iron Asteroid (Metallic Texture) at ["
                + std::to_string(x) + ", " + std::to_string(y)
                + "] moving at " + std::to_string(velocity) + " m/s.";
        }
};

#endif