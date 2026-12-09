
find_package(GTest REQUIRED)

add_executable(test_access_record
    test_access_record.cpp
)

target_link_libraries(test_access_record
    PRIVATE
        access_record
        GTest::gtest
        GTest::gtest_main
)
