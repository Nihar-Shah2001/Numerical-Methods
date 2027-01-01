cmake_minimum_required(VERSION 3.16)
project(NumericalMethods LANGUAGES CXX)

option(WARNINGS_AS_ERRORS "Treat compiler warnings as errors" OFF)

# The integrals take millions of steps, so optimise unless told otherwise.
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
  add_compile_options(/W3 /utf-8 $<$<BOOL:${WARNINGS_AS_ERRORS}>:/WX>)
else()
  add_compile_options(-Wall -Wextra -Wpedantic $<$<BOOL:${WARNINGS_AS_ERRORS}>:-Werror>)
endif()

# Each source file is a standalone program, built as build/<file name>.
set(PROGRAMS
  numerical-methods/bisection
  numerical-methods/collatz
  numerical-methods/fourier_series
  numerical-methods/harmonic_analysis
  model-fitting/grid_search
  model-fitting/genetic_algorithm
  decision-making/topsis
  decision-making/promethee
)

include(CTest)
if(BUILD_TESTING)
  find_package(Python3 3.8 REQUIRED COMPONENTS Interpreter)
endif()

foreach(path IN LISTS PROGRAMS)
  get_filename_component(name ${path} NAME)
  add_executable(${name} src/${path}.cpp)
  if(BUILD_TESTING)
    add_test(NAME ${name}
      COMMAND Python3::Interpreter tests/test_programs.py -v ${name}
      WORKING_DIRECTORY ${PROJECT_SOURCE_DIR})
    set_tests_properties(${name} PROPERTIES
      ENVIRONMENT "PROGRAM=$<TARGET_FILE:${name}>;PYTHONDONTWRITEBYTECODE=1"
      TIMEOUT 300)
  endif()
endforeach()

# Crossover is checked directly, because the program only prints the final result.
if(BUILD_TESTING)
  add_executable(crossover_test tests/crossover_test.cpp)
  target_include_directories(crossover_test PRIVATE src/model-fitting)
  add_test(NAME crossover COMMAND crossover_test)
  set_tests_properties(crossover PROPERTIES TIMEOUT 60)
endif()
