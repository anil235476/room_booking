#include "room_assignment_engine.h"
#include <algorithm>
#include "utility.h"
#include <ranges>
#include <exception>
#include <numeric>
#include <print>
#include <numeric>
#include <cassert>
#include <format>


    std::vector<int> RoomAllotmentEngine::find_expected_blocks(Person const& p) const{

        auto iter =  std::find_if(this->allowed_age.begin(), this->allowed_age.end(), 
            [p](auto const it){ return it >= p.get_age();} 
        );
        const auto block_number = std::distance(this->allowed_age.begin(), iter ) + 1;
    
        const auto block_list = utility::get_nearby_block(block_number, this->block_wise_rooms);
        return block_list;
           
     }

     //FIXME: can be improved, see example of age 
     int RoomAllotmentEngine::find_block_number(int room_number) const{
        auto match_room = [room_number](const Room& room){
            return room.get_number() == room_number;
        };
        for( const auto&[block, rooms]:block_wise_rooms){
            auto found =  std::ranges::find_if(rooms, match_room);
            if(found != rooms.end()){
                return block;
            }
        }
        const auto err = std::format("not able to find block for room = {0}", room_number);
        throw std::runtime_error(err); 
     }

    RoomAllotmentEngine::RoomAllotmentEngine(std::map<int, std::vector<Room>> const& block_wise_rooms):
    block_wise_rooms{block_wise_rooms}{}

    RoomAllotmentEngine::RoomAllotmentEngine(std::map<int, std::vector<Room>> const& block_wise_rooms, 
        std::vector<Person> booked_persons):
    RoomAllotmentEngine{block_wise_rooms}{
                std::ranges::sort(booked_persons, std::less<>{},
        [](auto const& p){ return p.get_age();});
                
                const auto total_booking = booked_persons.size();
                auto block_rooms_count_arr = this->block_wise_rooms  | std::views::values | std::views::transform(
                    [](const auto& v){return v.size();});
                const auto total_rooms =  std::accumulate(block_rooms_count_arr.begin(), block_rooms_count_arr.end(), 0);
                std::println("total rooms {0}", total_rooms);
                std::println("total booking last age {0}, size = {1}",booked_persons.crbegin()->get_age(), booked_persons.size());
                assert(total_rooms == 70);//FIXME : remove it
                if(total_booking >= total_rooms){
                    const float each_room_person = (float)total_booking / (float)total_rooms;
                    std::println("each room person {0}", each_room_person);
                    int running_totol_rooms = 0;
                    for(const auto i : block_rooms_count_arr){
                        running_totol_rooms += i;
                        float index = (float)running_totol_rooms * each_room_person;
                        std::println("index = {0}", (int)index);
                        this->allowed_age.push_back(booked_persons[index-1].get_age());
                    }

                    {//FIXME: it is test remove it soon
                    std::println("allowed ages {0}, total room = {1}", this->allowed_age, running_totol_rooms);
                    const int total_block = this->block_wise_rooms.size();
                    assert(this->allowed_age[total_block-1] == booked_persons.crbegin()->get_age());
                    }
                   
                }else{
                    //FIXME: handle when rooms booking is less than rooms count
                    const auto extra_rooms_count = total_rooms - total_booking;
                    int running_totol_rooms = 0;
                    for(const auto i : block_rooms_count_arr){
                        running_totol_rooms += i;
                        if(running_totol_rooms < extra_rooms_count){
                            this->allowed_age.push_back(0);
                        }else{
                            this->allowed_age.push_back(booked_persons[running_totol_rooms-extra_rooms_count-1].get_age());
                        }
                    }
                    std::println("allowed ages {0}, total room = {1}", this->allowed_age, running_totol_rooms);
                    
                }
    }


    //FIXME: this also  takes block and room number, block number is ignored.
    //but it is useful info for further processing.
    int RoomAllotmentEngine::get_pre_allocated_room(Person const& person) const{
        const auto blocks = this->find_expected_blocks(person);
        std::println("expected blocks in pre_allocated {0}", blocks);
        auto first = blocks.begin();
        auto last = blocks.end();
        while(first != last){
                int alloted_room_index = 0;
                if(auto alloted_block =  this->alloted_rooms.find(*first); 
                    alloted_block != this->alloted_rooms.end()){
                        alloted_room_index = alloted_block->second.size();
                }
                
                if(this->block_wise_rooms.at(*first).size() > alloted_room_index){
                    //
                    return this->block_wise_rooms.at(*first).at(alloted_room_index).get_number();
                }
                first++;
        }
        
        // throw std::runtime_error("person not allowed - name = " + person.get_name() + ", age = " + std::to_string(person.get_age()));
       // not_allowed.push_back(person);
        return -1;

    }



    int RoomAllotmentEngine::allocate_room(int block_number, int room_number, Person const& p){
        
        //push_back only if room already not being allocated.
        auto match_room = [room_number](const Room& room){
            return room.get_number() == room_number;
        };
        if(auto i = std::ranges::find_if(this->alloted_rooms[block_number], match_room );
             i == this->alloted_rooms[block_number].end() ){
                this->alloted_rooms[block_number].push_back(room_number);
                this->Person_allotted_to_rooms[room_number] = p;
        }else{
            std::println("it should not come here, alloted room block_number already has the room nuber");
            assert(false);
            throw std::runtime_error("it should not come here, alloted room block_number already has the room");

        }
        return 0;
       
    }

    bool RoomAllotmentEngine::unallocate_room(int block_number, int room_number){
        auto match_room = [room_number](const Room& room){
            return room.get_number() == room_number;
        };
         // 2. Remove using a condition (Lambda)
        auto ret_if = std::ranges::remove_if(this->alloted_rooms[block_number], match_room);
        this->alloted_rooms[block_number].erase(ret_if.begin(), ret_if.end());
        this->Person_allotted_to_rooms.erase(room_number);
        return true;
    }



    bool RoomAllotmentEngine::assign_room(Person const& person, int room_number){
        if(Person_allotted_to_rooms.contains(room_number)){
            std::println("room {} already allocated in assign room ", room_number);
            //room number already alloted hence not required to allt further
            // if it same person
            if(Person_allotted_to_rooms[room_number].is_same(person)) {
                return false;
            }else{
                const auto err = std::format("room number {}, assign to {}", room_number, Person_allotted_to_rooms[room_number].get_name());
                throw std::runtime_error(err);
            }
        }
        //find the block for room
        const auto block = find_block_number(room_number);
        allocate_room(block, room_number, person);
        return true;


    }

     bool RoomAllotmentEngine::unassigned_room(int room_number){
        
         if(!Person_allotted_to_rooms.contains(room_number)){
            std::println("room {} not allocated ", room_number);
            return false;
         }
          //find the block for room
        const auto block = find_block_number(room_number);
        return unallocate_room(block, room_number);
       
     }
