#pragma once
#include <wx/wx.h>
#include "room.h"
class room_config_dialog : public wxDialog {

public:
    room_config_dialog(wxWindow* parent, wxWindowID id, const wxString& title, wxArrayString, int selection);
    void set_config(const Room& v);
    Room get_config() const;
private:
    wxChoice* m_choices;
    
    wxCheckBox* india_tolet;
    wxCheckBox* is_server;
   
    wxBoxSizer* sizer;
    int room_number;
};