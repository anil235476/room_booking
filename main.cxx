// Start of wxWidgets "Hello World" Program
#include <wx/wx.h>
#include "FileDialog.h"
#include <memory>
#include "wx/grid.h"
#include <wx/notebook.h> // Required header for wxNotebook

#include "listview.h" 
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
    std::unique_ptr<wxGrid> m_grid;
    wxPanel* m_panel;
    std::unique_ptr<ListView> m_listView;
};
 
enum
{
    ID_Load_files = 1,
    ID_About = 2
};
 
bool MyApp::OnInit()
{
    MyFrame *frame = new MyFrame();
    frame->Show(true);
    return true;
}
 
MyFrame::MyFrame()
    : wxFrame(nullptr, wxID_ANY, "Hello World")
{


    // 1. Create a root panel to properly handle background color and layout
        wxPanel* mainPanel = new wxPanel(this, wxID_ANY);

        // 2. Instantiate the wxNotebook control
        wxNotebook* notebook = new wxNotebook(mainPanel, wxID_ANY);

        // 3. Create the first tab page content
        wxPanel* tabOne = new wxPanel(notebook, wxID_ANY);
       // wxStaticText* text1 = new wxStaticText(tabOne, wxID_ANY, "Welcome to Tab 1!", wxPoint(20, 20));
        m_listView = std::make_unique<ListView>(tabOne, wxID_ANY, wxDefaultPosition, wxSize(400, 300));
        // 4. Create the second tab page content
        wxPanel* tabTwo = new wxPanel(notebook, wxID_ANY);
        wxStaticText* text2 = new wxStaticText(tabTwo, wxID_ANY, "Welcome to Tab 2!", wxPoint(20, 20));

        // 5. Insert pages into the notebook container
        notebook->AddPage(tabOne, "Student List");
        notebook->AddPage(tabTwo, "Advanced Settings");

        // 6. Automatically scale the notebook to fit the parent container via Sizers
        wxBoxSizer* mainSizer = new wxBoxSizer(wxVERTICAL);
        mainSizer->Add(notebook, 1, wxEXPAND | wxALL, 10);
        mainPanel->SetSizer(mainSizer);

    
    wxMenu *menuFile = new wxMenu;
    menuFile->Append(ID_Load_files, "&Load File\tCtrl-L", "Load excel file");
                     
    menuFile->AppendSeparator();
    menuFile->Append(wxID_EXIT);
 
    wxMenu *menuHelp = new wxMenu;
    menuHelp->Append(ID_About, "&About...\tCtrl-A", "About Hello World");
 
    wxMenuBar *menuBar = new wxMenuBar;
    menuBar->Append(menuFile, "&File");
    menuBar->Append(menuHelp, "&Help");
 
    SetMenuBar( menuBar );
 
    CreateStatusBar();
    SetStatusText("Welcome to wxWidgets!");
 
    Bind(wxEVT_MENU, &MyFrame::OnOpen, this, ID_Load_files);
    Bind(wxEVT_MENU, &MyFrame::OnAbout, this, ID_About);
    Bind(wxEVT_MENU, &MyFrame::OnExit, this, wxID_EXIT);

    // wxPanel* panel = new wxPanel(this, wxID_ANY, wxDefaultPosition, wxSize(200, 100));
    // panel->SetBackgroundColour(wxColour(100, 100, 200));


    //  wxSizer* sizer = new wxBoxSizer(wxVERTICAL);
    // // wxButton* aboutBtn = new wxButton(this, wxID_ANY, "Open File...");
    // // aboutBtn->Bind(wxEVT_BUTTON, &MyFrame::OnOpen, this);
    // sizer->Add(panel, 1, wxEXPAND | wxALL, 5);

    // wxPanel* panel_bottom = new wxPanel(this, wxID_ANY, wxDefaultPosition, wxSize(200, 100));
    // panel_bottom->SetBackgroundColour(wxColour(100, 200, 100));
    // sizer->Add(panel_bottom, 2, wxEXPAND | wxALL, 5);
    // wxGridSizer* gridSizer = new wxGridSizer(1, 1, 0, 0);
    // this->SetSizerAndFit(sizer);
    // m_panel = panel;

   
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
 

void MyFrame::OnOpen(wxCommandEvent& WXUNUSED(event))
{
    const auto persons = read_persons();
    m_listView->populateListView(persons);
    // m_grid.reset(openFile(m_panel));
    //Centre();
    
}