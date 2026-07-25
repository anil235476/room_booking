#include "person.h"


class RoomAllotmentEngine
{
    std::vector<Room> total_rooms{1,2,3,4,5,6,7,8,9};
    std::map<int, std::vector<Room>> block_wise_rooms; // unallotted room
    std::map<int, std::vector<Room>> alloted_rooms;    // todo: review this, i think not required this, can be handled
    // with taking parameter in Room itself which indicate if occupied or not
    std::vector<std::pair<Room, Person>> Person_allotted_to_rooms;

public:

    RoomAllotmentEngine()
    {
        int const no_block = 2;
        int const rooms_each_block = 4;
        for(int i = 0; i < no_block; i++){
            for(int j = 0; j < rooms_each_block; j++){
                this->block_wise_rooms[i].push_back(this->total_rooms[i*no_block + j]);
            }
        }
    }

    RoomAllotmentEngine(std::map<int, std::vector<Room>> const& block_wise_rooms)
                    :block_wise_rooms{block_wise_rooms}{}


    bool assign_room(Person person)
    {
        for (auto i = this->block_wise_rooms.begin(); i != this->block_wise_rooms.end(); ++i)
        {
            auto room = i->second.back();
            i->second.pop_back();
            this->alloted_rooms[i->first].push_back(room);
            this->Person_allotted_to_rooms.push_back({std::pair{ room, person}}) ;
            if (i->second.empty())
            {
                this->block_wise_rooms.erase(i);
            }

            return true;
        }
        return false;
    }

    void print_alloted_rooms() const{
        for(auto const i : this->Person_allotted_to_rooms){
            const auto n = i.first.get_number();
            const auto name = i.second.get_name();
            std::cout<<"room - "<<n;
            std::cout<<", name - "<<name<<'\n';
            //std::cout<<"Room: "<<i.first.get_number()<<", name = "<<i.second.get_name()>>"\n";
        }
    }
};

