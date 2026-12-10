
find_package(GTest REQUIRED)

add_executable(test_flash_timestamp
    test_flash_timestamp.cpp
)

target_link_libraries(test_flash_timestamp
    PRIVATE
        flash_timestamp
        GTest::gtest
        GTest::gtest_main
)

if(ENABLE_COVERAGE)
    enable_coverage(test_flash_timestamp)
endif()
