#pragma once

#include "person.h"
#include "room.h"
#include <optional>
#include <span>

class room_assignment_printer;
using const_riterator = std::map<int, std::vector<Person>>::const_reverse_iterator;

class RoomAllotmentEngine
{
private:
    std::map<int, std::vector<Room>> block_wise_rooms; // unallotted room
    std::map<int, std::vector<Room>> alloted_rooms;    // todo: review this, i think not required this, can be handled
    // with taking parameter in Room itself which indicate if occupied or not
    // std::vector<std::pair<Room, Person>> Person_allotted_to_rooms;
    std::map<int, Person> Person_allotted_to_rooms;
    std::vector<Person> not_allowed;
    std::vector<int> allowed_age;

    friend class room_assignment_printer;

private:
    void reset();
    std::vector<int> find_expected_blocks(Person const &p) const;
    int find_block_number(int room_number) const;
    int allocate_room(int block_number, int room_number, Person const &p);
    bool unallocate_room(int block_number, int room_number);
    bool assign_rooom_config(const Room &r);

    public:
        RoomAllotmentEngine(std::map<int, std::vector<Room>> const &block_wise_rooms);

        //
        RoomAllotmentEngine(std::map<int, std::vector<Room>> const &block_wise_rooms,
                            std::vector<Person> booked_persons);
        bool pre_allocate_rooms(std::vector<Person> booked_persons);
        int get_pre_allocated_room(Person const &person) const;
        bool assign_room(Person const &person, int room_number);
        bool unassigned_room(int room_number);
        bool allow_room_booking(int number, bool allow);
        bool is_room_booking_allowed(int room_number) const;
        bool config_rooms(std::vector<Room> const& rooms);
        std::vector<Room> get_blocked_room() const;
        const Room& get_room(int room_number, int block) const;
        const std::map<int, std::vector<Room>>& get_block_wise_room() const;
    };