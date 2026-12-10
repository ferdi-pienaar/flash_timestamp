add_executable(flash_timestamp_example
    flash_timestamp_example.cpp
    periodic.cpp
    user_interface.cpp)

target_link_libraries(flash_timestamp_example
    PRIVATE flash_timestamp)
