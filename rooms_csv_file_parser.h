#pragma once
#include <string>
#include <vector>
#include "room.h"


std::vector<room_block> parse_file(std::string path = "./rooms.csv");