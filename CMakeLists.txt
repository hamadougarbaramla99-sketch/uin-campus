cmake_minimum_required(VERSION 3.25)
project(UINCampus
VERSION 0.1.0
DESCRIPTION "Systeme de gestion academique de l'UIN"
LANGUAGES CXX)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
option(UIN_ACTIVER_SANITIZERS "Activer AddressSanitizer et UBSan" OFF)
# ---------------------------------------------------------------
# Options communes a toutes les cibles
# ---------------------------------------------------------------
add_library(uincampus_options INTERFACE)
target_compile_features(uincampus_options INTERFACE cxx_std_23)
if(MSVC)
target_compile_options(uincampus_options INTERFACE /W4 /permissive-)
else()
target_compile_options(uincampus_options INTERFACE
-Wall -Wextra -Wpedantic -Wshadow -Wconversion)
endif()
if(UIN_ACTIVER_SANITIZERS AND NOT MSVC)
target_compile_options(uincampus_options INTERFACE
-fsanitize=address,undefined -fno-omit-frame-pointer)
target_link_options(uincampus_options INTERFACE
-fsanitize=address,undefined)
endif()
#---------------------------------------------------------------
# Bibliotheque metier
# ---------------------------------------------------------------
add_library(uincampus_core
src/version.cpp
src/regles.cpp
src/saisie.cpp
src/calculs.cpp
src/note.cpp
src/ue.cpp
src/personne.cpp
src/enseignant.cpp
src/administratif.cpp
src/etudiant.cpp
src/evaluation.cpp)

target_include_directories(uincampus_core PUBLIC ${PROJECT_SOURCE_DIR}/include)
target_compile_definitions(uincampus_core PRIVATE UIN_VERSION="${PROJECT_VERSION}")
target_link_libraries(uincampus_core PRIVATE uincampus_options)
# ---------------------------------------------------------------
# Application
# ---------------------------------------------------------------
add_executable(uin-campus app/main.cpp)
target_link_libraries(uin-campus PRIVATE uincampus_core uincampus_options)
add_executable(carnet app/carnet.cpp)
target_link_libraries(carnet PRIVATE uincampus_core uincampus_options)
add_executable(tableau app/tableau.cpp)
target_compile_options(tableau PRIVATE -fsanitize=address,undefined -g)
target_link_options(tableau PRIVATE -fsanitize=address,undefined)
target_compile_features(tableau PRIVATE cxx_std_23)
add_executable(vecteur app/vecteur.cpp)
target_compile_features(vecteur PRIVATE cxx_std_23)
target_compile_options(vecteur PRIVATE -fsanitize=address,undefined -g)
target_link_options(vecteur PRIVATE -fsanitize=address,undefined)
add_executable(carte_demo app/carte_demo.cpp app/carte_campus.cpp)
target_link_libraries(carte_demo PRIVATE uincampus_options)
add_executable(tp8_demo app/tp8_demo.cpp)
target_link_libraries(tp8_demo PRIVATE uincampus_options)
add_executable(tp8_exceptions app/tp8_exceptions.cpp)
target_link_libraries(tp8_exceptions PRIVATE uincampus_options)
add_executable(tp8_vector app/tp8_vector.cpp)
target_link_libraries(tp8_vector PRIVATE uincampus_options)
add_executable(tp12_losange app/tp12_losange.cpp)
target_link_libraries(tp12_losange PRIVATE uincampus_options)
add_executable(tp12_composition app/tp12_composition.cpp)
target_link_libraries(tp12_composition PRIVATE uincampus_options)
add_executable(tp13_notifications app/tp13_notifications.cpp app/notificateur.cpp)
target_link_libraries(tp13_notifications PRIVATE uincampus_options)
