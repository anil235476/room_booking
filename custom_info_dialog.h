#pragma once
#include <wx/wx.h>
#include "alloted_person.h"
#include "room.h"

class CustomDialog : public wxDialog
{
public:
    CustomDialog(wxWindow *parent, wxWindowID id, const wxString &title,
                 std::vector<Room> rooms);

    auto get_saved_info() const
    {
        const auto name = m_nameValue->GetValue();
        const auto age = std::stoi(m_ageValue->GetValue().ToStdString());
        const auto conf = m_confValue->GetValue();
        const auto room = m_room->GetLabel().IsEmpty() ? "0" : m_room->GetLabel();
        const auto comment = m_comments->GetValue();
        const auto city = m_cityValue->GetValue();
        return alloted_person{name.ToStdString(), age, conf.ToStdString(), city.ToStdString(),
                              std::stoi(room.ToStdString()), comment.ToStdString(), m_chowki->GetValue()};
    }

    void PopulatePersonInfo(const alloted_person &person, int room);
    void OnSaveToFile(wxCommandEvent &event);

private:
    wxTextCtrl *m_nameValue;
    wxTextCtrl *m_ageValue;
    wxTextCtrl *m_cityValue;
    wxTextCtrl *m_confValue;

    wxStaticText *m_room;
    wxTextCtrl *m_comments;

    wxButton *m_saveToFileButton;
    wxButton *m_cancle_button;
    wxButton *m_unassigned_button;

    wxCheckBox *m_chowki;
    wxChoice *rooms_choice;

    // Button containers
    wxBoxSizer *sizer;
    wxBoxSizer *m_buttonSizer;
};