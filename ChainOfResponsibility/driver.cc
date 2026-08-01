#include "request.h"

#include "Handlers/officer.h"
#include "Handlers/ensign.h"
#include "Handlers/commander.h"
#include "Handlers/captain.h"

#include <iostream>
#include <memory>
#include <string>

int main() {
    auto ensign = std::make_shared<Ensign>();
    auto commander = std::make_shared<Commander>();
    auto captain = std::make_shared<Captain>();

    ensign -> set_next(commander);
    commander -> set_next(captain);

    Request routine_req{"Replicate Earl Grey Tea", 1};
    Request tactical_req{"Raise Deflector Shields", 2};
    Request critical_req{"Initiate Warp Sequence", 5};
    Request unhandled_req{"Alien Artifact Analysis", 2};

    std::cout << ensign -> handle_request(routine_req) << std::endl;
    std::cout << ensign -> handle_request(tactical_req) << std::endl;
    std::cout << ensign -> handle_request(critical_req) << std::endl;

    auto bad_ensign = std::make_shared<Ensign>();
    auto bad_commander = std::make_shared<Commander>();
    bad_ensign -> set_next(bad_commander);

    std::cout << bad_ensign -> handle_request(critical_req) << std::endl;

    return 0;
}