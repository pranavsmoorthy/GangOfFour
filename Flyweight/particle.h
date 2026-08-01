#ifndef PARTICLE_H_
#define PARTICLE_H_

#include "factory.h"
#include "Flyweights/model.h"

#include <string>
#include <memory>

class AsteroidParticle {
    private:
        int x_;
        int y_;
        int velocity_;

        std::shared_ptr<AsteroidModel> model_;

    public:
        AsteroidParticle(int x, int y, int velocity, std::shared_ptr<AsteroidModel> model) {
            x_ = x;
            y_ = y;
            velocity_ = velocity;
            model_ = std::move(model);
        }

        std::string Draw() const {
            return model_ -> Render(x_, y_, velocity_);
        }
};

#endif