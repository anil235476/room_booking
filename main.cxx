// Start of wxWidgets "Hello World" Program
#include <wx/wx.h>
#include "FileDialog.h"
#include <memory>
#include "wx/grid.h"
#include <wx/notebook.h> // Required header for wxNotebook

#include "listview.h" 
#include "room_grid.h"
#include "rooms_csv_file_parser.h"
#include <ranges>
#include <wx/msgdlg.h>
#include "custom_info_dialog.h"



void check_and_confirm_previous_existing_data(wxWindow* parent){
     //check allotment file if exists
    if(util::is_old_allotment_records_exists()){
        wxMessageDialog  dlg(parent, "Old Data Exists! Reset it?", "Reset Data", wxYES_NO|wxICON_WARNING);
        auto const res = dlg.ShowModal();
        if(res == wxID_YES){
            //reset data now
            std::println("resetting yes clicked ");
            util::clean_old_allotment_records();
        }
    }
}

class MyApp : public wxApp
{
public:
    bool OnInit() override;
};
 
wxIMPLEMENT_APP(MyApp);
 
class MyFrame : public wxFrame
{
public:
    MyFrame();
 
private:
    void OnExit(wxCommandEvent& event);
    void OnAbout(wxCommandEvent& event);
    void OnOpen(wxCommandEvent& event);
    void OnAdd(wxCommandEvent& event);
    void OnSaveToFile(wxThreadEvent& event);
    void ResetSetting(wxCommandEvent& event);
      
    std::unique_ptr<wxGrid> m_grid;
    wxPanel* mainPanel;
    std::unique_ptr<ListView> m_listView;
    std::unique_ptr<room_grid> m_rooms_view;
    //allotment_handler m_allotmentHandler; //may be we need to move it room ui only
    std::shared_ptr<allotment_handler> m_allotmentHandler = std::make_shared<allotment_handler>();
    std::shared_ptr<RoomAllotmentEngine> m_roomAllotmentEngine = std::make_shared<RoomAllotmentEngine>(generate_block_wise_room());
    wxPanel *tabOne;
};
 
enum
{
    ID_Load_files = 1,
    ID_Reset = 3,
    ID_About = 2,
    ID_ADD = 4,
};
 
bool MyApp::OnInit()
{
    
    check_and_confirm_previous_existing_data(nullptr);
    
    MyFrame *frame = new MyFrame();
    frame->Show(true);
    return true;
}

void print_alloted_persons(std::shared_ptr<allotment_handler> allotment ){
    //FIXME: need to make it under debug flag
    for(const auto& [room_no, persons]: allotment->get_alloted_persons()){
        std::println("alloted person - room {0}, name -{1}, ", room_no, persons.get_name() );
    }
}

void pre_fill_room_view(std::shared_ptr<allotment_handler> allotment, room_grid* room_view){
    for(const auto& [room_no, person]: allotment->get_alloted_persons()){
        room_view->assign_room(room_no, person.get_name());
    }
}

