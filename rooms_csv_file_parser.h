#pragma once
#include <string>
#include <vector>
#include "room.h"
#include <fstream>


std::vector<room_block> parse_file(std::string path = "./rooms.csv");
std::vector<Room> room_config_parser(std::string path="./rooms-config.csv");

template <std::ranges::input_range R>
bool flush_to_file(R&& r,  std::string path="./rooms-config.csv"){
     std::ofstream file(path);
    if (!file.is_open())
    {
        return false;
    }
  
     file << "room_no" << "," << "is_blocked" << "," << "is_indian_toilet" << "," <<  "is_server" <<std::endl;
    for (Room const &room : r)
    {
        file << room.get_number() << "," << room.is_blocked_for_booking() << "," << room.is_indian_toilet() << "," <<  room.is_server_room() << std::endl;
    }
    file.close();
    return true;
   
}