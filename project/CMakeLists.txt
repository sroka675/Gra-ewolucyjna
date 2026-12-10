cmake_minimum_required(VERSION 3.13)

project(myapp)
set(PROJECT_ID myapp)

set(SOURCE_FILES
        ./src/definitions.cpp
        ./src/pathing.cpp
        ./src/controller.cpp
        ./src/simulation.cpp
        )

set(SOURCES_FILES_TESTS
        ./test/test_basictests.cpp
        ./test/test_example.cpp
        ./test/test_pathingtests.cpp
        ./test/test_controllertests.cpp
        ./test/test_simulationtests.cpp
        )

include(../SetCommonConfig.cmake)