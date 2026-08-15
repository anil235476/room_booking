#pragma once
#include <wx/wx.h>
#include "wx/grid.h"
#include "person.h"
#include <vector>

wxGrid* openFile(wxWindow *parent);
std::vector<Person> read_persons();