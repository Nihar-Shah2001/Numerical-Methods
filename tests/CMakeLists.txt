set(UNIT_TESTS
  bisection
  collatz
  decision
  fourier
  genetic_algorithm
  grid_search
  shear_stress_model
)
foreach(name IN LISTS UNIT_TESTS)
  add_executable(${name}_test unit/${name}_test.cpp)
  target_link_libraries(${name}_test PRIVATE numerical)
  add_test(NAME unit/${name} COMMAND ${name}_test)
  set_tests_properties(unit/${name} PROPERTIES TIMEOUT 120)
endforeach()

find_package(Python3 3.8 REQUIRED COMPONENTS Interpreter)
foreach(suite IN ITEMS NumericalMethodsTest ModelFittingTest DecisionMakingTest ErrorTest)
  add_test(NAME programs/${suite}
    COMMAND Python3::Interpreter ${CMAKE_CURRENT_SOURCE_DIR}/test_programs.py -v ${suite})
  set_tests_properties(programs/${suite} PROPERTIES
    ENVIRONMENT "PROGRAM_DIR=$<TARGET_FILE_DIR:bisection>;PYTHONDONTWRITEBYTECODE=1"
    TIMEOUT 300)
endforeach()
