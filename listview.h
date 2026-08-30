#pragma once
#include <wx/wx.h>
#include <wx/listctrl.h>
#include "person.h"
#include <wx/srchctrl.h>
#include "utility.h"
#include <print>
#include "info_panel.h"
#include "room_assignment_engine.h"
#include "room_block_helper.h"
#include "allotment_handler.h"
#include <functional>
#include <wx/checkbox.h>
#include <ranges>
#include "custom_info_dialog.h"
#include "summary.h"


 auto fitler_alloted = std::views::filter([](const alloted_person &p)
                                                             { return p.is_room_alloted(); });
 auto filter_chowki = std::views::filter([](const alloted_person &p)
                                                             { return p.is_chowki_required(); });
                                                            
 auto new_student_filter = fitler_alloted | std::views::filter([](const alloted_person &p)
                                                             { return p.is_new(); });
 auto old_male_attending_filter = fitler_alloted | std::views::filter([](const alloted_person &p)
                                                             { return !p.is_new(); });
 auto attending_male_server_filter = fitler_alloted | std::views::filter([](const alloted_person &p)
                                                             { return p.is_server(); });


struct filters{
    bool chowki{false};
    bool total_alloted{false};
    bool unattended_male{false};
    bool attending_new_male{false};
    bool attending_old_male{false};
    bool male_server{false};

    bool is_filter_applied() const{
        return chowki || total_alloted || unattended_male || 
            attending_new_male || attending_old_male || male_server;
    }

};

class ListView : public wxListCtrl
{
    friend class summary;
    private:
        summary* m_summary;

        wxSearchCtrl* m_searchCtrl;
        std::vector<alloted_person> m_allItems;
        std::vector<alloted_person> m_filteredItems;
        std::shared_ptr<RoomAllotmentEngine> m_roomAllotmentEngine;
        std::shared_ptr<allotment_handler> m_allotmentHandler;
        wxStaticText* m_countLabel; 
        filters applied_filters;
        wxButton* m_button_remove_filter;
       
        int m_sortColumn{-1};
        bool m_sortAscending{true};

    void update_count(size_t len){
            wxString countStr = wxString::Format("Total : %ld", len);
            m_countLabel->SetLabel(countStr);
    }

