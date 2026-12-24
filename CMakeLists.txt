cmake_minimum_required(VERSION 3.25)
project(MiniBacktester LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(engine src/pnl.cpp)
target_include_directories(engine PUBLIC include)
target_compile_options(engine PUBLIC -Wall -Wextra)

add_executable(app src/main.cpp)
target_link_libraries(app PRIVATE engine)

enable_testing()
add_executable(test_pnl tests/test_pnl.cpp)
target_link_libraries(test_pnl PRIVATE engine)
add_test(NAME pnl COMMAND test_pnl)

