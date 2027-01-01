cmake_minimum_required(VERSION 3.16)
project(NumericalMethods LANGUAGES CXX)

option(WARNINGS_AS_ERRORS "Treat compiler warnings as errors" OFF)
option(BUILD_DOCS "Add the docs target, which needs Doxygen and Graphviz" OFF)

# The integrals take millions of steps, so optimise unless told otherwise.
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
  add_compile_options(/W4 /permissive- /utf-8 $<$<BOOL:${WARNINGS_AS_ERRORS}>:/WX>)
else()
  add_compile_options(
    -Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion -Wdouble-promotion -Wshadow
    -Wold-style-cast -Wnon-virtual-dtor -Woverloaded-virtual -Wformat=2
    $<$<BOOL:${WARNINGS_AS_ERRORS}>:-Werror>)
endif()

# The methods themselves, without any terminal input or output.
add_library(numerical STATIC
  src/bisection.cpp
  src/collatz.cpp
  src/decision_problem.cpp
  src/fourier.cpp
  src/genetic_algorithm.cpp
  src/grid_search.cpp
  src/promethee.cpp
  src/shear_stress_model.cpp
  src/topsis.cpp
)
target_include_directories(numerical PUBLIC include)

# The programs, each built as build/<name>.
set(PROGRAMS
  bisection
  collatz
  fourier_series
  genetic_algorithm
  grid_search
  harmonic_analysis
  promethee
  topsis
)
foreach(name IN LISTS PROGRAMS)
  add_executable(${name} apps/${name}.cpp)
  target_link_libraries(${name} PRIVATE numerical)
endforeach()

include(CTest)
if(BUILD_TESTING)
  add_subdirectory(tests)
endif()

if(BUILD_DOCS)
  find_package(Doxygen 1.9.8 REQUIRED COMPONENTS dot)
  add_custom_target(docs
    COMMAND ${CMAKE_COMMAND} -E make_directory ${PROJECT_BINARY_DIR}/docs
    COMMAND ${CMAKE_COMMAND} -E env DOCS_OUTPUT=${PROJECT_BINARY_DIR}/docs
      $<TARGET_FILE:Doxygen::doxygen> docs/Doxyfile
    WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}
    COMMENT "Building the API reference in ${PROJECT_BINARY_DIR}/docs/html"
    VERBATIM)
endif()
