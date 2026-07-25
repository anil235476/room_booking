#pragma once
#include <string>
#include <vector>
#include <map>
#include <iostream>
#include <utility>

enum class Category{
    student, sevak, special, special_support, not_allowed, pre_allocated
};

class Person{
    int age{};
    int conf_no{};
    std::string name;
    int total_course{};
    std::string state;
    std::string city;
    Category cateogry{Category::student};
    public:
    Person(std::string const name, int const age):name{name},age{age}{}
    std::string get_name() const{
        return this->name;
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