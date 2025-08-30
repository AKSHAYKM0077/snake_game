cmake_minimum_required(VERSION 3.10)
project(SnakeGameGUI)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find SFML
find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)

# Create executable
add_executable(SnakeGameGUI SnakeGameGUI.cpp)

# Link SFML libraries
target_link_libraries(SnakeGameGUI sfml-graphics sfml-window sfml-system)

# Set compiler flags for Windows
if(WIN32)
    target_compile_definitions(SnakeGameGUI PRIVATE SFML_STATIC)
endif()

# Copy SFML DLLs to output directory on Windows (if using dynamic linking)
if(WIN32 AND NOT SFML_STATIC_LIBRARIES)
    add_custom_command(TARGET SnakeGameGUI POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:sfml-graphics>
        $<TARGET_FILE_DIR:SnakeGameGUI>
    )
    add_custom_command(TARGET SnakeGameGUI POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:sfml-window>
        $<TARGET_FILE_DIR:SnakeGameGUI>
    )
    add_custom_command(TARGET SnakeGameGUI POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:sfml-system>
        $<TARGET_FILE_DIR:SnakeGameGUI>
    )
endif() 