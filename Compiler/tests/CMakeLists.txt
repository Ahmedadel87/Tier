
# include(FetchContent)

# FetchContent_Declare(
#     googletest
#     GIT_REPOSITORY https://github.com/google/googletest.git
#     GIT_TAG v1.15.2
# )

# FetchContent_MakeAvailable(googletest)

# add_executable(tier_tests
#     Lexer/lexer_tests.cpp
# )

# target_link_libraries(tier_tests PRIVATE
#     tier_lib
#     GTest::gtest_main
# )

# include(GoogleTest)

# gtest_discover_tests(tier_tests)
