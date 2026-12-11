#define BOOST_TEST_MODULE Directors

#include <string>

#include <boost/test/included/unit_test.hpp>

import utils;

using cpp_contests::run_shell;
using cpp_contests::TestArgsFixture;

BOOST_GLOBAL_FIXTURE(TestArgsFixture);

namespace {

BOOST_AUTO_TEST_CASE(Example) {
  auto const input = std::string{R"(4 22
1
2
3
4
1 2
3 2
1
2
2 3
1
2
3
3 4
1
2
3
4
4 1
1
2
3
4
)"};
  auto const expected = std::string{R"(1
2
3
4
1
0
1
1
1
1
1
1
1
1
1
1
1
0
1
1
1
1
)"};

  auto const [exit_code, stdout_str, stderr_str] = run_shell(TestArgsFixture::cli_tools.at("directors_cli"), input);
  BOOST_TEST_CONTEXT(stderr_str) { BOOST_TEST(exit_code == 0); }
  BOOST_TEST(stdout_str == expected);
}

} // namespace
