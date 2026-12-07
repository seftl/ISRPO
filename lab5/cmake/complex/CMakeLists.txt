add_library(complex_numbers STATIC complex_number.cpp)
target_include_directories(complex_numbers PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_compile_features(complex_numbers PUBLIC cxx_std_17)
