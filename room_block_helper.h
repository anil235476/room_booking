#pragma once

#include "person.h"
#include "room.h"


std::map<int, std::vector<Room>> generate_block_wise_room();


std::vector<Person> generate_total_person(std::string file_path = "./sudha.xlsx");


