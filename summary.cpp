#include "summary.h"
//#include "alloted_person.h"
#include "listview.h"
#include <algorithm>

 summary::summary(wxWindow *parent, ListView* view) :wxPanel(parent, wxID_ANY),
                        m_view{view}

    {
      
        wxStaticText *headerText = new wxStaticText(this, wxID_ANY, "Registration Summary",
                                                    wxDefaultPosition, wxDefaultSize, wxALIGN_CENTER);
                                                    // Create a modern, clean aesthetic font
        wxFont headerFont(wxFontInfo(18) // Font size in points
            .FaceName("Segoe UI")        // Clean modern font family (or "Helvetica" / "Sans")
            .Bold()                      // Make it stand out as a header
            .AntiAliased());             // Smoother text rendering

        // Apply the font to the static text control
        if (headerFont.IsOk()) {
            headerText->SetFont(headerFont);
        }       

        headerText->SetForegroundColour(*wxBLACK);

        // Optionally change text color for better visual hierarchy/aesthetics
       // headerText->SetForegroundColour(wxColour(45, 55, 72)); // Soft dark slate color

        wxBoxSizer *sizer = new wxBoxSizer(wxVERTICAL);
        sizer->Add(headerText, 0, wxALL | wxALIGN_LEFT, 10);

        // Create a flexible grid sizer: 2 columns (Label and Value), 10px vertical gap, 15px horizontal gap
        wxFlexGridSizer *gridSizer = new wxFlexGridSizer(2, 10, 15);

        // Make the second column (the values column) growable so it fills space nicely
        //gridSizer->AddGrowableCol(1, 1);

        // 1. attended male
        m_attended_male = set_button_and_label("Attended Male:", gridSizer );
        // 2. unattended male
        unattended_male = set_button_and_label("UnAttended Male:", gridSizer );
        //3. total chowki
        total_chowki = set_button_and_label("Total Chowki:", gridSizer );
        //4. new_male
        new_male = set_button_and_label("New Male attended:", gridSizer );
        //4. old male
        old_male  = set_button_and_label("Old Male attended:", gridSizer );
        //4. male server
        male_server = set_button_and_label("Male Server attended:", gridSizer );

        sizer->Add(gridSizer, 1, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, 20);

        SetSizerAndFit(sizer);
        bind_buttons_click();
        SetBackgroundColour(wxColor(255, 255, 255));

    }

    struct summary_data1{
        int total_atteded_male{0};
        int total_chowki{0};
        int new_male{0};
        int old_male{0};
        int male_server{0};

        summary_data convert_to() const{
            summary_data data;
            data.attending_male_count = std::to_string(total_atteded_male);
            data.total_chowki = std::to_string(total_chowki);
            data.new_male = std::to_string(new_male);
            data.old_male = std::to_string(old_male);
            data.male_server_count = std::to_string(male_server);
            return data;
        }

        void operator()(const alloted_person& p){
            if(p.is_room_alloted()) {
                total_atteded_male++;
                if(p.is_chowki_required()){
                    total_chowki++;
                }
                
                if(p.is_new()){
                    new_male++;
                }
                else{
                    if(p.is_server()){
                        male_server++;
                    }else{
                        old_male++;
                    }
                }
            }
        }
    };

    void summary::do_update(){
        auto [i, data]  = std::ranges::for_each(m_view->m_filteredItems, summary_data1());
        const auto converted = data.convert_to();
        update_summary_data(converted);
    }

    void summary::update_summary_data(summary_data const& v){
        m_attended_male->SetLabel(v.attending_male_count);
        unattended_male->SetLabel(v.unattended_male);
        total_chowki->SetLabel(v.total_chowki);
        new_male->SetLabel(v.new_male);
        old_male->SetLabel(v.old_male);
        male_server->SetLabel(v.male_server_count);
    }


    wxButton* summary::set_button_and_label( std::string label_text, wxFlexGridSizer *gridSizer){
         wxFont labelFont = this->GetFont();
        labelFont.SetWeight(wxFONTWEIGHT_BOLD);
        auto nameLabel = new wxStaticText(this, wxID_ANY, label_text);
        nameLabel->SetFont(labelFont);
        nameLabel->SetForegroundColour(*wxBLACK);
        auto button = new wxButton(this, wxID_ANY, label_text);
        button->SetBackgroundColour(*wxLIGHT_GREY);
        button->SetForegroundColour(*wxBLUE); 
        gridSizer->Add(nameLabel, 0, wxALIGN_CENTER_VERTICAL | wxALIGN_LEFT);
        gridSizer->Add(button, 1, wxEXPAND | wxALIGN_CENTER_VERTICAL);
        return button;
    }

    void summary::bind_buttons_click(){
        m_attended_male->Bind(wxEVT_BUTTON, [this](wxCommandEvent &event){
            filters v;
            v.total_alloted = true;
            this->m_view->set_filter(v);
        });

        new_male->Bind(wxEVT_BUTTON, [this](wxCommandEvent &event){
            filters v;
            v.attending_new_male = true;
            this->m_view->set_filter(v);
        });

        old_male->Bind(wxEVT_BUTTON, [this](wxCommandEvent &event){
            filters v;
            v.attending_old_male = true;
            this->m_view->set_filter(v);
        });
        male_server->Bind(wxEVT_BUTTON, [this](wxCommandEvent &event){
            filters v;
            v.male_server = true;
            this->m_view->set_filter(v);
        });
         total_chowki->Bind(wxEVT_BUTTON, [this](wxCommandEvent &event){
            filters v;
            v.chowki = true;
            this->m_view->set_filter(v);
        });
        




    }