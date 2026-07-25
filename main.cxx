#include "room_assignment_engine.h"
#include "room_block_helper.h"

int main(){
    std::cout<<"hello world from main\n";
    const auto rooms_block = generate_block_wise_room();
    const auto total_students =  generate_total_person();

    RoomAllotmentEngine engine{rooms_block, total_students};

    engine.print_alloted_rooms();
    std::cout<<"for each start\n";
    std::for_each(total_students.begin(), total_students.end(), [&engine](const auto& v){
        engine.assign_pre_allocated_room(v);
    });
    engine.print_alloted_rooms();
}