#pragma once

#include "person.h"
#include <algorithm>
#include "utility.h"

class room_assignment_printer;
/*
algorithm for pre allocation.
keep a map for pre allocated Person in each block as per rooms location.
map<int, vector<Person>>
pre allocation would be dividing blocks in 2 parts and allocating person as per their age.

When ever, any person need to confirm allocation. then,
room has to be put into alloted_rooms, and Person needed to be put into Person_alloted_to_rooms list.
There would be no change in pre_allocated_person list as such.

There would be one list of pre_unallocated_person list as well,
which need to be bifurcated in two parts,
first half, will be tried to be accomodated in the first half of blocks last two block.
and if not found any room, then it will try to accomodate him in second half , intial 2 blocks.

and same goes for second half of unallocated person list.


therewould be some pre_unallocated_person list as well.
when ever any person which is to be allocated found in the list.
then that person is being put into

then 
*/

template<class T>
int total_values(std::map<int, T> arr, int first, int last){
        auto start = arr.begin();
        last = last - first;
        while(first>0){
            start++;
            first--;
        }

        int total_size = 0;
    
        while (last > 0){

           total_size = total_size + start->second.size();
           last--;
           start++;
        }
        return total_size;   
}

//returns the block number, in which the person should be accomodated as per his age.
//algorithm: find the block number where expected age is less than or equal.
//starting form the reverse iterator 
//FIXME: handle error case, when it return -1.
template<class T>
int get_block_number_to_allocate_for_person_age( T first_iter, T end, int age){
    T moving_iter = first_iter;
    while(moving_iter != end && moving_iter->second.front().get_age() > age){
                moving_iter++;
    }
    if( moving_iter == end){
        //std::string errror = "no block found for age = " + std::to_string(age);
        return -1;
       // throw std::runtime_error(errror);
    }

   return moving_iter->first;
   // return boundary_block;
}

void sort_as_per_age( std::vector<Person>& persons){
         std::sort(persons.begin(), persons.end(), [](auto first, auto second){
            return first.get_age() < second.get_age();
        });
}

class RoomAllotmentEngine{
    std::vector<Room> total_rooms{1,2,3,4,5,6,7,8,9};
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
            //will return array of expected block to be allocated to this person 
            //as on priority of age.
            // it will array of three block, which is to be tried  for allocating room to person.
            //first it will identify,in which block the person should be accomodted by 
            //checking pre allocated first half and second half probablity 
            //by comparing first half rooms last block age, if last block age of first half, 
            // is greter than or equal to person, then, person will be allocated in first half of rooms.
            //otherwise if his age is less than second half first block, then, he belongs to unallocated list.
            // then it is checked, then person age should be check if he lies in first or second half of unallocated list.
            //if lies in first half, then he should be accomodated in last 3 blocks of first half of blocks of rooms,
            //if it lies in second half of unallocated person, then he should be accomodated in last 3 blocks 
            //of the second half of the rooms' blocks.

            //in case of exact match of the first or second half of allocation,
            //then block of exact match and immediate 2 blocks should be sent back
            // if his block lies on boundary, then next two blocks should be sent back.


            //check first first half, if person age is less than equual to last block pre allocated 
            //person age, then he should be accomodated in first half of the blocks.
            if(!this->pre_allocated_first_half.empty() 
            && 
            this->pre_allocated_first_half.crbegin()->second.front().get_age() >= p.get_age())
            {
                 const auto ret =  get_block_number_to_allocate_for_person_age(this->pre_allocated_first_half.crbegin(),
                 this->pre_allocated_first_half.crend(), p.get_age());
                 const auto block = ret == -1?this->pre_allocated_first_half.crbegin()->first:ret;
                 const auto block_list = utility::get_nearby_block(block, this->block_wise_rooms);
                 return block_list;
            }
            //check if second half pre allocated first block age is less than or equal to person age,
            // then he should be accomodated in second half of the blocks.
            else if(!this->pre_allocated_second_half.empty()
            && 
            this->pre_allocated_second_half.cbegin()->second.front().get_age() <= p.get_age()){
                //find the blocks in the second half
                const auto ret =  get_block_number_to_allocate_for_person_age(this->pre_allocated_second_half.crbegin(),
                 this->pre_allocated_second_half.crend(), p.get_age());
                 const auto block = ret == -1?this->pre_allocated_second_half.cbegin()->first:ret;
                 const auto block_list = utility::get_nearby_block(block, this->block_wise_rooms);
                 return block_list;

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
     }

public:
    RoomAllotmentEngine(std::map<int, std::vector<Room>> const& block_wise_rooms):
    block_wise_rooms{block_wise_rooms}{}

    //
    RoomAllotmentEngine(std::map<int, std::vector<Room>> const& block_wise_rooms, 
        std::vector<Person> booked_persons):
    RoomAllotmentEngine{block_wise_rooms}{
                sort_as_per_age(booked_persons);
                const auto total_block = this->block_wise_rooms.size();
                const auto first_half_block = total_block/2;
                const auto second_half_block_count = total_block - first_half_block;
                const auto first_half_rooms_count = total_values(this->block_wise_rooms, 0, first_half_block);
                const auto second_half_rooms_count = total_values(this->block_wise_rooms, first_half_block, total_block);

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
    try{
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
        catch(std::exception const& e){
            std::cout<<"exception occur in "<<person.get_name()<<" : "<<e.what()<<std::endl;
            return -1;
        }

    }
};