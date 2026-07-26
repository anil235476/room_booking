#pragma once

#include "person.h"
#include <algorithm>
#include "utility.h"
#include <ranges>
#include <optional>

class room_assignment_printer;
using const_riterator = std::map<int, std::vector<Person>>::const_reverse_iterator;

class RoomAllotmentEngine{
    std::map<int, std::vector<Room>> block_wise_rooms; // unallotted room
    std::map<int, std::vector<Room>> alloted_rooms;    // todo: review this, i think not required this, can be handled
    // with taking parameter in Room itself which indicate if occupied or not
    std::vector<std::pair<Room, Person>> Person_allotted_to_rooms;
    std::map<int, std::vector<Person>> pre_allocated_first_half;
    std::map<int, std::vector<Person>> pre_allocated_second_half;
    std::vector<Person> pre_unallocated_persons;
    std::vector<Person> not_allowed;

    friend class room_assignment_printer;

    private:
  

    std::optional<std::pair<const_riterator, const_riterator>> find_block_range_for_person_age(Person const&p );

    int find_block_number_for_unallocated_person(Person const& p) const{
         if(utility::is_age_lies_in_first_half_in_sorted_array(this->pre_unallocated_persons, p)){
            return this->pre_allocated_first_half.crbegin()->first;
         }else{
            return this->pre_allocated_second_half.cbegin()->first;
         }
        }

     std::vector<int> find_expected_blocks(Person const& p){
        
            auto iter_range = this->find_block_range_for_person_age(p);
            if(iter_range.has_value()){
                const auto [start, end] = iter_range.value();
                const auto ret =  utility::get_block_number_to_allocate_for_person_age(start, end, p.get_age());
                const auto block = ret;
                const auto block_list = utility::get_nearby_block(block, this->block_wise_rooms);
                return block_list;
            }
            else{
                const auto block = this->find_block_number_for_unallocated_person(p);
                return utility::get_nearby_block(block, this->block_wise_rooms);
            }
     }
    

public:
    RoomAllotmentEngine(std::map<int, std::vector<Room>> const& block_wise_rooms):
    block_wise_rooms{block_wise_rooms}{}

    //
    RoomAllotmentEngine(std::map<int, std::vector<Room>> const& block_wise_rooms, 
        std::vector<Person> booked_persons):
    RoomAllotmentEngine{block_wise_rooms}{
                utility::sort_as_per_age(booked_persons);
                const auto total_block = this->block_wise_rooms.size();
                const auto first_half_block = total_block/2;
                const auto second_half_block_count = total_block - first_half_block;
                const auto first_half_rooms_count = utility::total_values(this->block_wise_rooms, 0, first_half_block);
                const auto second_half_rooms_count = utility::total_values(this->block_wise_rooms, first_half_block, total_block);

                const auto total_booking = booked_persons.size();
             
                const auto second_block_rooms_to_fill = std::min(static_cast<int>(total_booking), 
                static_cast<int>(second_half_rooms_count));
                const auto first_block_rooms_to_fill = std::min(static_cast<int>(total_booking - second_block_rooms_to_fill),
                static_cast<int>(first_half_rooms_count));
                const int unallocated_persons = total_booking - first_block_rooms_to_fill - second_block_rooms_to_fill;
                auto block_iter = this->block_wise_rooms.begin();
                auto start = booked_persons.begin();

                //first block preallocation
                block_iter = utility::pre_allocate_blocks(start, block_iter, first_half_block, first_block_rooms_to_fill, this->pre_allocated_first_half);
                start = start + first_block_rooms_to_fill;

                //unalloed persons 
                this->pre_unallocated_persons.append_range(
                    std::ranges::subrange(start , 
                        start + unallocated_persons)
                    );
                //second block preallocation
                start = start + unallocated_persons;
                utility::pre_allocate_blocks(start, block_iter, second_half_block_count, second_block_rooms_to_fill, this->pre_allocated_second_half);

    }

    int assign_pre_allocated_room(Person const& person){
            const auto blocks = this->find_expected_blocks(person);
            auto first = blocks.begin();
            auto last = blocks.end();

            while(first != last){
                if(this->block_wise_rooms[*first].size() > this->alloted_rooms[*first].size()){
                    //
                    const auto i = this->alloted_rooms[*first].size();
                    this->alloted_rooms[*first].push_back(this->block_wise_rooms[*first].at(i));
                    this->Person_allotted_to_rooms.push_back({std::pair{ this->block_wise_rooms[*first].at(i), person}}) ;
                    return this->block_wise_rooms[*first].at(i).get_number();
                }
                first++;
            }
        
           // throw std::runtime_error("person not allowed - name = " + person.get_name() + ", age = " + std::to_string(person.get_age()));
            not_allowed.push_back(person);
            return -1;

    }
};