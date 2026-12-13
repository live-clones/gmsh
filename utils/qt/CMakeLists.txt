cmake_minimum_required(VERSION 3.16 FATAL_ERROR)

project(qtgmsh CXX)

set(CMAKE_CXX_STANDARD 17)

find_package(Qt6 REQUIRED COMPONENTS Widgets OpenGLWidgets)

find_library(GMSH_LIB gmsh)
if(NOT GMSH_LIB)
  message(FATAL_ERROR "Could not find libgmsh")
endif()

find_path(GMSH_INC gmsh.h)
if(NOT GMSH_INC)
  message(FATAL_ERROR "Could not find gmsh.h")
endif()

include_directories(${GMSH_INC})

add_executable(qtgmsh Main.cpp)
target_link_libraries(qtgmsh ${GMSH_LIB} Qt6::Widgets Qt6::OpenGLWidgets)
