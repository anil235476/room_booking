#pragma once
#include <wx/wx.h>

#include "alloted_person.h"


class InfoPanel : public wxPanel
{
private:
    wxStaticText *m_nameValue;
    wxStaticText *m_ageValue;
    wxStaticText *m_cityValue;
    wxStaticText *m_confValue; 
    wxTextCtrl *m_room;;
    wxTextCtrl *m_comments;
    wxButton* m_saveToFileButton; 
    wxButton* m_cancle_button;
    wxButton* m_unassigned_button;
    auto get_saved_info() const{
        const auto name =  m_nameValue->GetLabel();
        const auto age = std::stoi(m_ageValue->GetLabel().ToStdString());
        const auto conf = m_confValue->GetLabel();
        const auto room = m_room->GetValue();
        const auto comment = m_comments->GetValue();
        return alloted_person{name.ToStdString(), age, conf.ToStdString(), 
            std::stoi(room.ToStdString()), comment.ToStdString(), false };
       
        
        //return name;
    }

public:

    InfoPanel(wxWindow *parent) : wxPanel(parent, wxID_ANY)
    {
        SetBackgroundColour(wxColour(128, 128, 128));
        wxStaticText *headerText = new wxStaticText(this, wxID_ANY, "Personal Profile Summary",
                                                    wxDefaultPosition, wxDefaultSize, wxALIGN_CENTER);
        wxFont headerFont = headerText->GetFont();
        headerFont.SetFractionalPointSize(14);
        headerFont.SetWeight(wxFONTWEIGHT_BOLD);
        headerText->SetFont(headerFont);

        wxBoxSizer *sizer = new wxBoxSizer(wxVERTICAL);
        sizer->Add(headerText, 0, wxALL | wxALIGN_CENTER_HORIZONTAL, 15);

        // Create a flexible grid sizer: 2 columns (Label and Value), 10px vertical gap, 15px horizontal gap
        wxFlexGridSizer *gridSizer = new wxFlexGridSizer(2, 10, 15);

        // Make the second column (the values column) growable so it fills space nicely
        gridSizer->AddGrowableCol(1, 1);

        // Define fonts for styling labels vs values
        wxFont labelFont = this->GetFont();
        labelFont.SetWeight(wxFONTWEIGHT_BOLD);

        // 1. Name Row
        auto nameLabel = new wxStaticText(this, wxID_ANY, "Full Name:");
        nameLabel->SetFont(labelFont);
        m_nameValue = new wxStaticText(this, wxID_ANY, "Loading...");
        gridSizer->Add(nameLabel, 0, wxALIGN_CENTER_VERTICAL | wxALIGN_RIGHT);
        gridSizer->Add(m_nameValue, 1, wxEXPAND | wxALIGN_CENTER_VERTICAL);

        // 2. Age Row
        auto ageLabel = new wxStaticText(this, wxID_ANY, "Age:");
        ageLabel->SetFont(labelFont);
        m_ageValue = new wxStaticText(this, wxID_ANY, "Loading...");
        gridSizer->Add(ageLabel, 0, wxALIGN_CENTER_VERTICAL | wxALIGN_RIGHT);
        gridSizer->Add(m_ageValue, 1, wxEXPAND | wxALIGN_CENTER_VERTICAL);

        // 3. City Row
        auto cityLabel = new wxStaticText(this, wxID_ANY, "Current City:");
        cityLabel->SetFont(labelFont);
        m_cityValue = new wxStaticText(this, wxID_ANY, "Loading...");
        gridSizer->Add(cityLabel, 0, wxALIGN_CENTER_VERTICAL | wxALIGN_RIGHT);
        gridSizer->Add(m_cityValue, 1, wxEXPAND | wxALIGN_CENTER_VERTICAL);

        //4. conf num
        auto confLabel = new wxStaticText(this, wxID_ANY, "Conf No:");
        confLabel->SetFont(labelFont);
         m_confValue = new wxStaticText(this, wxID_ANY, "Loading...");
        gridSizer->Add(confLabel, 0, wxALIGN_CENTER_VERTICAL | wxALIGN_RIGHT);
        gridSizer->Add(m_confValue, 1, wxEXPAND | wxALIGN_CENTER_VERTICAL);

        //5. room
        auto roomLabel = new wxStaticText(this, wxID_ANY, "Room:");
        roomLabel->SetFont(labelFont);
        m_room = new wxTextCtrl(this, wxID_ANY, "", wxDefaultPosition, wxDefaultSize);
        m_room->Bind(wxEVT_TEXT, [this](wxCommandEvent& event){
            this->m_saveToFileButton->Show();
            this->m_unassigned_button->Hide();
        });
        gridSizer->Add(roomLabel, 0,
    wxALIGN_CENTER_VERTICAL | wxALIGN_RIGHT);       
        gridSizer->Add(m_room, 1, wxEXPAND | wxALIGN_CENTER_VERTICAL);  

        //5. comments
        auto commentsLabel = new wxStaticText(this, wxID_ANY, "Comments:");
        commentsLabel->SetFont(labelFont);
        m_comments = new wxTextCtrl(this, wxID_ANY, "", wxDefaultPosition, wxDefaultSize, wxTE_MULTILINE );
        gridSizer->Add(commentsLabel, 0, wxALIGN_CENTER_VERTICAL | wxALIGN_RIGHT);
        gridSizer->Add(m_comments, 1, wxEXPAND | wxALIGN_CENTER_VERTICAL);

        sizer->Add(gridSizer, 1, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, 20);

        wxBoxSizer* buttonSizer = new wxBoxSizer(wxHORIZONTAL);
        m_saveToFileButton = new wxButton(this, wxID_ANY, "Save");
        m_cancle_button = new wxButton(this, wxID_ANY, "Cancel");
        m_unassigned_button = new wxButton(this, wxID_ANY, "Unassign");

        buttonSizer->Add(m_saveToFileButton, 0,wxALL, 10);
        buttonSizer->Add(m_unassigned_button, 0,wxALL, 10);
         buttonSizer->Add(m_cancle_button, 0,wxALL, 10);

        sizer->Add(buttonSizer, 2, wxBOTTOM, 20);

        SetSizerAndFit(sizer);

        m_saveToFileButton->Bind(wxEVT_BUTTON, &InfoPanel::OnSaveToFile, this);
        m_cancle_button->Bind(wxEVT_BUTTON, [this](wxCommandEvent& event){
            this->Hide();
            this->Layout();
        });
        m_unassigned_button->Bind(wxEVT_BUTTON, [this](wxCommandEvent& e){
            wxThreadEvent*  event = new wxThreadEvent(wxEVT_THREAD, wxID_ANY); 
            alloted_person alloted_person =  this->get_saved_info();
            event->SetPayload(alloted_person);
            event->SetInt(1);
            //event->SetString("Direct message");
            //GetParent()->QueueEvent(event); 
            wxPostEvent(GetParent(), *event ); //fIxme: remove dynamice event
            Hide();
        });
    }

