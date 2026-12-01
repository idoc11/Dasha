cmake_minimum_required(VERSION 3.16)
project(MetricsLab CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# исходная версия
add_executable(metrics_lab
    src/main.cpp src/Application.cpp src/DataProcessor.cpp
    src/Validator.cpp src/Reporter.cpp)

# версия после рефакторинга (заменены DataProcessor.cpp и Reporter.cpp)
add_executable(metrics_lab_refactored
    src/main.cpp src/Application.cpp src/Validator.cpp
    refactored/DataProcessor.cpp refactored/Reporter.cpp)
target_include_directories(metrics_lab_refactored PRIVATE src)
