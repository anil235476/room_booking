#pragma once

#include "utility.h"
#include <format>

enum class booking_category{
    student=0,
    server
};

struct Room{
private:
    int number{-1};
    booking_category category{booking_category::student};//this is handle, not allowing any room
    bool indian_toilet{false};
    bool is_blocked{false};
    


public:
    Room(int n, const booking_category category , const bool indian_toilet, bool is_blocked)
    :number{n},category{category}, indian_toilet{indian_toilet},is_blocked{is_blocked}{}

    Room(int n, const booking_category category , const bool indian_toilet)
    :number{n},category{category}, indian_toilet{indian_toilet}{}

    Room(int n):Room{n, booking_category::student, false}{}

    Room(int n, const booking_category category)
        :Room{n,  category, false}{}

    Room(int n, const bool indian_toilet):Room{n,  booking_category::student, indian_toilet}{}

    Room& operator=(const Room& other){
        this->number = other.number;
        this->category = other.category;
        this->indian_toilet = other.indian_toilet;
        this->is_blocked = other.is_blocked;
        return *this;
    }

    bool operator==(const Room& other) const{
        return get_number() == other.get_number();
    }

    int get_number() const{
        return this->number;
    }

   

    const bool is_blocked_for_booking() const{
        return is_blocked;
    }

    void  allow_booking(bool allow){
        is_blocked  = !allow;
    }

    void make_server_room(bool is_server){
        category = is_server?booking_category::server:booking_category::student;
    }

    bool is_server_room() const{
        return category == booking_category::server;
    }

    void config_indian_toilet( bool is_indian=true){
        this->indian_toilet = is_indian;
    }

     const bool is_indian_toilet() const{
        return indian_toilet;
    }

    std::string to_string() const{
        return std::format("no - {}, category - {}, indian {}, isbolcked {}", this->number, static_cast<int>(this->category), this->is_blocked, this->is_blocked);
    }
};

struct room_block{
    std::string block;
    std::vector<Room> rooms;
};