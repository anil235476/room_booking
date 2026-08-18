#pragma once
#include "fast-cpp-csv/csv.h"
#include "alloted_person.h"
#include <fstream>

 constexpr std::string file_path = "./allotment.csv";

class allotment_handler{
   
private:
    std::map<int, alloted_person> block_wise_alloted_persons;

bool flush_to_file(std::string const& path = file_path){
        std::ofstream file(path);
        if(!file.is_open()){
            return false;
        }
        for(auto const& [room_number, person] : block_wise_alloted_persons){
            file<<room_number<<","<<person.get_name()<<","<<person.get_conf_no()<<","<<person.is_chowki_required<<","<<person.comments<<std::endl;
        }
        file.close();
        return true;
    }



    
public:

    allotment_handler(std::string const& path){

            io::CSVReader<5> in(path);
            int room_number;
            std::string name;
            std::string conf_no;
            int is_chowki_required;
            std::string comments;

            while(in.read_row(room_number, name, conf_no,is_chowki_required, comments )) {
                block_wise_alloted_persons[room_number] = alloted_person{name, conf_no, room_number, comments, static_cast<bool>(is_chowki_required)};
            }

    }

    allotment_handler():allotment_handler{file_path}{}

    bool allot_room(alloted_person const& p){
        const auto room_number = p.room_number;
        this->block_wise_alloted_persons[room_number] = p;
        flush_to_file();
        return true;
    }
    bool allot_room(Person const& p, int room_number, std::string comments, bool is_chowki_required){
        alloted_person ap{p};
        ap.comments = comments;
        ap.is_chowki_required = is_chowki_required;
        this->block_wise_alloted_persons[room_number] = ap;
        return true;
    }

    const std::map<int, alloted_person>& get_alloted_persons() const{
        return block_wise_alloted_persons;
    }

};