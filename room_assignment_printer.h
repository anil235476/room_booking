#pragma once
#include "room_assignment_engine.h"
#include <print>

class room_assignment_printer{
    public:
   
    static void print_alloted_rooms(RoomAllotmentEngine const& engine){
        for(auto const i : engine.Person_allotted_to_rooms){
            const auto n = i.first.get_number();
            const auto name = i.second.get_name();
            std::print("room - {}, name - {}, age - {}\n",
            n, name, i.second.get_age());
        }

        std::println("unallocated persons");

        std::for_each(engine.not_allowed.begin(), engine.not_allowed.end(), 
                [](const Person & v){
                    std::println("name - {}, age = {}", v.get_name(), v.get_age());
                }
        );
    }

};