#pragma once

#include "person.h"
#include <algorithm>
#include "utility.h"

class room_assignment_printer;

template <class T>
bool not_for_block(int age, T iter){
    //if first age is greater than first and last room age, then person not belong to this block
    return iter->second.front().get_age() > age && iter->second.back().get_age() > age;
}

//returns the block number, in which the person should be accomodated as per his age.
//algorithm: find the block number where expected age is less than or equal.
//starting form the reverse iterator 
template<class T>
int get_block_number_to_allocate_for_person_age( T first_iter, T end, int age){
    T moving_iter = first_iter;
    while(moving_iter != end && not_for_block(age, moving_iter)){
                moving_iter++;
    }
    return moving_iter == end?-1:moving_iter->first;

}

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

     std::vector<int> find_expected_blocks(Person const& p){
        
           
            auto start = this->pre_allocated_first_half.crbegin();
            auto end = this->pre_allocated_first_half.crend();
            if(!this->pre_allocated_first_half.empty() 
            && 
            this->pre_allocated_first_half.crbegin()->second.front().get_age() >= p.get_age())
            { 
                //already allocated required variable start and end for this
                 //check first first half, if person age is less than equual to last block pre allocated 
                //person age, then he should be accomodated in first half of the blocks.
            }
            else if(!this->pre_allocated_second_half.empty()
            && 
            this->pre_allocated_second_half.cbegin()->second.front().get_age() <= p.get_age()){
                start = this->pre_allocated_second_half.crbegin();
                end = this->pre_allocated_second_half.crend();
                //check if second half pre allocated first block age is less than or equal to person age,
            // then he should be accomodated in second half of the blocks.
            }else{
                 //block should be found in first half if age lies in the first half of unallocated array,
                //else in second half~
                if(utility::is_age_lies_in_first_half_in_sorted_array(this->pre_unallocated_persons, p)){
                    //element lies in first half
                    const auto block_list = utility::get_nearby_block(this->pre_allocated_first_half.crbegin()->first, this->block_wise_rooms);
                    return block_list;
                }else{
                     const auto block_list = utility::get_nearby_block(this->pre_allocated_second_half.cbegin()->first, this->block_wise_rooms);
                    return block_list;
                }
                
            }

            //for the first and second half, find the block number where person should be accomodated as per his age.
            const auto ret =  get_block_number_to_allocate_for_person_age(start, end, p.get_age());
            const auto block = ret == -1?start->first:ret;
            const auto block_list = utility::get_nearby_block(block, this->block_wise_rooms);
            return block_list;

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

                //now check, if persons are more than rooms count or less.
                //in case of less persons or equal, lets fill the rooms from the upper bound.
                //in case of more person need to fill both half according as decided earlier.

                //lets fill in second half of the block
                const auto total_booking = booked_persons.size();
                
                int first_half_iterator = total_booking - second_half_rooms_count;
                int end_iterator_to_move = 0;
                if(first_half_iterator > first_half_rooms_count){
                    end_iterator_to_move = first_half_iterator - first_half_rooms_count;
                }

                //lets pre allocate room in second half of block
                auto second_iterator = booked_persons.crbegin();
                auto end_block_number = this->block_wise_rooms.crbegin();
                for(int i =0; i < second_half_block_count && second_iterator != booked_persons.crend(); i++ ){
                    for(int j =0; j < end_block_number->second.size() && second_iterator != booked_persons.crend(); 
                    j++){
                        this->pre_allocated_second_half[end_block_number->first].push_back(*second_iterator);
                        second_iterator++;
                    }
                    end_block_number++;
                }

                //
                for(int i =0; i < end_iterator_to_move;i++){
                    this->pre_unallocated_persons.push_back(*second_iterator);
                    second_iterator++;
                }
                 //now fill in first half of pre allocated room
                while(second_iterator != booked_persons.crend()){
                    
                    for(int j =0; j < end_block_number->second.size()
                    && second_iterator != booked_persons.crend(); 
                    j++){
                    this->pre_allocated_first_half[end_block_number->first].push_back(*second_iterator);
                    second_iterator++;
                }
                end_block_number++;
            }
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
            not_allowed.push_back(person);
            return -1;

    }
};