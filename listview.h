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

class ListView : public wxListCtrl
{
    private:
        InfoPanel* m_infoPanel;

        wxSearchCtrl* m_searchCtrl;
        std::vector<Person> m_allItems;
        std::vector<Person> m_filteredItems;
        std::shared_ptr<RoomAllotmentEngine> m_roomAllotmentEngine;

    void refreshListView(){

             SetItemCount(m_filteredItems.size());

             RefreshItems(0, m_filteredItems.size() - 1);
             Update();
        }

    public:

        
        void populateListView(const std::vector<Person> &persons, std::shared_ptr<RoomAllotmentEngine> engine){
            m_allItems = persons;
            m_filteredItems = persons;
            refreshListView();
            m_roomAllotmentEngine = engine;
            
            
        }
        

        ListView(wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxLC_REPORT | wxLC_SINGLE_SEL)
        : wxListCtrl(parent, id, pos, size, wxLC_REPORT | wxLC_VIRTUAL){

            m_searchCtrl = new wxSearchCtrl(parent, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxTE_PROCESS_ENTER);
            m_searchCtrl->ShowCancelButton(true);
            m_searchCtrl->SetDescriptiveText(_("Search by item name..."));

           
            this->AppendColumn("Name");
            this->AppendColumn("Gender");
            this->AppendColumn("Age");
            this->AppendColumn("City");
            this->AppendColumn("State");
            this->AppendColumn("Conf No");       
            this->SetColumnWidth(0, 150);
            this->SetColumnWidth(1, 100);
            this->SetColumnWidth(2, 50);
            this->SetColumnWidth(3, 100);
            this->SetColumnWidth(4, 100);
            this->SetColumnWidth(5, 100); 
            SetupLayout(parent);
            BindEvents();

        }

    private:
        void SetupLayout(wxWindow *parent)
        {
            wxBoxSizer *mainSizer = new wxBoxSizer(wxVERTICAL);
            wxBoxSizer *filterBarSizer = new wxBoxSizer(wxHORIZONTAL);
            m_infoPanel = new InfoPanel(parent);
            //wxPanel *infoPanel = new wxPanel(parent, wxID_ANY);
            //infoPanel->SetBackgroundColour(wxColour(0, 0, 128));
            wxBoxSizer *infoSizer = new wxBoxSizer(wxHORIZONTAL);
            //infoSizer->Add(infoPanel, 0, wxEXPAND | wxALL, 5);

            // Assemble filter bar layout
            filterBarSizer->Add(m_searchCtrl, 1, wxALIGN_CENTER_VERTICAL | wxRIGHT, 10);
            // filterBarSizer->Add(m_categoryFilter, 0, wxALIGN_CENTER_VERTICAL | wxRIGHT, 10);
            // filterBarSizer->Add(m_activeOnlyCheck, 0, wxALIGN_CENTER_VERTICAL);

            // Add filter bar and data display grid
            mainSizer->Add(filterBarSizer, 0, wxEXPAND | wxALL, 10);
            mainSizer->Add(this, 1, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, 10);
     
            infoSizer->Add(mainSizer, 1, wxEXPAND | wxALL, 0);
            infoSizer->Add(m_infoPanel, 1, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, 10);

            parent->SetSizerAndFit(infoSizer);
            // SetSizer(mainSizer);
        }

        void BindEvents(){
            // UI Action connections
            m_searchCtrl->Bind(wxEVT_TEXT, &ListView::OnFilterChanged, this);
            m_searchCtrl->Bind(wxEVT_SEARCHCTRL_CANCEL_BTN, &ListView::OnSearchCancel, this);
            // Bind the event directly to this derived class instance
            Bind(wxEVT_LIST_ITEM_SELECTED, &ListView::OnItemSelected, this);
        }

       


    void OnItemSelected(wxListEvent& event) {
        long index = event.GetIndex();
       
        const auto &selectedPerson = m_filteredItems[index];
         std::print("Item selected at index: {0}, age {1}", index, selectedPerson.get_age());
        auto room = m_roomAllotmentEngine->get_pre_allocated_room(selectedPerson);
        std::print("Item room number: {0}", room);
        m_infoPanel->PopulatePersonInfo(m_filteredItems[index].get_name(), 
        m_filteredItems[index].get_age(),
         m_filteredItems[index].get_city(),
         m_filteredItems[index].get_conf_no(),
        room
        );
        event.Skip(); 
    }

        //This renders on demand
        virtual wxString OnGetItemText(long item, long column) const override
        {
            if (item < 0 || item >= (long)m_filteredItems.size())
            {
                return wxEmptyString;
            }

            const auto &currentItem = m_filteredItems[item];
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
            default:
                return wxEmptyString;
            }
        }

        void OnFilterChanged(wxCommandEvent &WXUNUSED(event))
        {
            wxString query = m_searchCtrl->GetValue().Lower();
            //int catSelection = m_categoryFilter->GetSelection();
           // wxString catFilter = (catSelection > 0) ? m_categoryFilter->GetString(catSelection) : "";
            //bool activeOnly = m_activeOnlyCheck->GetValue();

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

            //refreshListView();
            // Apply UI updates to the Virtual View safely
          
        }

        void OnSearchCancel(wxCommandEvent &WXUNUSED(event))
        {
            m_searchCtrl->Clear();
            wxCommandEvent dummy;
            OnFilterChanged(dummy); // Recompute data array

        }

    
};
