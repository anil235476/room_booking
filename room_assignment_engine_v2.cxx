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
#include <span> 

//TODO need to handle for server allotment case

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
        this->pre_allocate_rooms(booked_persons);
               
    }

    void RoomAllotmentEngine::reset(){
        std::println("in reset , allowed age {}, not_allowed_age {}, person alloted to room {}, alloted_rooms {}",
        allowed_age.empty(), not_allowed.empty(), Person_allotted_to_rooms.empty(), alloted_rooms.empty());

        allowed_age.clear();
        not_allowed.clear();
        Person_allotted_to_rooms.clear();
        alloted_rooms.clear();
    }

    bool RoomAllotmentEngine::allow_room_booking(int number, bool allow){
        auto room_views = this->block_wise_rooms | std::views::values | std::views::join;
        if(auto iter = std::ranges::find_if(room_views, [number](const auto& r){
            return r.get_number() == number;
        }); iter != room_views.end()){
            iter->allow_booking(allow);
            return true;
        }

        return false;
    }

     bool RoomAllotmentEngine::is_room_booking_allowed(int room_number) const{
        auto room_views = this->block_wise_rooms | std::views::values | std::views::join;
         if(auto iter = std::ranges::find_if(room_views, [room_number](const Room& r){
            return r.get_number() == room_number;
        }); iter != room_views.end()){
            return !iter->is_blocked_for_booking();
         }
        
        throw std::runtime_error{std::format("room number is not allowed {}", room_number)};
     }

    bool RoomAllotmentEngine::pre_allocate_rooms(std::vector<Person> booked_persons)
    {
        std::ranges::sort(booked_persons, std::less<>{},
                          [](auto const &p)
                          { return p.get_age(); });

        const auto total_booking = booked_persons.size();


        auto block_rooms_count_arr = this->allowed_block_wise_rooms | std::views::values 
                   |std::views::transform([](const auto &v){ return v.size(); });

        const auto total_rooms = std::accumulate(block_rooms_count_arr.begin(), block_rooms_count_arr.end(), 0);
        std::println("total rooms {0}", total_rooms);
        std::println("total booking last age {0}, size = {1}", booked_persons.crbegin()->get_age(), booked_persons.size());
        //assert(total_rooms == 70); // FIXME : remove it
        this->reset();
        if (total_booking >= total_rooms)
        {
            const float each_room_person = (float)total_booking / (float)total_rooms;
            std::println("each room person {0}", each_room_person);
            int running_totol_rooms = 0;
            for (const auto i : block_rooms_count_arr)
            {
                running_totol_rooms += i;
                float index = (float)running_totol_rooms * each_room_person;
                std::println("index = {0}", (int)index);
                this->allowed_age.push_back(booked_persons[index - 1].get_age());
            }

            { // FIXME: it is test remove it soon
                std::println("allowed ages {0}, total room = {1}", this->allowed_age, running_totol_rooms);
                const int total_block = this->allowed_block_wise_rooms.size();
                assert(this->allowed_age[total_block - 1] == booked_persons.crbegin()->get_age());
            }
        }
        else
        {
            // FIXME: handle when rooms booking is less than rooms count
            const auto extra_rooms_count = total_rooms - total_booking;
            int running_totol_rooms = 0;
            for (const auto i : block_rooms_count_arr)
            {
                running_totol_rooms += i;
                if (running_totol_rooms < extra_rooms_count)
                {
                    this->allowed_age.push_back(0);
                }
                else
                {
                    this->allowed_age.push_back(booked_persons[running_totol_rooms - extra_rooms_count - 1].get_age());
                }
            }
            std::println("allowed ages {0}, total room = {1}", this->allowed_age, running_totol_rooms);
        }
        return true;
    }

    int unblocked_room_count(std::span<const Room> rooms){
        return std::ranges::count_if(rooms, [](const auto& r){
            return !r.is_blocked_for_booking();
        });
    }

    
    std::vector<Room> filter_not_alloted(std::vector<Room> to_be_alloted, 
        std::vector<Room> alloted){
            std::ranges::sort(to_be_alloted, std::less<>{}, [](const Room& r){
                return r.get_number();
            });

            std::ranges::sort(alloted, std::less<>{}, [](const Room& r){
                return r.get_number();
            });
            std::vector<Room> iRet;
            int first_range = 0;
            int second_range = 0;
            const int first_range_last = to_be_alloted.size();
            const int second_range_last = alloted.size();
            while(first_range < first_range_last){
                while(second_range< second_range_last && 
                    to_be_alloted[first_range] == alloted[second_range]){
                    first_range++;
                    second_range++;
                }
                if(first_range < first_range_last){
                    iRet.push_back(to_be_alloted[first_range]);
                    first_range++;
                }
                
            }

            return iRet;

        }


    //FIXME: this also  takes block and room number, block number is ignored.
    //but it is useful info for further processing.
    std::vector<Room> RoomAllotmentEngine::get_pre_allocated_room(Person const& person) const{
        const auto blocks = this->find_expected_blocks(person);
        std::println("expected blocks in pre_allocated {0}", blocks);
        auto first = blocks.begin();
        auto last = blocks.end();
        std::vector<Room> rooms;
        while(first != last){
                std::vector<Room> alloted_rooms;
                if(auto alloted_block =  this->alloted_rooms.find(*first); 
                    alloted_block != this->alloted_rooms.end()){
                        alloted_rooms = alloted_block->second;
                }
                
                if(alloted_rooms.size() < this->allowed_block_wise_rooms.at(*first).size()){
                    //get the rooms which are not alloted
                  auto available_rooms =   filter_not_alloted( 
                    this->allowed_block_wise_rooms.at(*first), alloted_rooms);
                  rooms.append_range(available_rooms);
                }
                
                // if(unblocked_room_count(this->allowed_block_wise_rooms.at(*first)) > alloted_room_index){
                //     //FIXME review this, above and next call seems to be dupliction of same info
                //     return next_possible_room_number(this->allowed_block_wise_rooms.at(*first), alloted_room_index);
                // }
                first++;
        }
        
        // throw std::runtime_error("person not allowed - name = " + person.get_name() + ", age = " + std::to_string(person.get_age()));
       // not_allowed.push_back(person);
        return rooms;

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

     bool RoomAllotmentEngine::process_after_blocking_config_room()
     {
         // make allowed_block_room
         allowed_block_wise_rooms.clear();
         for (const auto &[k, v] : this->block_wise_rooms)
         {
             allowed_block_wise_rooms[k] = v | std::views::filter([](const Room &r)
                                                                  { return !r.is_blocked_for_booking(); }) |
                                           std::ranges::to<std::vector<Room>>();
         }
         return true;
     }

   

     std::vector<Room> RoomAllotmentEngine::get_blocked_room() const{
         auto room_views = this->block_wise_rooms | std::views::values | std::views::join;
         return room_views | std::views::filter([](const Room& r){
            return r.is_blocked_for_booking();
         }) | std::ranges::to<std::vector<Room>>();
     }

     const Room& RoomAllotmentEngine::get_room(int room_number, int block) const{
        try{
            if( auto iter = std::ranges::find_if(this->block_wise_rooms.at(block), 
                    [room_number](const auto& r){ return r.get_number() == room_number;}); 
                        iter != this->block_wise_rooms.at(block).end()){
                            return *iter;
                        }
        }
        catch(std::exception& ex){
            std::println("exception thrown for room - {},  block - {}, what = {}", 
                 room_number, block, ex.what());
        }
       
        throw std::runtime_error{" no room fdond"};

     }

     const std::map<int, std::vector<Room>>& RoomAllotmentEngine::get_block_wise_room() const{
        return this->block_wise_rooms;
     }


