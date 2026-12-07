add_executable(complex_demo main.cpp)
target_link_libraries(complex_demo PRIVATE complex_numbers)

if(BUILD_TESTING)
    add_test(NAME complex_operations COMMAND complex_demo)
endif()
