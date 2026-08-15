#pragma once
#include <vector>
#include <map>
//#include "person.h"

namespace utility
{
    std::vector<int> get_lower_blocks(int block, int first_block);

    std::vector<int> get_higher_blocks(int block, int last_block);
    std::string to_lower(std::string const& str);

    template <class K, class V>
    std::vector<int> get_nearby_block(int block, std::map<K, V> const &block_wise_rooms)
    {

        const int first_block = block_wise_rooms.cbegin()->first;
        const int last_block = block_wise_rooms.crbegin()->first;
        const auto first_half_blocks = get_lower_blocks(block, first_block);
        const auto second_half_blocks = get_higher_blocks(block, last_block);

        auto first_half_iter = first_half_blocks.begin();
        auto second_half_iter = second_half_blocks.begin();
        std::vector<int> result;
        result.push_back(block);
        while (first_half_iter != first_half_blocks.end() && second_half_iter != second_half_blocks.end())
        {
            result.push_back(*second_half_iter);
            result.push_back(*first_half_iter);
            first_half_iter++;
            second_half_iter++;
        }

        while (first_half_iter != first_half_blocks.end())
        {
            result.push_back(*first_half_iter);
            first_half_iter++;
        }
        while (second_half_iter != second_half_blocks.end())
        {
            result.push_back(*second_half_iter);
            second_half_iter++;
        }

        return result;
    }


    // total count of values size in the map, from first to last key.
    template <class T>
    int total_values(std::map<int, T> arr, int first, int last)
    {
        auto start = arr.begin();
        last = last - first;
        while (first > 0)
        {
            start++;
            first--;
        }

        int total_size = 0;

        while (last > 0)
        {

            total_size = total_size + start->second.size();
            last--;
            start++;
        }
        return total_size;
    }

    // void sort_as_per_age(std::vector<Person> &persons);
    

    template <class T>
    bool not_for_block(int age, T iter)
    {
        // if first age is greater than first and last room age, then person not belong to this block
        return iter->second.front().get_age() > age;
    }

    // returns the block number, in which the person should be accomodated as per his age.
    // algorithm: find the block number where expected age is less than or equal.
    // starting form the reverse iterator
    template <class T>
    int get_block_number_to_allocate_for_person_age(T first_iter, T end, int age)
    {
        T moving_iter = first_iter;
        while (moving_iter != end && not_for_block(age, moving_iter))
        {
            moving_iter++;
        }
        if (moving_iter == end)
        {
            // this condition should never occur
            std::string msg = "block not found for person age - " + std::to_string(age);
            throw std::runtime_error("block not found for person age");

            return -1;
        }
        return moving_iter->first;
    }

    // template<class Iter, class MapIter>
    // MapIter pre_allocate_blocks(Iter start, MapIter room_blck, int block_count, int rooms_to_fill,
    // std::map<int, std::vector<Person>>& block_to_preallocate){
    //     int total_pre_allocated = 0;
    //     for(int i =0; i < block_count; i++){
    //         const auto copy_size = std::min( static_cast<int>(rooms_to_fill - total_pre_allocated),
    //                      static_cast<int>(room_blck->second.size()));
    //         block_to_preallocate[room_blck->first].append_range(
    //                 std::ranges::subrange(start, start + copy_size)
    //         );
    //         start = start + copy_size;
    //         total_pre_allocated = total_pre_allocated + copy_size;
    //         room_blck++;
    //     }
    //     return room_blck;

    // }
}
