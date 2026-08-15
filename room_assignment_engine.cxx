#include "room_assignment_engine.h"
#include <algorithm>
#include "utility.h"
#include <ranges>

  std::optional<std::pair<const_riterator, const_riterator>> 
  RoomAllotmentEngine::find_block_range_for_person_age(Person const&p ){
       
            if(!this->pre_allocated_first_half.empty() 
            && 
            this->pre_allocated_first_half.crbegin()->second.back().get_age() >= p.get_age())
            { 
                 const_riterator start = this->pre_allocated_first_half.crbegin();
                const_riterator end = this->pre_allocated_first_half.crend();
                return std::pair<const_riterator, const_riterator>(start, end);
            }
            else if(!this->pre_allocated_second_half.empty()
            && 
            this->pre_allocated_second_half.cbegin()->second.front().get_age() <= p.get_age()){
                auto start = this->pre_allocated_second_half.crbegin();
                auto end = this->pre_allocated_second_half.crend();
                return std::make_optional(std::make_pair(start, end));
            
            }

            return std::nullopt;
    }

    int RoomAllotmentEngine::find_block_number_for_unallocated_person(Person const& p) const{
         if(utility::is_age_lies_in_first_half_in_sorted_array(this->pre_unallocated_persons, p)){
            return this->pre_allocated_first_half.crbegin()->first;
         }else{
            return this->pre_allocated_second_half.cbegin()->first;
         }
        }

    std::vector<int> RoomAllotmentEngine::find_expected_blocks(Person const& p){
        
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

    RoomAllotmentEngine::RoomAllotmentEngine(std::map<int, std::vector<Room>> const& block_wise_rooms):
    block_wise_rooms{block_wise_rooms}{}

    RoomAllotmentEngine::RoomAllotmentEngine(std::map<int, std::vector<Room>> const& block_wise_rooms, 
        std::vector<Person> booked_persons):
    RoomAllotmentEngine{block_wise_rooms}{
                //utility::sort_as_per_age(booked_persons);
                std::ranges::sort(booked_persons, std::less<>{},
        [](auto const& p){ return p.get_age();});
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

    int RoomAllotmentEngine::assign_pre_allocated_room(Person const& person){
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
