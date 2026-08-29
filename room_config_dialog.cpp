#include "room_config_dialog.h"
#include <wx/gbsizer.h>
#include <wx/sizer.h>

room_config_dialog::room_config_dialog(wxWindow *parent, wxWindowID id, const wxString &title,
                                       wxArrayString choices, int selection)
    : wxDialog(nullptr, id, title, wxDefaultPosition, wxDefaultSize, wxDEFAULT_DIALOG_STYLE)
{
    sizer = new wxBoxSizer(wxVERTICAL);

    wxGridBagSizer *gridSizer = new wxGridBagSizer(10, 10); // 5px gaps

    m_choices = new wxChoice(this, wxID_ANY, wxDefaultPosition, wxDefaultSize,
                             choices, 0, wxDefaultValidator, "Please select Option Select");
    m_choices->SetSelection(selection);
    gridSizer->Add(new wxStaticText(this, wxID_ANY, "Select Block/Unblock Room"), wxGBPosition(0, 0), wxDefaultSpan, wxALIGN_CENTER_VERTICAL | wxLEFT, 5);
    gridSizer->Add(m_choices, wxGBPosition(0, 1), wxDefaultSpan, wxALIGN_CENTER_VERTICAL);
    // sizer->Add(m_choices);

    gridSizer->Add(new wxStaticText(this, wxID_ANY, "Is Indian Toilet"), wxGBPosition(1, 0), wxDefaultSpan, wxALIGN_CENTER_VERTICAL | wxLEFT, 5);
    india_tolet = new wxCheckBox(this, wxID_ANY, "");
    // sizer->Add(india_tolet);
    gridSizer->Add(india_tolet, wxGBPosition(1, 1), wxDefaultSpan, wxALIGN_CENTER_VERTICAL);
    is_server = new wxCheckBox(this, wxID_ANY, "");
    gridSizer->Add(new wxStaticText(this, wxID_ANY, "Is Server Room"), wxGBPosition(2, 0), wxDefaultSpan, wxALIGN_CENTER_VERTICAL | wxLEFT, 5);
    gridSizer->Add(is_server, wxGBPosition(2, 1), wxDefaultSpan, wxALIGN_CENTER_VERTICAL);
    // sizer->Add(is_server);
    sizer->Add(gridSizer, 0, wxALL | wxALIGN_CENTER_HORIZONTAL, 5);

    sizer->Add(CreateButtonSizer(wxOK | wxCANCEL), 0, wxALIGN_CENTER_HORIZONTAL | wxALL, 20);

    SetSizerAndFit(sizer);
}

Room room_config_dialog::get_config() const
{
    const auto booking_cateogry = [](bool is_server)
    {
        if (is_server)
            return booking_category::server;
        return booking_category::student;
    }(is_server->IsChecked());
    return Room{room_number, booking_cateogry,
                static_cast<bool>(india_tolet->IsChecked()), static_cast<bool>(m_choices->GetSelection())};
}

void room_config_dialog::set_config(const Room &v)
{
    const auto is_blocked = v.is_blocked_for_booking();
    m_choices->SetSelection(is_blocked);
    const auto indian_toilet = v.is_indian_toilet();
    india_tolet->SetValue(indian_toilet);
    const auto server = v.is_server_room();
    is_server->SetValue(server);
    room_number = v.get_number();
}