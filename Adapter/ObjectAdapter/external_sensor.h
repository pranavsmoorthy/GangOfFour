#ifndef EXTERNAL_H_
#define EXTERNAL_H_

#include <string>

class ExternalRadar {
    public:
        std::string Ping() const {
            return "Anomalies found";
        }
};

#endif