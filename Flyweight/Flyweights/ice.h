#ifndef ICE_H_
#define ICE_H_

#include <string>
#include "model.h"

class IceAsteroid : public AsteroidModel {
    public:
        std::string Render(int x, int y, int velocity) {
            return 
                "Rendering Ice Asteroid (Crystalline Texture) at ["
                + std::to_string(x) + ", " + std::to_string(y)
                + "] moving at " + std::to_string(velocity) + " m/s.";
        }
};

#endif