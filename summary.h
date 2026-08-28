#pragma once
#include <wx/wx.h>
class ListView;

struct summary_data{
    std::string attending_male_count;
    std::string unattended_male;
    std::string total_chowki;
    std::string new_male;
    std::string old_male;
    std::string male_server_count;

};


class summary : public wxPanel
{
private:
    wxButton *m_attended_male;
    wxButton *unattended_male;
    wxButton *total_chowki;
    wxButton *new_male; 
    wxButton *old_male;;
    wxButton *male_server;
    ListView* m_view{nullptr};

    wxButton* set_button_and_label( std::string label_text, wxFlexGridSizer *gridSizer);
    void update_summary_data(summary_data const& v);

    void bind_buttons_click();

public:
    summary(wxWindow *parent, ListView* view);
    void do_update();

   
};