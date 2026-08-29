#include "custom_info_dialog.h"
#include <wx/gbsizer.h>

CustomDialog::CustomDialog(wxWindow *parent, wxWindowID id, const wxString &title)
    : wxDialog(parent, id, title, wxDefaultPosition, wxDefaultSize, wxDEFAULT_DIALOG_STYLE | wxRESIZE_BORDER)
{

    sizer = new wxBoxSizer(wxVERTICAL);

    // --- 4 Static Text Boxes & 2 Inputs organized via Grid ---
   // wxFlexGridSizer *gridSizer = new wxFlexGridSizer(3, 5, 5); // 2 columns
    //wxGridSizer *gridSizer = new  wxGridSizer(3, 5, 5);
    // Create a grid bag sizer
    wxGridBagSizer* gridSizer = new wxGridBagSizer(5, 5); // 5px gaps
    // 1. Name Row
    auto nameLabel = new wxStaticText(this, wxID_ANY, "Full Name:");

    m_nameValue = new wxStaticText(this, wxID_ANY, "Loading...");
    gridSizer->Add(nameLabel, wxGBPosition(0, 0));
    gridSizer->Add(m_nameValue, wxGBPosition(0, 1));

    // 2. Age Row
    auto ageLabel = new wxStaticText(this, wxID_ANY, "Age:");

    m_ageValue = new wxStaticText(this, wxID_ANY, "Loading...");
    gridSizer->Add(ageLabel, wxGBPosition(1, 0));
    gridSizer->Add(m_ageValue, wxGBPosition(1, 1));

    // 3. City Row
    auto cityLabel = new wxStaticText(this, wxID_ANY, "Current City:");

    m_cityValue = new wxStaticText(this, wxID_ANY, "Loading...");
    gridSizer->Add(cityLabel, wxGBPosition(2, 0));
    gridSizer->Add(m_cityValue, wxGBPosition(2, 1));

    // 4. conf num
    auto confLabel = new wxStaticText(this, wxID_ANY, "Conf No:");

    m_confValue = new wxStaticText(this, wxID_ANY, "Loading...");
    gridSizer->Add(confLabel, wxGBPosition(3, 0));
    gridSizer->Add(m_confValue, wxGBPosition(3, 1));
    m_chowki = new wxCheckBox(this, wxID_ANY, wxT("Chowki"));
    gridSizer->Add(m_chowki, wxGBPosition(3, 2));
    m_chowki->Bind(wxEVT_CHECKBOX, [this](wxCommandEvent &event)
                 {
            this->m_saveToFileButton->Show();
           // this->m_unassigned_button->Hide(); 
        });
    // 5. room
    auto roomLabel = new wxStaticText(this, wxID_ANY, "Room:");
    
    m_room = new wxTextCtrl(this, wxID_ANY, "", wxDefaultPosition, wxDefaultSize);
    m_room->Bind(wxEVT_TEXT, [this](wxCommandEvent &event)
                 {
            this->m_saveToFileButton->Show();
            this->m_unassigned_button->Hide(); });
    gridSizer->Add(roomLabel, wxGBPosition(4, 0));
    gridSizer->Add(m_room, wxGBPosition(4, 1));
  
    // gridSizer->Add(m_unassigned_button, wxGBPosition(4, 2));

    // 5. comments
    auto commentsLabel = new wxStaticText(this, wxID_ANY, "Comments:");

    m_comments = new wxTextCtrl(this, wxID_ANY, "", wxDefaultPosition, wxDefaultSize, wxTE_MULTILINE);
    gridSizer->Add(commentsLabel, wxGBPosition(5, 0));
    gridSizer->Add(m_comments, wxGBPosition(5, 1), wxGBSpan(5,2), wxEXPAND);

    sizer->Add(gridSizer, 1, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, 20);

    wxBoxSizer *buttonSizer = new wxBoxSizer(wxHORIZONTAL);
    m_saveToFileButton = new wxButton(this, wxID_OK, "Save");

    //auto m_btn_ok = new wxButton(this, wxID_OK, wxT("OK"));
    
    m_cancle_button = new wxButton(this, wxID_CANCEL, "Cancel");
     m_unassigned_button = new wxButton(this, wxID_ANY, "Unassign");

    buttonSizer->Add(m_saveToFileButton, 0, wxRIGHT, 10);
    buttonSizer->Add(m_unassigned_button, 0, wxRIGHT, 10);
    buttonSizer->Add(m_cancle_button, 0, wxRIGHT, 10);
   //buttonSizer->Add(m_btn_ok, 0, wxRIGHT, 10);

    sizer->Add(buttonSizer, 0, wxALIGN_RIGHT | wxALL, 15);

    SetSizerAndFit(sizer);

    m_saveToFileButton->Bind(wxEVT_BUTTON, &CustomDialog::OnSaveToFile, this);
    // m_cancle_button->Bind(wxEVT_BUTTON, [this](wxCommandEvent &event)
    //                       {
    //        // this->Hide();
    //         this->Layout(); });
    m_unassigned_button->Bind(wxEVT_BUTTON, [this](wxCommandEvent &e)
                              {
            wxThreadEvent*  event = new wxThreadEvent(wxEVT_THREAD, wxID_ANY); 
            alloted_person alloted_person =  this->get_saved_info();
            event->SetPayload(alloted_person);
            event->SetInt(1);
            //event->SetString("Direct message");
            //GetParent()->QueueEvent(event); 
            wxPostEvent(GetParent(), *event ); //fIxme: remove dynamice event
            });
           // Hide(); });
}

void CustomDialog::PopulatePersonInfo(const alloted_person &person, int room)
{
    // Modify text content seamlessly using SetLabel()
    m_nameValue->SetLabel(person.get_name());
    // m_ageValue->SetLabel(wxString::Format("%d years old", age));
    m_ageValue->SetLabel(wxString::Format("%d", person.get_age()));
    m_cityValue->SetLabel(person.get_city());
    m_confValue->SetLabel(person.get_conf_no());
    m_room->ChangeValue(wxString::Format("%d", room));
    m_comments->SetValue(person.comments);
    m_chowki->SetValue(person.is_chowki_required());
    if (person.room_number == room)
    {
        m_saveToFileButton->Hide();
        m_unassigned_button->Show();
    }
    else
    {
        m_saveToFileButton->Show();
        m_unassigned_button->Hide();
    }

    // Force the dialog to re-calculate layout sizes based on visible buttons
    sizer->Layout();
    sizer->Fit(this);
    // Trigger layout recalculation in case the text lengths altered required spacing
    // this->Layout();
}

void CustomDialog::OnSaveToFile(wxCommandEvent &evt)
{

    {
        wxThreadEvent *event = new wxThreadEvent(wxEVT_THREAD, wxID_ANY);
        auto alloted_person = this->get_saved_info();
        event->SetPayload(alloted_person);
        wxPostEvent(GetParent(), *event); // fIxme: remove dynamice event
        evt.Skip();
      
    }
}