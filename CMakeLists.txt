cmake_minimum_required(VERSION 3.10)
project(raytracer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#la je cherche les packages
find_package(Threads REQUIRED)
find_package(PkgConfig REQUIRED)
pkg_check_modules(LIBCONFIG++ REQUIRED libconfig++)
include_directories(${LIBCONFIG++_INCLUDE_DIRS})
link_directories(${LIBCONFIG++_LIBRARY_DIRS})
find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)

#repo d'inclusion
include_directories(${CMAKE_SOURCE_DIR}/include)
include_directories(${CMAKE_SOURCE_DIR}/src)

#fichier source
file(GLOB_RECURSE SOURCES "src/*.cpp")

#exec principal
add_executable(raytracer ${SOURCES})

#lib a lier
target_link_libraries(raytracer 
    Threads::Threads
    ${LIBCONFIG++_LIBRARIES}
    sfml-graphics
    sfml-window
    sfml-system
)

# Création du répertoire plugins
file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}/plugins)

# Copie des scènes dans le répertoire de build
file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}/scenes)
file(GLOB SCENE_FILES "scenes/*.cfg")
foreach(SCENE_FILE ${SCENE_FILES})
    file(COPY ${SCENE_FILE} DESTINATION ${CMAKE_BINARY_DIR}/scenes)
endforeach()
