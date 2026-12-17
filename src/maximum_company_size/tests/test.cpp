#define BOOST_TEST_MODULE MaximumCompanySize

#include <string>

#include <boost/test/included/unit_test.hpp>

import utils;

using cpp_contests::run_shell;
using cpp_contests::TestArgsFixture;

BOOST_GLOBAL_FIXTURE(TestArgsFixture);

namespace {

BOOST_AUTO_TEST_CASE(Example) {
  auto const input = std::string{R"(
    9 19
    1 6 1
    1 7 1
    2 6 1
    2 7 1
    1 2 1
    1 2 2
    3 6 1
    3 7 1
    4 6 1
    4 7 1
    5 6 1
    5 7 1
    3 4 1
    4 5 1
    5 3 1
    6 8 1
    6 9 1
    7 8 1
    7 9 1
  )"};

  auto const [exit_code, stdout_str, stderr_str] =
      run_shell(TestArgsFixture::cli_tools.at("maximum_company_size_cli"), input);
  BOOST_TEST_CONTEXT(stderr_str) { BOOST_TEST(exit_code == 0); }
  BOOST_TEST(stdout_str == "8\n");
}

} // namespace
