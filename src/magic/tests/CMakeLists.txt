add_executable(magic_tests)
target_sources(magic_tests PRIVATE test.cpp)

target_link_libraries(magic_tests PRIVATE utils)
target_link_libraries(magic_tests PRIVATE Boost::headers)
add_dependencies(magic_tests magic_cli)

target_allow_instrumentation(magic_tests)
target_allow_coding_standards(magic_tests)

add_tests(magic_tests)
