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



    std::string to_lower(std::string const& str){
        std::string result;
        for(auto c : str){
            result.push_back(std::tolower(c));
        }
        return result;
    }
   
}