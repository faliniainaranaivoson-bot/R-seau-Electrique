cmake_minimum_required(VERSION 3.28)
project(reseau_electrique CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# SFML 3 est téléchargée et compilée automatiquement : rien à installer.
# La première fois est longue (plusieurs minutes), ensuite c'est rapide.
include(FetchContent)
set(FETCHCONTENT_QUIET OFF)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.1.0
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM)
FetchContent_MakeAvailable(SFML)

file(GLOB_RECURSE SOURCES
    "commun/cpp/*.cpp"
    "noeuds/cpp/*.cpp"
    "reseau/cpp/*.cpp"
    "strategies/cpp/*.cpp"
    "simulation/cpp/*.cpp"
    "interface/cpp/*.cpp"
)

# Toutes les classes du projet, partagées par les deux programmes
add_library(simulateur STATIC ${SOURCES})
target_include_directories(simulateur PUBLIC ${CMAKE_SOURCE_DIR})
target_link_libraries(simulateur PUBLIC SFML::Graphics)

# Programme principal
add_executable(${PROJECT_NAME} main.cpp)
target_link_libraries(${PROJECT_NAME} PRIVATE simulateur)

# Démonstration de l'affichage
add_executable(demo_vue demo_vue.cpp)
target_link_libraries(demo_vue PRIVATE simulateur)
