#pragma once
#include "room_assignment_engine.h"

class room_assignment_printer{
    public:
    static void print_preallocated_rooms(RoomAllotmentEngine const& engine){
        std::cout<<"pre allocated first half\n";
        int room_count = 1;
        for(auto const& i : engine.pre_allocated_first_half){
            std::cout<<"block - "<<i.first<<'\n';
            for(auto const& j : i.second){
                std::cout<<"name = "<<j.get_name()<<", age = "<<j.get_age()<< "room - "<<room_count++<<"\n";
            }
        }
        std::cout<<"pre allocated second half\n";
        for(auto const& i : engine.pre_allocated_second_half){
            std::cout<<"block - "<<i.first<<'\n';
            for(auto const& j : i.second){
                std::cout<<"name = "<<j.get_name()<<", age = "<<j.get_age()<< "room - "<<room_count++<<"\n";
            }
        }
    }
    static void print_alloted_rooms(RoomAllotmentEngine const& engine){
        for(auto const i : engine.Person_allotted_to_rooms){
            const auto n = i.first.get_number();
            const auto name = i.second.get_name();
            std::cout<<"room - "<<n;
            std::cout<<", name - "<<name<<", age - "<< i.second.get_age()<<'\n';
            // std::cout<<"unalloted room blocks"<<block_wise_rooms.size()<<'\n';
            //std::cout<<"Room: "<<i.first.get_number()<<", name = "<<i.second.get_name()>>"\n";
        }
        std::cout<<"not allocated \n";
        std::for_each(engine.not_allowed.begin(), engine.not_allowed.end(), 
                [](const Person & v){
                    std::cout<<"name = "<<v.get_name()<<", age = "<<v.get_age()<<"\n";
                }
        );
    }

};