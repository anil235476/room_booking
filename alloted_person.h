#pragma once
#include "person.h"
#include <format>

struct alloted_person : public Person{

    alloted_person() = default;
    alloted_person(Person const& p):Person{p}{}

    alloted_person(std::string name, int age, std::string conf, 
        int room_number, std::string comments, bool is_chowki ):Person{name, age, conf, std::string{},
        std::string{},"male"},room_number{room_number}, comments{comments}, is_chowki{is_chowki}{
        }
     alloted_person(std::string name, int age, std::string conf, std::string city,
        int room_number, std::string comments, bool is_chowki ):Person{name, age, conf, std::string{},
        city,"male"},room_number{room_number}, comments{comments}, is_chowki{is_chowki}{
        }
    std::string to_string() const{
        return  std::format("name = {}, age = {}, conf = {}, room = {}", 
                            this->get_name(), this->get_age(), this->get_conf_no(), this->room_no_str() );
    }
    std::string room_no_str() const{
        return is_room_alloted() > 0? std::to_string(room_number) :"";
    }

    bool is_room_alloted() const{
        return room_number > 0;
    }

    bool is_chowki_required() const{
        return is_chowki;
    }

    bool is_server() const{
        return this->get_conf_no().starts_with('S');
    }

    bool is_new() const{
        return this->get_conf_no().starts_with('N');
    }

    int room_number{-1};
    std::string comments;
    bool is_chowki{false};
};
