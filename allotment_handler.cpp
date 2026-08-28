#include "allotment_handler.h"
#include "fast-cpp-csv/csv.h"
#include <fstream>
#include <ranges>
#include <print>
#include <format>
#include <filesystem>
#include <chrono>

constexpr std::string allotment_file{"./allotment.csv"};
namespace fs = std::filesystem;

namespace util
{

    void test(){
         auto now = std::chrono::system_clock::now();
        std::string time_str = std::format("{:%Y-%m-%d-%H:%M}", now);
        std::println("{}", time_str);
        
    }
    bool is_old_allotment_records_exists()
    {
        //test();
        return std::filesystem::exists(allotment_file);
    }

    bool clean_old_allotment_records()
    {
        if (!is_old_allotment_records_exists())
        {
            return true;
        }
        // 1. Get current local time (C++20 zone support)
        auto now = std::chrono::system_clock::now();
        std::string time_str = std::format("{:%Y-%m-%d-%H:%M}", now);

        fs::path old_file = allotment_file;
        // 3. Construct the new path
        std::string new_filename = std::format("{}_{}{}",
                                               old_file.stem().string(),
                                               time_str,
                                               old_file.extension().string());
        fs::path new_path = old_file.parent_path() / new_filename;
        fs::rename(old_file, new_path);
        return true;
    }
} // namespace util

bool allotment_handler::flush_to_file(std::string const &path )
{
    std::ofstream file(path);
    if (!file.is_open())
    {
        return false;
    }
    for (auto const &[room_number, person] : block_wise_alloted_persons)
    {
        file << room_number << "," << person.get_name() << "," << person.get_age() << "," << person.get_conf_no() << "," << person.is_chowki_required() << "," << person.comments << std::endl;
    }
    file.close();
    return true;
}

allotment_handler::allotment_handler(std::string const &path)
{
    try
    {
        io::CSVReader<6> in(path);
        int room_number;
        std::string name;
        int age;
        std::string conf_no;
        int is_chowki_required;
        std::string comments;

        while (in.read_row(room_number, name, age, conf_no, is_chowki_required, comments))
        {
            block_wise_alloted_persons[room_number] = alloted_person{name, age, conf_no, room_number, comments, static_cast<bool>(is_chowki_required)};
        }
    }
    catch (const io::error::can_not_open_file &e)
    {
        std::println("file not found for allotment people - {}", path);
    }
}

allotment_handler::allotment_handler() : allotment_handler{allotment_file} {}

bool allotment_handler::unallot_room(alloted_person const &p)
{

    const auto removed_item = this->block_wise_alloted_persons.erase(p.room_number);
    const auto success = removed_item > 0;
    if (success)
    {
        flush_to_file(allotment_file);
    }
    return success;
}

bool allotment_handler::allot_room(alloted_person const &p)
{
    bool iRet = true;
    if (this->block_wise_alloted_persons.contains(p.room_number))
    {
        if (!block_wise_alloted_persons[p.room_number].is_same(p))
        {
            const auto err = std::format("room is already allocated with different person {}", block_wise_alloted_persons[p.room_number].to_string());
            throw std::runtime_error(err);
        }
        iRet = false;
    }
    const auto room_number = p.room_number;
    this->block_wise_alloted_persons[room_number] = p;
    flush_to_file(allotment_file);
    return iRet;
}

const std::map<int, alloted_person> &allotment_handler::get_alloted_persons() const
{
    return block_wise_alloted_persons;
}

alloted_person allotment_handler::find_person_in_alloted(Person const &p) const
{
    for (const auto &[key, v] : this->block_wise_alloted_persons)
    {
        if (v.is_same(p))
        {
            return v;
        }
    }
    return p;
}

std::vector<alloted_person> allotment_handler::updated_with_alloted_person(std::vector<Person> range)
{
    std::println(" person print alloted person ");
    for (const auto &[key, v] : block_wise_alloted_persons)
    {
        const auto str = v.to_string();
        std::println("{}", str);
    }
    std::vector<alloted_person> iRet = range | std::views::transform([this](Person const &v)
                                                                     { return this->find_person_in_alloted(v); }) |
                                       std::ranges::to<std::vector<alloted_person>>();

    return iRet;
}
