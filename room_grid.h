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

class room_grid{

    private:
        std::vector<RowBlock> m_buildingData;
           // Map tracking which room data index belongs to which Button window ID
            // Key: Button ID, Value: std::pair<Row Index, Room Index>
        std::map<int, std::pair<size_t, size_t>> m_idToCoordinatesMap;
         std::shared_ptr<RoomAllotmentEngine> m_roomAllotmentEngine;
    public:
        room_grid(wxWindow* parent, const std::vector<room_block>& rooms_block,
        std::shared_ptr<RoomAllotmentEngine> m_roomAllotmentEngine)
        :m_buildingData{convert_to(rooms_block)},m_roomAllotmentEngine{m_roomAllotmentEngine}
        {
            wxBoxSizer* mainSizer = new wxBoxSizer(wxVERTICAL);
             // Header Description Text

        wxStaticText* instructionText = new wxStaticText(parent, wxID_ANY, 
            "Click any room button to assign or modify its occupant.");
        wxFont instructionFont = instructionText->GetFont();
        instructionFont.SetWeight(wxFONTWEIGHT_BOLD);
        instructionText->SetFont(instructionFont);
        mainSizer->Add(instructionText, 0, wxALL, 15);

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
                std::string info{"(Vacant)"};
                wxColor color = wxSystemSettings::GetColour(wxSYS_COLOUR_BTNFACE);
                if(room_object.is_blocked_for_booking()){
                    info = "(Blocked)"; 
                    color = *wxRED;
                }else if(room_object.is_server_room()){
                    info = "(Server)";
                    color = *wxLIGHT_GREY;
                }
                std::string room_number = currentRoom.roomNumber;
                if(room_object.is_indian_toilet()){
                    room_number = room_number + "(I)";
                   
                }
                // Generate text label showing Room Code and current placement status
                wxString initialButtonLabel = wxString::Format("%s\n%s", room_number, info);

                // Instantiate individual room element as a multi-line capable wxButton
                currentRoom.buttonControl = new wxButton(parent, currentButtonId, initialButtonLabel, 
                                                         wxDefaultPosition, wxSize(100, 55), wxBU_EXACTFIT);
                currentRoom.buttonControl->SetBackgroundColour(color);
               // currentRoom.buttonControl->SetForegroundColour(wxColour(255, 0, 0));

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
            targetRoom.occupantName = "";
             targetRoom.buttonControl->SetLabel(wxString::Format("%s\n(Vacant)",targetRoom.roomNumber));
             targetRoom.buttonControl->SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNFACE));
             return true;
        }
        targetRoom.occupantName = name;
        targetRoom.buttonControl->SetLabel(wxString::Format("%s\n%s", targetRoom.roomNumber, targetRoom.occupantName));
        targetRoom.buttonControl->SetBackgroundColour(*wxCYAN); //fixme: set font color black
        //targetRoom.buttonControl->SetForegroundColour(*wxBLACK);
        //targetRoom.buttonControl->Refresh();
        return true;
    }

    private:
    // Triggers when any dynamic room element button gets clicked
    void OnRoomClicked(wxCommandEvent& event) {
        int triggeredId = event.GetId();

        // Cross-reference lookup coordinates to extract data context records seamlessly
        auto trackingLookup = m_idToCoordinatesMap.find(triggeredId);
        if (trackingLookup != m_idToCoordinatesMap.end())
        {
            size_t rowIdx = trackingLookup->second.first;
            size_t roomIdx = trackingLookup->second.second;

            auto &targetRoom = m_buildingData[rowIdx].rooms[roomIdx];

            wxArrayString choices;
            choices.Add("Block");
            choices.Add("Unblock");

            // Create the single choice dialog
            wxSingleChoiceDialog dialog(
                nullptr,
                "Please Select Option:",
                "Select",
                choices);
            int room_number = std::stoi(targetRoom.roomNumber);
            const int index = m_roomAllotmentEngine->is_room_booking_allowed(room_number)?1:0;
            dialog.SetSelection(index);
            // Show modal and check if user clicked OK
            // Show modal and check if user clicked OK
            if (dialog.ShowModal() == wxID_OK) {
                wxString selected = dialog.GetStringSelection();
                bool is_allowed= selected == "Block"?false:true;
                
                m_roomAllotmentEngine->allow_room_booking(room_number, is_allowed);
                std::string allowed_str = is_allowed?"Vacant":"Not Allowed";
                targetRoom.buttonControl->SetLabel(wxString::Format("%s\n(%s)", targetRoom.roomNumber, allowed_str)); 
                
                if(is_allowed){
                    targetRoom.buttonControl->SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNFACE));
                }else{
                    targetRoom.buttonControl->SetBackgroundColour(*wxRED);
                }
                 

                //wxMessageBox("You chose: " + selected, "Result");
            }
           
        }
        event.Skip();
    }

};