    void set_filter(filters v){
       applied_filters = v;
       
        m_button_remove_filter->SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNHIGHLIGHT));
        
        m_button_remove_filter->Refresh();

        refreshListView();

    } 

    size_t filtered_item_list_size() const{
        
        if(applied_filters.total_alloted){
            return std::ranges::distance(m_filteredItems | fitler_alloted);
        }
        if(applied_filters.chowki){
            return std::ranges::distance(m_filteredItems | filter_chowki);
        }
        if(applied_filters.attending_new_male){
           
            return std::ranges::distance(m_filteredItems | new_student_filter);
        }
        if(applied_filters.attending_old_male){
            return std::ranges::distance(m_filteredItems | old_male_attending_filter);
        }
        if(applied_filters.male_server){
            
            return std::ranges::distance(m_filteredItems | attending_male_server_filter);
        }
        return m_filteredItems.size();
    }


    void refreshListView(){
            
            const auto len =   filtered_item_list_size();//m_filteredItems.size();
             SetItemCount(len);
             if(len>0){
                RefreshItems(0, len -1);
             }
             update_count(len);
             Refresh();
        }

    public:
       
        void update_person_list(const alloted_person &person)
        {

            // check the data for alloted person and update
            auto match = [person](const auto &v)
            {
                return person.is_same(v);
            };
            auto p = std::ranges::find_if(m_allItems, match);
            if (p != m_allItems.end())
            {
                std::println("update list adding to range {}", person.to_string());
                *p = person;
                if (auto p = std::ranges::find_if(m_filteredItems, match); p != m_filteredItems.end())
                {
                    std::println("update list adding to range {}", person.to_string());
                    *p = person;
                }
            }else{
                std::println("addition of new person ");
                m_allItems.push_back(person);
                m_filteredItems.push_back(person);
            }

            refreshListView();
            m_summary->do_update();
        }

        void populateListView(const std::vector<alloted_person> &persons)
        {
            if (!m_allItems.empty())
            {
                // if item already contain
                wxMessageDialog dlg(this, 
                    "Old Data Exists! Select Yes for reset, Select No for merge with existing?", "Reset Data", 
                    wxNO_DEFAULT | wxYES_NO | wxICON_WARNING);
                auto const res = dlg.ShowModal();
                if (res == wxID_YES)
                {
                    // reset data now
                    std::println("resetting yes clicked ");
                    m_allItems = persons;
                    m_filteredItems = persons;
                    //util::clean_old_allotment_records();
                }else{
                    m_allItems.append_range(persons);
                    m_filteredItems.append_range(persons);
                }
            }else{
                m_allItems = persons;
                m_filteredItems = persons;
            }
           
            refreshListView();
            m_summary->do_update();
        }

        ListView(wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxLC_REPORT | wxLC_SINGLE_SEL)
        : wxListCtrl(parent, id, pos, size, wxLC_REPORT | wxLC_VIRTUAL){

            m_searchCtrl = new wxSearchCtrl(parent, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxTE_PROCESS_ENTER);
            m_searchCtrl->ShowCancelButton(true);
            m_searchCtrl->SetDescriptiveText(_("Search by item name..."));

            m_countLabel = new wxStaticText(parent, wxID_ANY, "Total : 0");
           
            this->AppendColumn("Name");
            this->SetColumnWidth(0, 150);
            this->AppendColumn("Gender");
            this->SetColumnWidth(1, 100);
            this->AppendColumn("Age");
            this->SetColumnWidth(2, 50);
            this->AppendColumn("City");
            this->SetColumnWidth(3, 100);
            this->AppendColumn("State");
             this->SetColumnWidth(4, 100);
            this->AppendColumn("Conf No");   
            this->SetColumnWidth(5, 100); 
            this->AppendColumn("Room"); 
            this->SetColumnWidth(6, 50);      
           
            SetupLayout(parent);
            BindEvents();

        }

        void register_room_allotment_engine(std::shared_ptr<RoomAllotmentEngine> engine,
                                            std::shared_ptr<allotment_handler> alltoment_handler)
        {
            assert(!m_roomAllotmentEngine);
            assert(!m_allotmentHandler);
            m_roomAllotmentEngine = engine;
            m_allotmentHandler = alltoment_handler;
        }

    private:
        void SetupLayout(wxWindow *parent)
        {
            wxBoxSizer *mainSizer = new wxBoxSizer(wxVERTICAL);
            wxBoxSizer *filterBarSizer = new wxBoxSizer(wxHORIZONTAL);
            m_summary = new summary(parent, this);
           
          
             m_button_remove_filter = new wxButton(parent, wxID_ANY, "Remove Filter" );
             m_button_remove_filter->Bind(wxEVT_BUTTON, &ListView::onAllotedRoomFilter, this);

         
            filterBarSizer->Add(m_searchCtrl, 1, wxALIGN_CENTER_VERTICAL | wxRIGHT, 10);
            filterBarSizer->Add(m_button_remove_filter, 1, wxALIGN_CENTER_VERTICAL | wxRIGHT, 10);
           
            filterBarSizer->Add(m_countLabel, 1, wxALIGN_CENTER_VERTICAL | wxRIGHT, 10);
            

            // Add filter bar and data display grid
            mainSizer->Add(filterBarSizer, 0, wxEXPAND | wxALL, 10);
            mainSizer->Add(this, 1, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, 10);//add list panel
     
            wxBoxSizer *infoSizer = new wxBoxSizer(wxHORIZONTAL);
            infoSizer->Add(mainSizer, 2, wxEXPAND | wxALL, 0); //list panel will take twice as much space as summary
            infoSizer->AddSpacer(10);
            infoSizer->Add(m_summary, 1, wxEXPAND | wxALL, 10);

            parent->SetSizerAndFit(infoSizer);
        
        }

        void BindEvents(){
            // UI Action connections
            m_searchCtrl->Bind(wxEVT_TEXT, &ListView::OnFilterChanged, this);
            m_searchCtrl->Bind(wxEVT_SEARCHCTRL_CANCEL_BTN, &ListView::OnSearchCancel, this);
            // Bind the event directly to this derived class instance
            Bind(wxEVT_LIST_ITEM_SELECTED, &ListView::OnItemSelected, this);
            Bind(wxEVT_LIST_COL_CLICK, &ListView::OnColumnClick, this);
        }

        void onAllotedRoomFilter(wxCommandEvent &event)
        {
            //room_flag_checked = event.IsChecked();
            applied_filters = filters{};
             m_button_remove_filter->SetBackgroundColour(wxNullColour);
           
            refreshListView();
        }

        void OnColumnClick(wxListEvent &event)
        {
            int col = event.GetColumn();
            int valid_col[] = {0, 2, 3, 5, 6}; // valid index for name, city, confirmation naumber, room number
            if (!std::ranges::contains(valid_col, col))
            {
                std::println("doesn't contains valid range {}", col);
                return;
            }

            // Toggle sort order direction
            if (col == m_sortColumn)
            {
                m_sortAscending = !m_sortAscending;
                std::ranges::reverse(m_filteredItems);
                return;
            }
            else
            {
                m_sortColumn = col;
                m_sortAscending = true;
            }

            if (col == 2)
            {
                std::println("sorting on age");
                std::ranges::sort(m_filteredItems, std::less<>{}, std::mem_fn(&alloted_person::get_age));
            }
            else
            {
                auto funct = [](int index)
                {
                    switch (index)
                    {
                    default:
                    case 0:
                        return std::mem_fn(&alloted_person::get_name);
                    case 3:
                        return std::mem_fn(&alloted_person::get_city);
                    case 5:
                        return std::mem_fn(&alloted_person::get_conf_no);
                    }
                }(col);
                std::ranges::sort(m_filteredItems, std::less<>{}, funct);
            }

            Refresh();
        }

      const alloted_person& get_index_item(long index) const{
       
        if(applied_filters.total_alloted){
            auto subview =  m_filteredItems | fitler_alloted | std::views::drop(index);
            return *std::ranges::begin(subview);
        }
        if(applied_filters.chowki){
            auto subview =  m_filteredItems | filter_chowki | std::views::drop(index);
            return *std::ranges::begin(subview);
        }
         if(applied_filters.attending_new_male){
             auto subview =  m_filteredItems | new_student_filter | std::views::drop(index);
             return *std::ranges::begin(subview);
        }
        if(applied_filters.attending_old_male){
             auto subview =  m_filteredItems | old_male_attending_filter | std::views::drop(index);
             return *std::ranges::begin(subview);
        }
        if(applied_filters.male_server){
             auto subview =  m_filteredItems | attending_male_server_filter | std::views::drop(index);
             return *std::ranges::begin(subview);
        }
        return m_filteredItems[index];
    }

    void OnItemSelected(wxListEvent& event) {

        long index = event.GetIndex();
       
        const auto &selectedPerson = get_index_item(index);//m_filteredItems[index];
        std::print("Item selected at index: {0}, age {1}", index, selectedPerson.get_age());
        //FIXME: if selected person has room then , button shlould be there for updating.

        std::vector<Room> available_rooms;
        int room = selectedPerson.room_number;
        if(room < 1){
            available_rooms = m_roomAllotmentEngine->get_pre_allocated_room(selectedPerson);
            room = available_rooms[0].get_number();
        }
       
        std::print("Item room number: {0}", room);
       

        CustomDialog dlg(GetParent(), wxID_ANY, wxT("Assign Room"), available_rooms);

 
        dlg.PopulatePersonInfo(selectedPerson,room);
        int result = dlg.ShowModal();
        if (result == wxID_OK) {
           // wxString field1 = dlg.GetInputOne();
            //bool checkState = dlg.GetBoolValue();
            // Handle input variables
            std::println("ID_OK");
        }
      
        // m_infoPanel->show();
        // m_infoPanel->PopulatePersonInfo(selectedPerson,room);
        // event.Skip(); 
    }

        //This renders on demand
        virtual wxString OnGetItemText(long item, long column) const override
        {
            if (item < 0 || item >= (long)m_filteredItems.size())
            {
                return wxEmptyString;
            }

            const auto &currentItem = get_index_item(item);//m_filteredItems[item];
            switch (column)
            {
            case 0:
                return currentItem.get_name();
            case 1:
                return currentItem.is_male() ? "Male" : "Female";
            case 2:
                return std::to_string(currentItem.get_age());
            case 3:
                return currentItem.get_city();
            case 4:
                return currentItem.get_state();
            case 5:
                return currentItem.get_conf_no();
            case 6:
                return currentItem.room_no_str();
            default:
                return wxEmptyString;
            }
        }

        void OnFilterChanged(wxCommandEvent &WXUNUSED(event))
        {
            wxString query = m_searchCtrl->GetValue().Lower();

            m_filteredItems.clear();
            std::print("Filtering with query: {0}", query.ToStdString());
            //throw std::runtime_error("query.ToStdString()");
            // Perform linear scanning match calculations
            for (const auto &item : m_allItems)
            {
                if (!query.IsEmpty() && !utility::to_lower(item.get_name()).contains(query) 
                && !utility::to_lower(item.get_conf_no()).contains(query))
                {
                    continue;
                }
                
                m_filteredItems.push_back(item);
            }
            
            refreshListView();
            // Apply UI updates to the Virtual View safely
          
        }

        void OnSearchCancel(wxCommandEvent &WXUNUSED(event))
        {
            m_searchCtrl->Clear();
            wxCommandEvent dummy;
            OnFilterChanged(dummy); // Recompute data array

        }
};
