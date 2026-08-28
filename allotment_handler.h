#pragma once
#include "alloted_person.h"

namespace util{
    bool is_old_allotment_records_exists();
    bool clean_old_allotment_records();
}


class allotment_handler{
   
private:
    std::map<int, alloted_person> block_wise_alloted_persons;

bool flush_to_file(std::string const& path);
    
public:
    allotment_handler(std::string const &path);

    allotment_handler();

    bool unallot_room(alloted_person const& p);

    bool allot_room(alloted_person const& p);
    

    const std::map<int, alloted_person>& get_alloted_persons() const;
    alloted_person find_person_in_alloted(Person const& p) const;
    std::vector<alloted_person> updated_with_alloted_person(std::vector<Person> range );

};