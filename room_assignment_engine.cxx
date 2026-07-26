#include "room_assignment_engine.h"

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
