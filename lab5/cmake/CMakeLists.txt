cmake_minimum_required(VERSION 3.24)
project(ISRPOLab5 LANGUAGES CXX)

include(CTest)
add_subdirectory(complex)
add_subdirectory(example)

option(BUILD_FACE_DEMO "Build the OpenCV face detection example" OFF)
if(BUILD_FACE_DEMO)
    add_subdirectory(faces)
endif()
