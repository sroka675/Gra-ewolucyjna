cmake_minimum_required(VERSION 3.13)

project(myapp)
set(PROJECT_ID myapp)

set(SOURCE_FILES
        ./src/definitions.cpp
        ./src/assureconditions.cpp
        ./src/boardvariables.cpp
        ./src/movementcosts.cpp
        ./src/pathing.cpp
        ./src/controller.cpp
        ./src/simulation.cpp
        ./src/displayresult.cpp
        ./src/createlevels.cpp
        ./src/displaysimulation.cpp
        ./src/setboard.cpp
        )

set(SOURCES_FILES_TESTS
        ./test/test_basictests.cpp
        ./test/test_example.cpp
        ./test/test_pathingtests.cpp
        ./test/test_controllertests.cpp
        ./test/test_simulationtests.cpp
        ./test/test_boardvariables.cpp
        ./test/test_chosenpath.cpp
        ./test/test_movementcosts.cpp
        ./test/test_gamestates.cpp
        )

include(../SetCommonConfig.cmake)

find_package(Qt6 COMPONENTS Widgets QUIET)

if(Qt6_FOUND)
    set(CMAKE_AUTOMOC ON)
    add_executable(myapp_gui
        ./src/gui_main.cpp
        ./src/mainwindow.cpp
        ./include/mainwindow.hpp
        ${SOURCE_FILES}
    )
    target_include_directories(myapp_gui PRIVATE ./include)
    target_link_libraries(myapp_gui PRIVATE Qt6::Widgets)
    message(STATUS "Znaleziono Qt6 - zostanie zbudowany cel myapp_gui.")
else()
    message(STATUS "Brak Qt6 - budowanie tylko logiki i testow.")
endif()