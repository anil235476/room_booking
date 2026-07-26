#pragma once
#include <vector>
#include <map>
#include "person.h"

namespace utility
{
    std::vector<int> get_lower_blocks(int block, int first_block)
    {
        std::vector<int> result;
        while (block > first_block)
        {
            block--;
            result.push_back(block);
        }
        return result;
    }

    std::vector<int> get_higher_blocks(int block, int last_block)
    {

        std::vector<int> result;
        if (block < last_block)
        {
            block++;
            result.push_back(block);
        }
        return result;
    }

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

    bool is_age_lies_in_first_half_in_sorted_array(std::vector<Person> const &arr, Person const &p)
    {
        const auto first_half = arr.size() / 2;
        int i = 0;
        for (; i < arr.size() && arr[i].get_age() > p.get_age(); i++)
        {
        }

        return i <= first_half;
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

    void sort_as_per_age(std::vector<Person> &persons)
    {
        std::sort(persons.begin(), persons.end(), [](auto first, auto second)
                  { return first.get_age() < second.get_age(); });
    }
}
