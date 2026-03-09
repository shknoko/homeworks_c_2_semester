cmake_minimum_required(VERSION 3.15)
get_filename_component(FOLDER_NAME ${CMAKE_CURRENT_SOURCE_DIR} NAME)
project(${FOLDER_NAME})

if(CMAKE_PROJECT_NAME STREQUAL PROJECT_NAME)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/bin)
    set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/lib)
    set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/lib)
    enable_testing()
endif()

add_library(parser src/parser.c)

add_executable(${PROJECT_NAME} src/main.c)
target_link_libraries(${PROJECT_NAME} parser)
add_definitions(-D_GNU_SOURCE)

add_executable(tests tests/tests.c)
target_link_libraries(tests parser)
add_test(NAME tests COMMAND tests)
