#pragma once
#include <string>
#include <vector>
#include <map>
#include <iostream>
#include <utility>
#include "utility.h"

enum class Category{
    student, sevak, special, special_support, not_allowed, pre_allocated
};

enum class Gender{
    male, female
};


class Person{
    int age{};
    std::string conf_no{};
    std::string name;
    int total_course{};
    std::string state;
    std::string city;
    Category cateogry{Category::student};
    Gender gender{Gender::male};

    private:
   

    static Gender get_gender(std::string gender){
        gender = utility::to_lower(gender);
        if(gender == "male") 
            return Gender::male;
        else if(gender == "female") 
            return Gender::female;
        else 
            throw std::invalid_argument("Invalid gender string");
    };
    public:
    Person(std::string const name, int const age):name{name},age{age}{}
    Person(std::string const name, int const age, std::string const conf_no, 
    std::string state, std::string city, std::string gender):name{name},age{age},conf_no{conf_no},
    state{state},city{city},gender{get_gender(gender)}{}
    std::string get_name() const{
        return this->name;
    }

    std::string get_conf_no() const{
        return this->conf_no;
    }

    std::string get_state() const{
        return this->state;
    }

    std::string get_city() const{
        return this->city;
    }

    bool is_male() const{
        return this->gender == Gender::male;
    }

    int get_age() const{
        return this->age;
    }

    bool is_same(Person const& other) const{
        return other.age == this->age 
               && other.name == this->name
               && other.conf_no == this->conf_no; 
    }

};

class Room{
    int number{-1};
    Category category{Category::student};//this is handle, not allowing any room
public:
    Room(int n):number{n}{}
    int get_number() const{
        return this->number;
    }
};