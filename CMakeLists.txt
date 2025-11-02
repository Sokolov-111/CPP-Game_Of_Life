cmake_minimum_required (VERSION 3.8)

project ("Game_Of_Life")

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(Game_Of_Life src/Game_Of_Life.cpp)

set_target_properties(Game_Of_Life PROPERTIES LINK_FLAGS "/SUBSYSTEM:CONSOLE")
# Подключить SDL
#find_package(SDL2 REQUIRED)
include_directories("C:/repos/Portfolio/Projects/Game_Of_Life/include")
link_directories("C:/repos/Portfolio/Projects/Game_Of_Life/lib")

target_link_libraries(Game_Of_Life SDL2main SDL2)


