find_package(OpenCV 4 REQUIRED COMPONENTS core imgproc imgcodecs objdetect)

add_executable(face_demo main.cpp)
target_compile_features(face_demo PRIVATE cxx_std_17)
target_include_directories(face_demo PRIVATE ${OpenCV_INCLUDE_DIRS})
target_link_libraries(face_demo PRIVATE ${OpenCV_LIBS})
