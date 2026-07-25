cmake_minimum_required(VERSION 3.27)


project(room_allocation)

#set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
#set(CMAKE_BUILD_TYPE debug)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++20")
set(CMAKE_BUILD_TYPE Debug)

add_executable(room_allocation
	Person.cxx
	main.cxx
	
	)

set_property(TARGET room_allocation PROPERTY CXX_STANDARD 20)
	