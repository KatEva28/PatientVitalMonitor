cmake_minimum_required(VERSION 3.20)
project(PatientVitalMonitor)

set(CMAKE_CXX_STANDARD 17)
add_executable(monitor src/main.cpp src/VitalMonitor.cpp)
target_include_directories(monitor PRIVATE include)
enable_testing()
