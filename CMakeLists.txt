cmake_minimum_required(VERSION 3.25)
project(MiniBacktester LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(backtest src/pnl.cpp src/simulator.cpp src/window_query.cpp src/sweep.cpp)
target_include_directories(backtest PUBLIC include)
target_compile_options(backtest PUBLIC -Wall -Wextra)

find_package(Threads REQUIRED)
target_link_libraries(backtest PUBLIC Threads::Threads)

add_executable(app src/main.cpp)
target_link_libraries(app PRIVATE backtest)

enable_testing()

add_executable(test_pnl tests/test_pnl.cpp)
target_link_libraries(test_pnl PRIVATE backtest)
add_test(NAME pnl COMMAND test_pnl)

add_executable(test_simulator tests/test_simulator.cpp)
target_link_libraries(test_simulator PRIVATE backtest)
add_test(NAME simulator COMMAND test_simulator)

add_executable(test_window_query tests/test_window_query.cpp)
target_link_libraries(test_window_query PRIVATE backtest)
add_test(NAME window_query COMMAND test_window_query)

add_executable(test_bounded_queue tests/test_bounded_queue.cpp)
target_link_libraries(test_bounded_queue PRIVATE backtest)
add_test(NAME bounded_queue COMMAND test_bounded_queue)
set_tests_properties(bounded_queue PROPERTIES TIMEOUT 20)

add_executable(test_sweep tests/test_sweep.cpp)
target_link_libraries(test_sweep PRIVATE backtest)
add_test(NAME sweep COMMAND test_sweep)
set_tests_properties(sweep PROPERTIES TIMEOUT 60)
