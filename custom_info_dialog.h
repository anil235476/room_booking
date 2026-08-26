#pragma once
#include <wx/wx.h>
#include "alloted_person.h"

class CustomDialog : public wxDialog {
public:
    CustomDialog(wxWindow* parent, wxWindowID id, const wxString& title);

    // Call this before ShowModal() to apply conditional button logic
   // void ApplyButtonLogic(bool useThreeButtons);

    // Getters for data extraction
    // wxString GetInputOne() const { return m_textIn1->GetValue(); }
    // wxString GetInputTwo() const { return m_textIn2->GetValue(); }
    // bool GetBoolValue() const { return m_checkBox->GetValue(); }

    auto get_saved_info() const{
        const auto name =  m_nameValue->GetLabel();
        const auto age = std::stoi(m_ageValue->GetLabel().ToStdString());
        const auto conf = m_confValue->GetLabel();
        const auto room = m_room->GetValue();
        const auto comment = m_comments->GetValue();
        return alloted_person{name.ToStdString(), age, conf.ToStdString(), 
            std::stoi(room.ToStdString()), comment.ToStdString(), m_chowki->GetValue() };
       
        
        //return name;
    }

    void PopulatePersonInfo(const alloted_person& person, int room);
    void OnSaveToFile(wxCommandEvent& event);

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

    wxCheckBox* m_chowki;
   

    // Button containers
    wxBoxSizer* sizer;
    wxBoxSizer* m_buttonSizer;


};