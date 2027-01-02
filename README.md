# Réseau électrique

Simulation d'un réseau électrique avec visualisation SFML.
Projet de Conception Orientée Objet — Master Info.

## Description
TODO

## Prérequis
- Windows 10/11
- CMake ≥ 3.20
- SFML 2.6 (installable via vcpkg : `vcpkg install sfml`)
- Visual Studio 2022 ou MinGW

## Compilation
mkdir build
cd build
cmake ..
cmake --build .

## Structure du projet

reseau-electrique/
├── CMakeLists.txt       configuration de la compilation
├── README.md            ce fichier
├── .gitignore           exclusions Git
├── main.cpp             point d'entrée du programme
├── commun/              briques génériques (templates Quantity, DynamicArray)
│   ├── hpp/             en-têtes des templates (.hpp)
│   └── cpp/             vide (templates uniquement)
├── noeuds/              hiérarchie Node et ses dérivées
│   ├── hpp/             déclarations des classes (.hpp)
│   └── cpp/             implémentations (.cpp)
├── reseau/              infrastructure physique (Line, Grid)
│   ├── hpp/             déclarations des classes (.hpp)
│   └── cpp/             implémentations (.cpp)
├── strategies/          patron Strategy (DispatchStrategy, SheddingPolicy)
│   ├── hpp/             déclarations des classes (.hpp)
│   └── cpp/             implémentations (.cpp)
├── simulation/          orchestration (Simulation, Scenario, Report)
│   ├── hpp/             déclarations des classes (.hpp)
│   └── cpp/             implémentations (.cpp)
├── test/                tests des classes terminées, un fichier par classe
└── assets/              polices SFML, images

## Choix de conception
TODO
