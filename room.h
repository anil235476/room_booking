#pragma once

#include "utility.h"

struct Room{
    int number{-1};
    utility::Category category{utility::Category::student};//this is handle, not allowing any room
public:
    Room(int n):number{n}{}
    int get_number() const{
        return this->number;
    }
};

struct room_block{
    std::string block;
    std::vector<Room> rooms;
};