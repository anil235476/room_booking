#include "rooms_csv_file_parser.h"
#include "fast-cpp-csv/csv.h"
#include <iostream>
#include <fstream>
#include <ranges>


std::vector<room_block> parse_file(std::string path){
     std::ifstream in(path);
     if (!in) { 
        throw std::runtime_error("room parser file not being opened");
     }

    std::string line;
    std::vector<room_block> blocks_to_return;
    while (std::getline(in, line)) {
        // handle Windows CRLF
        if (!line.empty() && line.back() == '\r') 
            line.pop_back();

        std::vector<std::string> fields;
        for (auto subrange : std::views::split(line, ',')) {
            // build std::string from the subrange of chars
            fields.emplace_back(subrange.begin(), subrange.end());
        }

        if(fields.size() > 1){
            room_block block{};
            block.block = fields[0];
            block.rooms =  fields | std::views::drop(1) | std::views::transform([](std::string v){
                return Room{std::stoi(v)};
            }) | std::ranges::to<std::vector>();
            blocks_to_return.push_back(block);
        }
        
       
        // optionally print fields
        // for (size_t i=0;i<fields.size();++i) std::cout << i << ":" << fields[i] << '\n';
    }
    return blocks_to_return;
}

std::vector<Room> room_config_parser(std::string path){
    io::CSVReader<4> in(path);
  in.read_header(io::ignore_extra_column, "room_no", "is_blocked", "is_indian_toilet", "is_server");
  int room_number; 
  int is_blocked; 
  int indian_toilet; 
  int is_server;
  std::vector<Room> rooms_config;
  while(in.read_row(room_number, is_blocked, indian_toilet,is_server)){
    
    rooms_config.push_back(Room{room_number, static_cast<booking_category>(is_server), indian_toilet == 1, is_blocked == 1});
  }
  return rooms_config;
}
