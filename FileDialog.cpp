#include <string>
#include "room_block_helper.h"
#include <wx/filedlg.h>
#include <wx/wfstream.h>
#include "wx/grid.h"



 wxGrid* create_grid(wxWindow *parent, std::vector<Person> const& persons){
     wxGrid* grid = new wxGrid(parent, wxID_ANY);

    // Then we call CreateGrid to set the dimensions of the grid
    // (100 rows and 10 columns in this example)
    
     grid->CreateGrid(persons.size(), 6);
  
    
    grid->SetColLabelValue(0, "Name");
    grid->SetColLabelValue(1, "Gender");
    grid->SetColLabelValue(2, "Age");
    grid->SetColLabelValue(3, "City");
    grid->SetColLabelValue(4, "State");
    grid->SetColLabelValue(5, "Conf No");
    for(int i = 0; i < persons.size(); i++){                            
        grid->SetCellValue(i, 0, persons[i].get_name());
        grid->SetCellValue(i, 1, persons[i].is_male() ? "Male" : "Female");
        grid->SetCellValue(i, 2, std::to_string(persons[i].get_age()));
        // grid->SetCellValue(i, 3, persons[i].get_city());
        // grid->SetCellValue(i, 4, persons[i].get_state());
        // grid->SetCellValue(i, 5, persons[i].get_conf_no());          
    }

    return grid;
}


std::vector<Person> read_persons(){
    wxFileDialog
        openFileDialog(nullptr, _("Open excel file"), "", "",
                       "XYZ files (*.xlsx)|*.xlsx", wxFD_OPEN|wxFD_FILE_MUST_EXIST);
 
    if (openFileDialog.ShowModal() == wxID_CANCEL)
        return std::vector<Person>();     // the user changed idea...
    
    const auto path = openFileDialog.GetPath();
    const auto persons = generate_total_person(openFileDialog.GetPath().ToStdString());
    return persons;
}

wxGrid* openFile(wxWindow *parent){
     wxFileDialog
        openFileDialog(nullptr, _("Open excel file"), "", "",
                       "XYZ files (*.xlsx)|*.xlsx", wxFD_OPEN|wxFD_FILE_MUST_EXIST);
 
    if (openFileDialog.ShowModal() == wxID_CANCEL)
        return nullptr;     // the user changed idea...
    
    const auto path = openFileDialog.GetPath();
    const auto persons = generate_total_person(openFileDialog.GetPath().ToStdString());
    return create_grid(parent, persons);
    // proceed loading the file chosen by the user;
    // this can be done with e.g. wxWidgets input streams:
    //wxLogError("Cannot open file '%s'.", openFileDialog.GetPath());
   // return true;
    // wxFileInputStream input_stream(openFileDialog.GetPath());
    // if (!input_stream.IsOk())
    // {
    //     wxLogError("Cannot open file '%s'.", openFileDialog.GetPath());
    //     return;
    // }
 

}