#ifndef ENSIGN_H_
#define ENSIGN_H_

#include "../request.h"
#include "officer.h"

#include <memory>
#include <string>

class Ensign : public Officer {
    public:
        void set_next(std::shared_ptr<Officer> next) {
            next_officer_ = std::move(next);
        }

        std::string handle_request(const Request& request) {
            if (request.severity <= 1) {
                return "Ensign handled: " + request.description;
            } else {
                if (next_officer_ == nullptr) {
                    return "Request ignored: " + request.description;
                } else {
                    return next_officer_ -> handle_request(request);
                }
            }
        }
};

#endif