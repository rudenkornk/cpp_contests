#define BOOST_TEST_MODULE CarnotaurGuardians

#include <sstream>
#include <string>

#include <boost/test/included/unit_test.hpp>

import utils;

using cpp_contests::run_shell;
using cpp_contests::TestArgsFixture;

BOOST_GLOBAL_FIXTURE(TestArgsFixture);

namespace {

BOOST_AUTO_TEST_CASE(Example) {
  auto const input = std::string{R"(
    11
    + 1
    + 1
    + 2
    ? 2 3
    ? 1 3
    ? 2 4
    + 4
    + 4
    - 4
    ? 5 6
    ? 5 5
  )"};

  auto const [exit_code, stdout_str, stderr_str] =
      run_shell(TestArgsFixture::cli_tools.at("carnotaur_guardians_cli"), input);
  BOOST_TEST_CONTEXT(stderr_str) { BOOST_TEST(exit_code == 0); }

  auto output = std::istringstream{stdout_str};
  for (auto const expected : {1, 1, 2, 2, 5}) {
    int answer = 0;
    BOOST_REQUIRE(static_cast<bool>(output >> answer));
    BOOST_TEST(answer == expected);
  }
  int extra = 0;
  BOOST_TEST(!(output >> extra));
}

} // namespace
