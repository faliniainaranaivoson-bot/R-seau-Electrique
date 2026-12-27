cmake_minimum_required(VERSION 3.20)
project(reseau_electrique CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Pour configurer SFML via vcpkg sous Windows :
# cmake -DCMAKE_TOOLCHAIN_FILE=<path>/vcpkg/scripts/buildsystems/vcpkg.cmake ..
find_package(SFML 2.6 COMPONENTS graphics window system REQUIRED)

file(GLOB_RECURSE SOURCES
    "commun/cpp/*.cpp"
    "noeuds/cpp/*.cpp"
    "reseau/cpp/*.cpp"
    "strategies/cpp/*.cpp"
    "simulation/cpp/*.cpp"
    "main.cpp"
)

add_executable(${PROJECT_NAME} ${SOURCES})

target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_SOURCE_DIR})

target_link_libraries(${PROJECT_NAME}
    PRIVATE sfml-graphics sfml-window sfml-system
)
