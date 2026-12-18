cmake_minimum_required(VERSION 3.14)
project(CinemaTickets LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(cinema_lib STATIC
    src/Film.cpp src/FeatureFilm.cpp src/AnimatedFilm.cpp
    src/Ticket.cpp src/Session.cpp src/Cinema.cpp)
target_include_directories(cinema_lib PUBLIC include)

add_executable(cinema_app src/main.cpp)
target_link_libraries(cinema_app PRIVATE cinema_lib)

enable_testing()
add_executable(cinema_tests tests/test.cpp)
target_link_libraries(cinema_tests PRIVATE cinema_lib)
add_test(NAME cinema_tests COMMAND cinema_tests)
