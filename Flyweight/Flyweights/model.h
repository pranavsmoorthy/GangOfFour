#ifndef MODEL_H_
#define MODEL_H_

#include <string>

class AsteroidModel {
    public:
        virtual ~AsteroidModel() = 0;
        virtual std::string Render(int x, int y, int velocity) = 0;
};

AsteroidModel::~AsteroidModel() = default;

#endif