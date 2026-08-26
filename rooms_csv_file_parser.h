#pragma once
#include <string>
#include <vector>
#include "room.h"


std::vector<room_block> parse_file(std::string path = "./rooms.csv");
std::vector<Room> room_config_parser(std::string path="./rooms-config.csv");