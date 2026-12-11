add_executable(directors_tests)
target_sources(directors_tests PRIVATE test.cpp)

target_link_libraries(directors_tests PRIVATE utils)
target_link_libraries(directors_tests PRIVATE Boost::headers)
add_dependencies(directors_tests directors_cli)

target_allow_instrumentation(directors_tests)
target_allow_coding_standards(directors_tests)

add_tests(directors_tests)
