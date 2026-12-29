cmake_minimum_required(VERSION 3.22.1)
project(werse_overlay LANGUAGES CXX)

add_library(werse_overlay SHARED
    math_engine.cpp
    inject_gate.cpp
    jni_bridge.cpp
)

target_include_directories(werse_overlay PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
find_library(log-lib log)
target_link_libraries(werse_overlay ${log-lib})