    void show(){
         Show();
         this->m_saveToFileButton->Hide();
        this->m_unassigned_button->Hide();
        //this->Layout();
    }

   

    void OnSaveToFile(wxCommandEvent& event) {
       
         {
            //std::print("Posting event to parent window: {0}", parent->GetName());
            // Replace wxThreadEvent with whatever event class you need
            wxThreadEvent*  event = new wxThreadEvent(wxEVT_THREAD, wxID_ANY); 
            auto alloted_person =  this->get_saved_info();
            event->SetPayload(alloted_person);
            //event->SetString("Direct message");
            //GetParent()->QueueEvent(event); 
            wxPostEvent(GetParent(), *event ); //fIxme: remove dynamice event
            Hide();
           // this->post
            // Queues the event safely to the parent's event queue
           // wxPostEvent(this, event); 
        }
    }
    void PopulatePersonInfo(const alloted_person& person, int room)
    {
        // Modify text content seamlessly using SetLabel()
        m_nameValue->SetLabel(person.get_name());
       // m_ageValue->SetLabel(wxString::Format("%d years old", age));
        m_ageValue->SetLabel(wxString::Format("%d", person.get_age()));
        m_cityValue->SetLabel(person.get_city());
        m_confValue->SetLabel(person.get_conf_no());
        m_room->ChangeValue(wxString::Format("%d", room));
        m_comments->Clear();
        if(person.room_number == room){
            m_saveToFileButton->Hide();
            m_unassigned_button->Show();
        }else{
            m_saveToFileButton->Show();
            m_unassigned_button->Hide();
        }

        // Trigger layout recalculation in case the text lengths altered required spacing
        // this->Layout();
    }
};