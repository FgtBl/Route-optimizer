find_package(GTest REQUIRED)

add_executable(
    route_optimizer_tests

    main.cpp

    graph_tests.cpp
    ga_tests.cpp
    opencl_tests.cpp
    integration_tests.cpp
)

target_link_libraries(
    route_optimizer_tests
    PRIVATE
    route_optimizer_core
    GTest::gtest
    GTest::gtest_main
)

add_test(
    NAME route_optimizer_tests
    COMMAND route_optimizer_tests
)