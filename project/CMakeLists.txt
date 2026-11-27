cmake_minimum_required(VERSION 3.13)

project(myapp)
set(PROJECT_ID myapp)

set(SOURCE_FILES
        ./src/definitions.cpp
        )

set(SOURCES_FILES_TESTS
        ./test/test_basictests.cpp
        ./test/test_example.cpp
        )

include(../SetCommonConfig.cmake)
