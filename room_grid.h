#pragma once
#include <wx/wx.h>
#include <wx/grid.h>
#include <map>
#include "room.h"
#include <string>
#include <ranges>
#include <wx/choicdlg.h>
#include "room_assignment_engine.h"
#include <wx/settings.h>
#include "rooms_csv_file_parser.h"
#include "room_config_dialog.h"

// Data structure representing an individual room unit
struct RoomUnit {
    std::string roomNumber;
    wxString occupantName;
    wxButton* buttonControl; // Pointer to the widget representing this room visually
};

// Data structure representing a variable block/row containing a distinct subset of rooms
struct RowBlock {
    wxString blockLabel;
    std::vector<RoomUnit> rooms;
}; 


RoomUnit convert_to_room_unit(Room const& v){
    RoomUnit r;
    r.roomNumber = std::to_string(v.get_number());
    return r;
}

RowBlock convert_to_row(const room_block& v){
    RowBlock r;
    r.blockLabel = v.block;
    r.rooms = v.rooms | std::views::transform(convert_to_room_unit) | std::ranges::to<std::vector>();
    return r;
}

std::vector<RowBlock> convert_to(const std::vector<room_block>& v){
    return  v | std::views::transform(convert_to_row) | std::ranges::to<std::vector>();
}

auto find_block_index(int const room_number, std::vector<RowBlock> const& data){
    // for (auto const [index, bock] : std::views::enumerate(data)){
    for (auto [index, bock] : std::views::zip(std::views::iota(0), data)) {
      
        const int highest_room_number = std::stoi(bock.rooms.back().roomNumber);
        if(room_number <= highest_room_number){
            return index;
        }
     }

     throw std::runtime_error(std::format("room number given out of range {0}", room_number));
}

auto find_room_index(int const room_number, std::vector<RoomUnit> const& rooms ){
    for (auto [index, room] : std::views::zip(std::views::iota(0), rooms)) {
      
        const int highest_room_number = std::stoi(room.roomNumber);
        if(room_number == highest_room_number){
            return index;
        }
     }
     throw std::runtime_error(std::format("room number given out of range {0} for room index", room_number));
}

struct blocking_processor{
    std::shared_ptr<RoomAllotmentEngine> m_roomAllotmentEngine;
    bool started{false};
    std::vector<Room> rooms;

    blocking_processor(std::shared_ptr<RoomAllotmentEngine> roomAllotmentEngine)
    :m_roomAllotmentEngine{roomAllotmentEngine}{
        const auto& rooms_block = m_roomAllotmentEngine->get_block_wise_room();
        rooms =  rooms_block | std::views::values | std::views::join |
            std::ranges::to<std::vector<Room>>();
    }

    bool start(){
        assert(!started);
        started = true;
        return true;
    }

    const Room& get_room(int room_number) const{
        assert(rooms[room_number-1].get_number() == room_number);
        return rooms[room_number-1];
    }

    bool set_room(const Room& v){
        auto& r = rooms[v.get_number() -1];
        assert(r.get_number() == v.get_number());
        r = v;
        return true;
    }

    bool allow_room_booking(int number, bool allow){
        auto& r = rooms[number-1];
        assert(r.get_number() == number);
        r.allow_booking(allow);
        return true;
    }

    void done(){
        auto blocked_for_booking = rooms | std::views::filter([](const Room& r){
            return r.is_blocked_for_booking() || r.is_indian_toilet() || r.is_server_room();
        });
        flush_to_file(blocked_for_booking);
        started = false;
        //rooms.clear();

    }

    bool is_room_booking_allowed( int room_number) const{
         auto& r = rooms[room_number-1];
        assert(r.get_number() == room_number);
        return  !r.is_blocked_for_booking();
    }

};

class room_grid{

    private:
        std::vector<RowBlock> m_buildingData;
           // Map tracking which room data index belongs to which Button window ID
            // Key: Button ID, Value: std::pair<Row Index, Room Index>
        std::map<int, std::pair<size_t, size_t>> m_idToCoordinatesMap;
         std::shared_ptr<RoomAllotmentEngine> m_roomAllotmentEngine;
         wxButton* config_button;
        blocking_processor m_blocking_processor;
        wxWindow* parent;
      
        std::string get_button_label(const RoomUnit& room_view, const Room& obj) const{
            std::string label = room_view.roomNumber;
            if(obj.is_indian_toilet()){
                label = std::format("{}-{}", label, "(I)");
            }
            if( obj.is_blocked_for_booking()){
                label = std::format("{}\n{}", label, "Blocked");
            }
            if(obj.is_server_room()){
                label = std::format("{}\n{}", label, "Server");
            }
            
            return label;
        }

        wxColor get_button_color(const RoomUnit& room_view, const Room& obj){

            wxColor color = wxSystemSettings::GetColour(wxSYS_COLOUR_BTNFACE);
            if( obj.is_blocked_for_booking()){
                color = *wxRED;
            }else if(obj.is_server_room()){
                color = *wxLIGHT_GREY;
            }
            return color;
        }

