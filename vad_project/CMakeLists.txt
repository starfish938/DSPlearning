cmake_minimum_required(VERSION 3.15)
project(VAD_PROJECT)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


add_executable(test 
    src/test_fft.cpp 
     )

target_include_directories(test PRIVATE 
    ${CMAKE_CURRENT_SOURCE_DIR}/include)


add_executable(read src/read_wav.cpp )

target_include_directories(read PRIVATE 
    ${CMAKE_CURRENT_SOURCE_DIR}/include)


add_executable(vad src/vad_main.cpp )

target_include_directories(vad PRIVATE 
    ${CMAKE_CURRENT_SOURCE_DIR}/include)