MyFrame::MyFrame()
    : wxFrame(nullptr, wxID_ANY, "Hello World", wxDefaultPosition, wxSize(800, 600))
{

    assert(parse_file().size() == 9);

    print_alloted_persons(this->m_allotmentHandler);

    // 1. Create a root panel to properly handle background color and layout
    mainPanel = new wxPanel(this, wxID_ANY);

    // 2. Instantiate the wxNotebook control
    wxNotebook *notebook = new wxNotebook(mainPanel, wxID_ANY);

    // 3. Create the first tab page content
    tabOne = new wxPanel(notebook, wxID_ANY);
    // wxStaticText* text1 = new wxStaticText(tabOne, wxID_ANY, "Welcome to Tab 1!", wxPoint(20, 20));
    m_listView = std::make_unique<ListView>(tabOne, wxID_ANY, wxDefaultPosition, wxSize(400, 300));
    m_listView->register_room_allotment_engine(m_roomAllotmentEngine, m_allotmentHandler);
    // 4. Create the second tab page content
    wxPanel *tabTwo = new wxPanel(notebook, wxID_ANY);
    const auto rooms_config = room_config_parser();
    assert(rooms_config.size() > 0);
    for(const auto& i : rooms_config){
        std::println("{}",i.to_string());
    }
    

   
    m_roomAllotmentEngine->config_rooms(rooms_config);
     std::println("room config {}, blocked in engine {}", 
        rooms_config.size(), m_roomAllotmentEngine->get_blocked_room().size());
    
    m_rooms_view = std::make_unique<room_grid>(tabTwo, parse_file(), m_roomAllotmentEngine);
    pre_fill_room_view(this->m_allotmentHandler, m_rooms_view.get());
    // wxStaticText* text2 = new wxStaticText(tabTwo, wxID_ANY, "Welcome to Tab 2!", wxPoint(20, 20));

    // 5. Insert pages into the notebook container
    notebook->AddPage(tabOne, "Student List");
    notebook->AddPage(tabTwo, "Room Allotment chart");

    // 6. Automatically scale the notebook to fit the parent container via Sizers
    wxBoxSizer *mainSizer = new wxBoxSizer(wxVERTICAL);
    mainSizer->Add(notebook, 1, wxEXPAND | wxALL, 10);
    mainPanel->SetSizer(mainSizer);

    wxMenu *menuFile = new wxMenu;
    menuFile->Append(ID_Load_files, "&Load File\tCtrl-L", "Load excel file");
    menuFile->Append(ID_ADD, "&Add", "Manual Add");
    menuFile->Append(ID_Reset, "&Reset", "Reset all the setting");


    menuFile->AppendSeparator();
    menuFile->Append(wxID_EXIT);

    wxMenu *menuHelp = new wxMenu;
    menuHelp->Append(ID_About, "&About...\tCtrl-A", "About Hello World");

    wxMenuBar *menuBar = new wxMenuBar;
    menuBar->Append(menuFile, "&File");
    menuBar->Append(menuHelp, "&Help");

    SetMenuBar(menuBar);

    CreateStatusBar();
    SetStatusText("Welcome to wxWidgets!");

    Bind(wxEVT_MENU, &MyFrame::OnOpen, this, ID_Load_files);
    Bind(wxEVT_MENU, &MyFrame::OnAdd, this, ID_ADD);
    Bind(wxEVT_MENU, &MyFrame::ResetSetting, this, ID_Reset);
    Bind(wxEVT_MENU, &MyFrame::OnAbout, this, ID_About);
    Bind(wxEVT_MENU, &MyFrame::OnExit, this, wxID_EXIT);

    Bind(wxEVT_THREAD, [this](wxThreadEvent &event){
        //it is receivd to add the student in the list
        std::println("event recevdd from thread ");
        const auto v = event.GetInt();
        assert(v == 0);
        const auto person = event.GetPayload<alloted_person>();
        assert(!person.is_room_alloted());
        m_listView->update_person_list( person);
        //FIxME: need to check for allotmentEngine update
    });

    // this even come from info_panel UI
    tabOne->Bind(wxEVT_THREAD, [this](wxThreadEvent &event)
                 {
                //const auto alloted_person =  this->m_infoPanel->get_saved_info();
                const auto v = event.GetInt();
                std::println("int receveid from thread event {}", v);
                const auto person = event.GetPayload<alloted_person>();
                if(v == 1){
                    if(this->m_allotmentHandler->unallot_room(person)){
                        this->m_roomAllotmentEngine->unassigned_room( person.room_number);
                        this->m_rooms_view->assign_room(person.room_number, person.get_name(), true);
                        auto v = alloted_person{person};
                        v.room_number = -1;
                        m_listView->update_person_list( v);
                    }
                     
                }else{
                if(this->m_allotmentHandler->allot_room(person)){
                    this->m_roomAllotmentEngine->assign_room(person, person.room_number);
                    this->m_rooms_view->assign_room(person.room_number, person.get_name());
                   
                   
                }
                 m_listView->update_person_list(person);
                
                }
               wxMessageBox(person.get_name(), "Success", wxOK | wxICON_INFORMATION, this);
               
                 });

}

void MyFrame::OnExit(wxCommandEvent& event)
{
    Close(true);
}
 
void MyFrame::OnAbout(wxCommandEvent& event)
{
    //this->OnOpen(event);
    wxMessageBox("Load excell file to view and alocate rooms", "About Hello World", wxOK | wxICON_INFORMATION);
                 
}
 

void MyFrame::OnAdd(wxCommandEvent& WXUNUSED(event)){
    CustomDialog dlg(this, wxID_ANY, wxT("Add Student"), std::vector<Room>{});
    int result = dlg.ShowModal();

}

//TODO make it configurable to load male female and without confirm
void MyFrame::OnOpen(wxCommandEvent& WXUNUSED(event)){
    const auto persons = read_persons(); 
    //only male and confirmed
    const auto male_confirmed = persons | std::views::filter([](const Person &p){
        return p.is_male() && !p.get_conf_no().empty();
    }) | std::ranges::to<std::vector<Person>>();
   m_roomAllotmentEngine->pre_allocate_rooms(male_confirmed);
    for(const auto& [key, v]:m_allotmentHandler->get_alloted_persons()){
        m_roomAllotmentEngine->assign_room(v, key);
    }
    m_listView->populateListView(m_allotmentHandler->updated_with_alloted_person(male_confirmed)); 
}

void MyFrame::ResetSetting(wxCommandEvent& WXUNUSED(event)){
 //open the dialog box for asking the things which required to be reset
    std::println("resetting ");
  	wxMessageDialog  dlg(this, "All data of allotment will be removed from application", "Reset Data", wxYES_NO|wxICON_WARNING);
    auto const res = dlg.ShowModal();
    if(res == wxID_YES){
        //reset data now
        std::println("resetting yes clicked ");
    }
 
}
