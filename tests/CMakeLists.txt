option(ENABLE_COVERAGE "Enable coverage" OFF)


add_executable(
    unit_test

    test_packet.cpp
    test_packet_parser.cpp

    ../common/Packet.cpp
    ../common/PacketParser.cpp
)


target_include_directories(
    unit_test
    PRIVATE
    ../common
)


target_link_libraries(
    unit_test
    GTest::gtest_main
)


#
# Coverage
#
if(ENABLE_COVERAGE)

    target_compile_options(
        unit_test
        PRIVATE
        --coverage
    )


    target_link_options(
        unit_test
        PRIVATE
        --coverage
    )

endif()


include(GoogleTest)

gtest_discover_tests(unit_test)