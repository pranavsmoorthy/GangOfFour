#ifndef OFFICER_H_
#define OFFICER_H_

#include "../request.h"

#include <memory>
#include <string>

class Officer {
    protected:
        std::shared_ptr<Officer> next_officer_;
    
    public:
        Officer() {
            next_officer_ = nullptr;
        }    

        virtual ~Officer() = 0;

        virtual void set_next(std::shared_ptr<Officer> next) = 0;
        virtual std::string handle_request(const Request& request) = 0;
};

Officer::~Officer() = default;

#endif