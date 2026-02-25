cmake_minimum_required(VERSION 3.15)
project(AUDIOFILTER )

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


add_subdirectory(lib/aquila)

add_executable(DSP src/main.cpp )

target_link_libraries(DSP PRIVATE Aquila)

add_executable(filter src/filter.cpp)

target_link_libraries(filter PRIVATE Aquila)

target_include_directories(filter PRIVATE 
    ${CMAKE_CURRENT_SOURCE_DIR}/lib/aquila)

add_executable(test test_aquila.cpp)

add_executable(test_mp3 src/test_mp3.cpp)
target_link_libraries(test_mp3 PRIVATE Aquila)

target_include_directories(test_mp3 PRIVATE 
    ${CMAKE_CURRENT_SOURCE_DIR}/minimp3
    ${CMAKE_CURRENT_SOURCE_DIR}/lib/aquila)