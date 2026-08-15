#pragma once

#include "person.h"

#include <optional>

class room_assignment_printer;
using const_riterator = std::map<int, std::vector<Person>>::const_reverse_iterator;

struct block_wise_age{
    int age;
    int block;
};

class RoomAllotmentEngine{
    std::map<int, std::vector<Room>> block_wise_rooms; // unallotted room
    std::map<int, std::vector<Room>> alloted_rooms;    // todo: review this, i think not required this, can be handled
    // with taking parameter in Room itself which indicate if occupied or not
    std::vector<std::pair<Room, Person>> Person_allotted_to_rooms;
    std::vector<Person> not_allowed;
    std::vector<int> allowed_age;

    friend class room_assignment_printer;

    private:
  
     std::vector<int> find_expected_blocks(Person const& p) const;

public:
    RoomAllotmentEngine(std::map<int, std::vector<Room>> const& block_wise_rooms);

    //
    RoomAllotmentEngine(std::map<int, std::vector<Room>> const& block_wise_rooms, 
        std::vector<Person> booked_persons);

    int assign_pre_allocated_room(Person const& person);
};