add_executable(autoservice_tests
    test_car.cpp
)

target_link_libraries(autoservice_tests PRIVATE
    autoservice_lib
    gtest_main
)
