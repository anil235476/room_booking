#pragma once
#include "person.h"

struct alloted_person : public Person{

    alloted_person() = default;
    alloted_person(Person const& p):Person{p}{}

    alloted_person(std::string name, std::string conf, 
        int room_number, std::string comments, bool is_chowki ):Person{name, int{}, conf, std::string{},
        std::string{},"male"},room_number{room_number}, comments{comments}, is_chowki_required{is_chowki}{

        }

    int room_number{-1};
    std::string comments;
    bool is_chowki_required{false};
};
