cmake_minimum_required(VERSION 3.27)


project(room_allocation)

#set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
#set(CMAKE_BUILD_TYPE debug)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++23")
set(CMAKE_BUILD_TYPE Debug)
#list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/OpenXLSX/cmake")
add_subdirectory(OpenXLSX)

#find_package(wxWidgets REQUIRED COMPONENTS net core base)
add_subdirectory(wxWidgets)



add_executable(room_allocation
	room_csv_file_parser.cpp
	Person.cxx
	# room_assignment_engine.cxx
	room_assignment_engine_v2.cxx
	main.cxx
	utility.cxx
	room_block_helper.cpp
	FileDialog.cpp
	room_config_dialog.cpp
	custom_info_dialog.cpp
	summary.cpp
	allotment_handler.cpp
	)
target_link_libraries(room_allocation 
PRIVATE OpenXLSX::OpenXLSX
wx::net wx::core wx::base)
#target_link_libraries(room_allocation ${wxWidgets_LIBRARIES})

set_property(TARGET room_allocation PROPERTY CXX_STANDARD 23)
	