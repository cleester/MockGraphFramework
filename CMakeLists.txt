cmake_minimum_required(VERSION 3.16)
project(GraphFramework CXX)

# Collect sources
file(GLOB_RECURSE CORE            ${CMAKE_SOURCE_DIR}/src/core/*.cpp)
file(GLOB_RECURSE DATA            ${CMAKE_SOURCE_DIR}/src/data/*.cpp)
file(GLOB_RECURSE DV_FACTORIES    ${CMAKE_SOURCE_DIR}/src/dataVisualizations/factories/*.cpp)
file(GLOB_RECURSE DV_MODELS       ${CMAKE_SOURCE_DIR}/src/dataVisualizations/models/*.cpp)
file(GLOB_RECURSE DV_RENDERERS    ${CMAKE_SOURCE_DIR}/src/dataVisualizations/renderers/*.cpp)
set(MAIN ${CMAKE_SOURCE_DIR}/src/main.cpp)

add_executable(app
  ${CORE}
  ${DATA}
  ${DV_FACTORIES}
  ${DV_MODELS}
  ${DV_RENDERERS}
  ${MAIN}
)

# Include directories
target_include_directories(app PRIVATE
  ${CMAKE_SOURCE_DIR}/src
  ${CMAKE_SOURCE_DIR}/src/core
  ${CMAKE_SOURCE_DIR}/src/data
  ${CMAKE_SOURCE_DIR}/src/dataVisualizations/models
  ${CMAKE_SOURCE_DIR}/src/dataVisualizations/renderers
  ${CMAKE_SOURCE_DIR}/src/dataVisualizations/factories
)

# Compiler options
target_compile_features(app PRIVATE cxx_std_17)
if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|AppleClang|GNU")
  target_compile_options(app PRIVATE -Wall -Wextra -Werror -pedantic)
endif()
