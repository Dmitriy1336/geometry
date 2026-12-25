add_test([=[Geometry.FreeDistanceFunctions_BigRandom]=]  /Users/dmitrykaraulov/geometry/build-asan/test_geometry_funny [==[--gtest_filter=Geometry.FreeDistanceFunctions_BigRandom]==] --gtest_also_run_disabled_tests)
set_tests_properties([=[Geometry.FreeDistanceFunctions_BigRandom]=]
  PROPERTIES
    
    DEF_SOURCE_LINE [==[/Users/dmitrykaraulov/geometry/tests/internal/funny/test.cpp:135]==]
    WORKING_DIRECTORY [==[/Users/dmitrykaraulov/geometry/build-asan]==]
    SKIP_REGULAR_EXPRESSION [==[\[  SKIPPED \]]==]
    [[TIMEOUT]] [[60]] [[ENVIRONMENT]] [[ASAN_OPTIONS=detect_leaks=0]]
)
set(test_geometry_funny_TESTS [==[Geometry.FreeDistanceFunctions_BigRandom]==])
