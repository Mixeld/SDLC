cmake_minimum_required(VERSION 3.20)
project(aggregator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(aggregator_core
    src/alert.cpp
    src/alert_repository.cpp
    src/alert_service.cpp
    src/event_log.cpp
    src/normalizer.cpp
    src/severity_engine.cpp
    src/source_adapter.cpp
    src/source_health_monitor.cpp
)
target_include_directories(aggregator_core PUBLIC include)

add_executable(aggregator_cli src/main.cpp)
target_link_libraries(aggregator_cli PRIVATE aggregator_core)

enable_testing()
add_executable(aggregator_tests tests/test_core.cpp)
target_link_libraries(aggregator_tests PRIVATE aggregator_core)
add_test(NAME aggregator_core_tests COMMAND aggregator_tests)
