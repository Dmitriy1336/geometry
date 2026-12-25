add_test([=[YourTest.Test]=]  /Users/dmitrykaraulov/geometry/build-asan/test_geometry_playground [==[--gtest_filter=YourTest.Test]==] --gtest_also_run_disabled_tests)
set_tests_properties([=[YourTest.Test]=]
  PROPERTIES
    
    DEF_SOURCE_LINE [==[/Users/dmitrykaraulov/geometry/tests/playground.cpp:6]==]
    WORKING_DIRECTORY [==[/Users/dmitrykaraulov/geometry/build-asan]==]
    SKIP_REGULAR_EXPRESSION [==[\[  SKIPPED \]]==]
    [[TIMEOUT]] [[60]] [[ENVIRONMENT]] [[ASAN_OPTIONS=detect_leaks=1]]
)
set(test_geometry_playground_TESTS [==[YourTest.Test]==])
