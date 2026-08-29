#include "room_block_helper.h"
#include <OpenXLSX.hpp>
#include "fast-cpp-csv/csv.h"
#include "rooms_csv_file_parser.h"
#include <ranges>
using namespace OpenXLSX;



std::map<int, std::vector<Room>> generate_block_wise_room(){

    const std::vector<room_block> rooms = parse_file();
     // Generate indices from 0 up to the size of the vector
    auto indices = std::views::iota(0u, rooms.size());
    const auto result = indices | std::views::transform([&rooms](size_t index){
        return std::make_pair(index+1, rooms[index].rooms);
    }) | std::ranges::to<std::map<int, std::vector<Room>>>();
    
    return result;
}





std::vector<Person> generate_total_person_impl(std::string const& path){
    XLDocument doc;
    doc.open(path);
    auto wks = doc.workbook().worksheet("Sheet1");
    const auto total_rows = wks.rowCount();
    std::vector<Person> total_students;
    for(int i = 3; i < total_rows + 1; i++){
        auto name = wks.cell(i, 1).value().get<std::string>();
        auto gender = wks.cell(i, 2).value().get<std::string>();
        auto age = wks.cell(i, 3).value().get<int>();
        auto city = wks.cell(i, 15).value().get<std::string>();
        auto state = wks.cell(i, 16).value().get<std::string>();
        auto conf_no = wks.cell(i, 21).value().get<std::string>();
       
       // std::cout<<name<<" "<<gender<<" "<<age<<" "<<city<<" "<<state<<" "<<conf_no<<'\n';
        Person p{name, age, conf_no, state, city, gender};
        total_students.push_back(p);
     }
    doc.close();
    return total_students;

}

std::vector<Person> generate_sample_persons(){

    std::vector<Person> total_students; 
    return total_students;

}


std::vector<Person> generate_total_person(std::string file_path){
    return generate_total_person_impl(file_path);
    
}