        void set_ui(RoomUnit& room_view, const Room& obj){
            const auto label = get_button_label(room_view, obj);
            room_view.buttonControl->SetLabel(label);
            
            const auto color = get_button_color(room_view, obj);
            room_view.buttonControl->SetBackgroundColour(color);
           
        }
    public:
        room_grid(wxWindow* parent, const std::vector<room_block>& rooms_block,
        std::shared_ptr<RoomAllotmentEngine> m_roomAllotmentEngine)
        :m_buildingData{convert_to(rooms_block)},m_roomAllotmentEngine{m_roomAllotmentEngine},
        m_blocking_processor{m_roomAllotmentEngine}, parent{parent}
        {
            wxBoxSizer* mainSizer = new wxBoxSizer(wxVERTICAL);
             // Header Description Text

        config_button = new wxButton(parent, wxID_ANY, "configure");
        mainSizer->Add( config_button, 0, wxALL, 10);

        config_button->Bind(wxEVT_BUTTON, [this](auto const &event)
                            {
                                if (this->config_button->GetLabel() == "configure")
                                {
                                    this->config_button->SetLabel("Save");
                                    this->m_blocking_processor.start();
                                }

                                else
                                {
                                    this->config_button->SetLabel("configure");
                                    this->m_blocking_processor.done();
                                    wxMessageDialog dlg (nullptr, "Restart Application to apply configuration correctly", 
                                                "", wxOK|wxCENTRE);
                                    dlg.ShowModal();
                                    exit(0);

                                }
                            });

        // Base ID tracker for generating unique window hooks dynamically
        int currentButtonId = 10000;

        // 2. Build the UI layout by nesting horizontal row sizers within the root vertical container
        for (size_t blockIdx = 0; blockIdx < m_buildingData.size(); ++blockIdx) {
            auto& currentBlock = m_buildingData[blockIdx];

            // Create a dedicated vertical section wrapper for each row block to contain its label and its rooms
            wxBoxSizer* sectionSizer = new wxBoxSizer(wxHORIZONTAL);

            // Add the row/block identification label text
            wxStaticText* blockLabel = new wxStaticText(parent, wxID_ANY, currentBlock.blockLabel);
            wxFont labelFont = blockLabel->GetFont();
            labelFont.SetWeight(wxFONTWEIGHT_BOLD);
            blockLabel->SetFont(labelFont);
            sectionSizer->Add(blockLabel, 0, wxTOP | wxBOTTOM, 5);

            // Create the horizontal container row line which will hold the room objects side-by-side
            wxBoxSizer* rowRoomsSizer = new wxBoxSizer(wxHORIZONTAL);

            for (size_t roomIdx = 0; roomIdx < currentBlock.rooms.size(); ++roomIdx) {
                auto& currentRoom = currentBlock.rooms[roomIdx];
               
                const auto& room_object =  m_roomAllotmentEngine->get_room(
                     std::stoi(currentRoom.roomNumber) , blockIdx + 1);
          
                currentRoom.buttonControl = new wxButton(parent, currentButtonId, currentRoom.roomNumber, 
                                                         wxDefaultPosition, wxSize(100, 55), wxBU_EXACTFIT);
        
               set_ui(currentRoom, room_object);

                // Register tracking entries into our indexing lookup table
                m_idToCoordinatesMap[currentButtonId] = std::make_pair(blockIdx, roomIdx);

                //Bind click event handler specifically to this generated room ID
                parent->Bind(wxEVT_BUTTON, &room_grid::OnRoomClicked, this, currentButtonId);

                // Add room block button into row line with a right margin gap
                rowRoomsSizer->Add(currentRoom.buttonControl, 0, wxRIGHT, 8);
                
                currentButtonId++;
            }

            // Nest the room row line beneath its structural block label text
            sectionSizer->Add(rowRoomsSizer, 0, wxEXPAND | wxLEFT, 10);

            // Add the finalized horizontal row block layer setup straight down into the main UI stack frame
            mainSizer->Add(sectionSizer, 0, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, 12);
        }

            parent->SetSizerAndFit(mainSizer);
        }

    bool assign_room(int const room_number, std::string const name, bool to_remove=false){
        const auto index = find_block_index(room_number, this->m_buildingData);
        const auto roomIdx = find_room_index(room_number, this->m_buildingData[index].rooms);
         auto& targetRoom = m_buildingData[index].rooms[roomIdx];
        if(to_remove){
            set_ui(targetRoom, m_blocking_processor.get_room(room_number));
             return true;
        }
        targetRoom.occupantName = name;
        targetRoom.buttonControl->SetLabel(wxString::Format("%s\n%s", targetRoom.roomNumber, targetRoom.occupantName));
        targetRoom.buttonControl->SetBackgroundColour(*wxBLACK); //fixme: set font color black
        return true;
    }

    private:

    // Triggers when any dynamic room element button gets clicked
    void OnRoomClicked(wxCommandEvent& event) {

        if(config_button->GetLabel() == "configure"){

            wxMessageDialog dlg (nullptr, "Enable Configuration Mode", 
                 "", wxOK|wxCENTRE);
            dlg.ShowModal();

            //event.skip();

            return ;
        }
        int triggeredId = event.GetId();

        // Cross-reference lookup coordinates to extract data context records seamlessly
        auto trackingLookup = m_idToCoordinatesMap.find(triggeredId);
        if (trackingLookup != m_idToCoordinatesMap.end())
        {
            size_t rowIdx = trackingLookup->second.first;
            size_t roomIdx = trackingLookup->second.second;

            auto &targetRoom = m_buildingData[rowIdx].rooms[roomIdx];

            wxArrayString choices;
            
            choices.Add("Unblock");
            choices.Add("Block");
            int room_number = std::stoi(targetRoom.roomNumber);
            room_config_dialog dlg{parent, wxID_ANY,"Configure Room No- " +targetRoom.roomNumber , choices, 0};
            dlg.set_config(m_blocking_processor.get_room(room_number));
            if ( dlg.ShowModal() == wxID_OK) {
                const auto r = dlg.get_config();
                m_blocking_processor.set_room(r);
                set_ui(targetRoom, r);
            }         
        }
        event.Skip();
    }

};