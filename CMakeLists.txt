cmake_minimum_required(VERSION 3.16)
project(CourseVelo LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
if(MSVC)
    add_compile_options(/utf-8 /W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

add_library(logique src/Partie.cpp src/Circuit.cpp)
target_include_directories(logique PUBLIC src)
if(MSVC)
    if(NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
        message(FATAL_ERROR "Choisir x64 pour utiliser la version SFML fournie.")
    endif()
    target_compile_definitions(logique PUBLIC SFML_STATIC)
    target_include_directories(logique SYSTEM PUBLIC SFML/include)
    target_link_directories(logique PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/SFML/lib")
    target_link_libraries(logique PUBLIC
        optimized sfml-graphics-s debug sfml-graphics-s-d
        optimized sfml-window-s debug sfml-window-s-d
        optimized sfml-system-s debug sfml-system-s-d
        freetype opengl32 winmm gdi32)
else()
    find_package(SFML 2.6 COMPONENTS graphics window system REQUIRED)
    target_link_libraries(logique PUBLIC sfml-graphics sfml-window sfml-system)
endif()

add_executable(CourseVelo src/main.cpp src/Affichage.cpp)
target_link_libraries(CourseVelo PRIVATE logique)
add_custom_command(TARGET CourseVelo POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/ressources" "$<TARGET_FILE_DIR:CourseVelo>/ressources")
include(CTest)
if(BUILD_TESTING)
    add_executable(TestsCourse tests/tests.cpp)
    target_link_libraries(TestsCourse PRIVATE logique)
    add_test(NAME circuits COMMAND TestsCourse)
endif()
