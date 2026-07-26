#include "utility.h"
#include <algorithm>
namespace utility{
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
        while (block < last_block)
        {
            block++;
            result.push_back(block);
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

   
    void sort_as_per_age(std::vector<Person> &persons)
    {
        std::sort(persons.begin(), persons.end(), [](auto first, auto second)
                  { return first.get_age() < second.get_age(); });
    }

   
}