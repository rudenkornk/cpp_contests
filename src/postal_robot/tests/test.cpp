#define BOOST_TEST_MODULE PostalRobot

#include <string>

#include <boost/test/included/unit_test.hpp>

import utils;

using cpp_contests::run_shell;
using cpp_contests::TestArgsFixture;

BOOST_GLOBAL_FIXTURE(TestArgsFixture);

namespace {

BOOST_AUTO_TEST_CASE(Example) {
  auto const input = std::string{R"(5 5
#...#
..#.#
..#.#
..#.#
#....
2 2
2 4
)"};
  auto const expected = std::string{R"(10
2 2
3 2
4 2
5 2
5 3
5 4
5 5
5 4
4 4
3 4
2 4
)"};

  auto const [exit_code, stdout_str, stderr_str] = run_shell(TestArgsFixture::cli_tools.at("postal_robot_cli"), input);
  BOOST_TEST_CONTEXT(stderr_str) { BOOST_TEST(exit_code == 0); }
  BOOST_TEST(stdout_str == expected);
}

} // namespace
