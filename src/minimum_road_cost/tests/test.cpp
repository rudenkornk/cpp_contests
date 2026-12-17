#define BOOST_TEST_MODULE MinimumRoadCost

#include <string>

#include <boost/test/included/unit_test.hpp>

import utils;

using cpp_contests::run_shell;
using cpp_contests::TestArgsFixture;

BOOST_GLOBAL_FIXTURE(TestArgsFixture);

namespace {

BOOST_AUTO_TEST_CASE(Example) {
  auto const input = std::string{R"(
    7 8
    1 2 1
    2 3 2
    3 4 3
    4 1 4
    3 5 5
    5 6 6
    6 7 7
    7 5 8
  )"};

  auto const [exit_code, stdout_str, stderr_str] =
      run_shell(TestArgsFixture::cli_tools.at("minimum_road_cost_cli"), input);
  BOOST_TEST_CONTEXT(stderr_str) { BOOST_TEST(exit_code == 0); }
  BOOST_TEST(stdout_str == "5\n");
}

} // namespace
