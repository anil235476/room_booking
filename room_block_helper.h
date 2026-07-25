#pragma once

#include "person.h"
#include <ranges>

constexpr int total_room = 70;
constexpr int total_block = 7;
constexpr int rooms_each_block = 10;
//i will devide rooms in 7 block of 10 rooms each

std::map<int, std::vector<Room>> generate_block_wise_room(){
    std::vector<Room> rooms;
    for(int i = 1; i < total_room + 1; i++){
        rooms.push_back(i);
    }

    std::map<int, std::vector<Room>> result;
    auto start = rooms.begin();
    for(int block = 1; block < total_block + 1; block++){
        for(int col = 0; col < rooms_each_block; col++){
            result[block].push_back(*start);
            start++;
        }
    }
    return result;

}

std::vector<Person> generate_total_person(){
    std::vector<Person> total_students; 
    int age = 18;
    for(auto v : std::vector<std::string>{"anil", "vijay","nitin", "Ajay", "vikas", "shalender",
    "Murti  Devi", "Vikas  Kumar", "Vandna  Maheshwari", "Priya", "Ritesh  Poonia", "Palka  Jain",
    "Raj Kumar  Gautam", "Vijay Kumar  Teotia", "Manish  Singhal", "Himanshu  Arora", "Pawan  Goel", "Sachin  Kumar",
    "Minatimala  Pradhan", "Anuradha  Garg", "Gaurav  Kumar", "Anshul  Rani", "Taruna  Singhianiya",
    "Vasudha  Sharma", "Priya  Verma", "Ashok  Kumar", "Natwar  Singh", "Shikha  Saini", "Harshita  Bharti",
    "Manav  Tomar", "Dorilal  Dorilal", "Suveta  Joshia", "Shiv  Kumar", "Arup  Barua", "Rajan Kumar  Saxena",
    "Sarthak  Tyagi", "Sunita  Chandra", "Gaurav  Vikal", "Mohit  Kumar", "Mahesh  Kumar", "Mayank  Kumar",
    "Abhishek  Kumar", "Devasheesh  Chauhan", "Pradeep  Kumar", "Rahul  Singh", "Aayushi  Bhardwaj",
    "Sangeeta  Saini", "Sanjay  Singh", "Richa  Chaudhary", "Pankaj  Kumar", "Vijay  Kumar", "Unnati  Thapliyal",
    "Vivek  Saxena", "Samarjeet singh Chaudhry", "Premwati  Rathi", "Sunita  Devi", "Shagun  Singh Soam",
    "Rajat  Singh", "Bani  Singh", "Sunita  Singh", "Prabha  Maithili", "Manoj  Kumar","Deepak  Gupta"
    "Kapil  Dev", "Jaikar  Saini", "Adityaveer  Singh",  "Himanshu  Bharti", "Dev  Kumar", "Akanksha  Jaiswal",
    "Sonu  Singh", "Sachin  Gupta", "Brij Bahadur  Lal", "Anju  Bharti", "Shivani  Gupta", "Dal  Chand",   
    "Swami Adiyanand  Saraswati", "Anita  Tyagi", "Jitendra   Tyagi", "Jyoti  Jyoti", "Atul  Aggarwal",
    "Sanjay  Lal", "Suresh  Chandra", "Sarla  Chandra", "Chandrayan  Daharia", "Ritika  Negi", "Birbal  Singh",
    "Avneesh  Tyagi", "Pratibha  Bhat", "Anupama  Chaudhary", "Muneesh  Khurana",  "Binita  Dholakia",
    "Sajal  Gupta", "Mohinder  Singh", "Naman  Panwar", "Satish  Kumar", "Vikalp  Bhardwaj",  "Mahendrapal  Suresh",
    "Poorvi  Mouriya", "Km  Visheshta", "Satendra  Kumar", "Gaurav  Jain", "Vedanshi  Walia", "Sanjay  Goel",
    "Niklank  Jain", "Varun  Bhardwaj", "Rajan  Kumar", "Ravi  Kumar", "Chaman  Singh", "Sandeep  Kumar",
    "Sudha  Mouriya", "Tanu  Acharya", "Usha  Kaushal","Brijesh  Tokas",
    }){
        Person p{v, age+ 2};
        total_students.push_back(p);
        age += 2;
    }
    return total_students;
}
