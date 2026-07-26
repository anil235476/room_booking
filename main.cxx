#include "room_assignment_engine.h"
#include "room_block_helper.h"
#include "room_assignment_printer.h"


#include <ranges>

void test_range(){
    std::vector<int> v{1,2,3,4,5,6,7,8,9};
    for(auto a : std::views::take(v,3)){
        std::cout<<a<<'\n';
    }
}

int main(){
    std::cout<<"hello world from main\n";
    test_range();
    return 0;
    const auto rooms_block = generate_block_wise_room();
    const auto total_students =  generate_total_person();

    RoomAllotmentEngine engine{rooms_block, total_students};
    room_assignment_printer::print_preallocated_rooms(engine);
   // return 0;
    room_assignment_printer::print_alloted_rooms(engine);
    std::cout<<"for each start\n";
    std::for_each(total_students.begin(), total_students.end(), [&engine](const auto& v){
        engine.assign_pre_allocated_room(v);
    });
    room_assignment_printer::print_alloted_rooms(engine);
}