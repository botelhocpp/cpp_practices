cmake_minimum_required(VERSION 3.15)

project(sensors_threads)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Threads REQUIRED)

set(SOURCES
    src/Main.cpp
    src/Sensor.cpp
    src/SensorPressao.cpp
    src/SensorRadiacao.cpp
    src/SensorTemperatura.cpp
    src/SystemLogger.cpp
)

add_executable(${PROJECT_NAME} ${SOURCES})

target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/inc)

target_link_libraries(${PROJECT_NAME} PRIVATE Threads::Threads)