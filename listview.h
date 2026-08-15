#pragma once
#include <wx/wx.h>
#include <wx/listctrl.h>
#include "person.h"
#include <wx/srchctrl.h>
#include "utility.h"
#include <print>

class ListView : public wxListCtrl
{
    private:
       // wxListView* m_listView;
        wxSearchCtrl* m_searchCtrl;
        std::vector<Person> m_allItems;
        std::vector<Person> m_filteredItems;

        // void add_person_to_listview(const Person& person){
        //     long index = m_listView->GetItemCount();
        //     m_listView->InsertItem(index, person.get_name());
        //     m_listView->SetItem(index, 1, person.is_male() ? "Male" : "Female");
        //     m_listView->SetItem(index, 2, std::to_string(person.get_age()));
        //     m_listView->SetItem(index, 3, person.get_city());
        //     m_listView->SetItem(index, 4, person.get_state());
        //     m_listView->SetItem(index, 5, person.get_conf_no());
        // }


    void refreshListView(){

             // Tell the control how many rows it needs to display
            //SetItemCount(m_filteredItems.size()); 
            // Refresh the visual display
            //Refresh();
             SetItemCount(m_filteredItems.size());
             Refresh();
            //RefreshItems(0, m_filteredItems.size());
            // m_listView->DeleteAllItems();
            // for(const auto& person : m_filteredItems){
            //     add_person_to_listview(person);
            // }
           // m_listView->SetItemCount(m_filteredItems.size());
            //m_listView->RefreshItems(0, m_filteredItems.size());
        }

    public:

        
        void populateListView(const std::vector<Person> &persons){
            m_allItems = persons;
            m_filteredItems = persons;
            refreshListView();
            // m_listView->DeleteAllItems();
            // for(const auto& person : persons){
            //     add_person_to_listview(person);
            // }
            // m_listView->DeleteAllItems();
            // for (int i = 0; i < persons.size(); i++)
            // {
            //     m_listView->InsertItem(i, persons[i].get_name());
            //     m_listView->SetItem(i, 1, persons[i].is_male() ? "Male" : "Female");
            //     m_listView->SetItem(i, 2, std::to_string(persons[i].get_age()));
            //     m_listView->SetItem(i, 3, persons[i].get_city());
            //     m_listView->SetItem(i, 4, persons[i].get_state());
            //     m_listView->SetItem(i, 5, persons[i].get_conf_no());
            // }
        }
        

        ListView(wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxLC_REPORT | wxLC_SINGLE_SEL)
        : wxListCtrl(parent, id, pos, size, wxLC_REPORT | wxLC_VIRTUAL){

            m_searchCtrl = new wxSearchCtrl(parent, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxTE_PROCESS_ENTER);
            m_searchCtrl->ShowCancelButton(true);
            m_searchCtrl->SetDescriptiveText(_("Search by item name..."));


           // m_listView = new wxListView(parent, id, pos, size, style);
           //virtual list control for better performance with large datasets
           //m_listView = new wxListView(parent, id, pos, size, wxLC_REPORT | wxLC_VIRTUAL); 
           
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

            // wxBoxSizer* sizer = new wxBoxSizer(wxVERTICAL);
            // sizer->Add(m_listView, 1, wxEXPAND | wxALL, 0);
            // parent->SetSizerAndFit(sizer);
           // populateListView();
        }

    private:
        void SetupLayout(wxWindow *parent)
        {
            wxBoxSizer *mainSizer = new wxBoxSizer(wxVERTICAL);
            wxBoxSizer *filterBarSizer = new wxBoxSizer(wxHORIZONTAL);

            // Assemble filter bar layout
            filterBarSizer->Add(m_searchCtrl, 1, wxALIGN_CENTER_VERTICAL | wxRIGHT, 10);
            // filterBarSizer->Add(m_categoryFilter, 0, wxALIGN_CENTER_VERTICAL | wxRIGHT, 10);
            // filterBarSizer->Add(m_activeOnlyCheck, 0, wxALIGN_CENTER_VERTICAL);

            // Add filter bar and data display grid
            mainSizer->Add(filterBarSizer, 0, wxEXPAND | wxALL, 10);
            mainSizer->Add(this, 1, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, 10);

            parent->SetSizerAndFit(mainSizer);
            // SetSizer(mainSizer);
        }

        void BindEvents(){
            // UI Action connections
            m_searchCtrl->Bind(wxEVT_TEXT, &ListView::OnFilterChanged, this);
            m_searchCtrl->Bind(wxEVT_SEARCHCTRL_CANCEL_BTN, &ListView::OnSearchCancel, this);
           

            // Virtual List requirements: Pull cell values on demand
         //   m_listView->Bind(wxEVT_LIST_CACHE_HINT, [](wxListEvent &WXUNUSED(event)) {});

            // Bind dynamic lookup for specific row elements
          //  this->Bind(wxEVT_COMMAND_LIST_ITEM_GET_TEXT, [this](wxListEvent &event)
                    //   {
            // long row = event.GetIndex();
            // if (row < 0 || row >= static_cast<long>(m_filteredItems.size())) return;

            // const auto& item = m_filteredItems[row];
            // switch (event.GetColumn()) {
            //     case 0: event.SetText(item.name); break;
            //     case 1: event.SetText(item.category); break;
            //     case 2: event.SetText(item.isActive ? _("Active") : _("Inactive")); break;
            //     default: break;
            // } }, m_listView->GetId());
        }

        virtual wxString OnGetItemText(long item, long column) const override {
        if (item < 0 || item >= (long)m_filteredItems.size()) {
            return wxEmptyString;
        }

        const auto& currentItem = m_filteredItems[item];
        if (column == 0) return currentItem.get_name();
        //if (column == 1) return currentItem.category;
        
        return wxEmptyString;
    }

        void OnFilterChanged(wxCommandEvent &WXUNUSED(event))
        {
            wxString query = m_searchCtrl->GetValue().Lower();
            //int catSelection = m_categoryFilter->GetSelection();
           // wxString catFilter = (catSelection > 0) ? m_categoryFilter->GetString(catSelection) : "";
            //bool activeOnly = m_activeOnlyCheck->GetValue();

            m_filteredItems.clear();
            //assert(false);
            std::print("Filtering with query: {0}", query.ToStdString());
            //throw std::runtime_error("query.ToStdString()");
            // Perform linear scanning match calculations
            for (const auto &item : m_allItems)
            {
                if (!query.IsEmpty() && !utility::to_lower(item.get_name()).contains(query))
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
