#define BOOST_TEST_MODULE Matrix
#define _CRT_SECURE_NO_WARNINGS // NOLINT(bugprone-reserved-identifier,cert-dcl37-c,cert-dcl51-cpp,readability-identifier-naming)

#include <array>
#include <string>
#include <vector>

#include <boost/test/included/unit_test.hpp>
#include <boost/test/tools/interface.hpp>
#include <boost/test/unit_test_suite.hpp>

import utils;
import lru_cache;

using cpp_contests::lru_hits;
using cpp_contests::TestArgsFixture;

BOOST_GLOBAL_FIXTURE(TestArgsFixture);

namespace {
auto run_cli_test(std::string const &input) -> int {
  auto &&[exit_code, stdout, stderr] = cpp_contests::run_shell(TestArgsFixture::cli_tools.at("lru_cache_cli"), input);
  return std::stoi(stdout);
}

BOOST_AUTO_TEST_CASE(LibraryFunctionTests) {
  BOOST_TEST(lru_hits({}, 0, 0) == 0);
  BOOST_TEST(lru_hits(std::array{1}, 0, 0) == 0);
  BOOST_TEST(lru_hits(std::array{1, 2, 3, 4, 5}, 0, 0) == 0);
  BOOST_TEST(lru_hits(std::array{1}, sizeof(int), 0) == 0);
  BOOST_TEST(lru_hits(std::array{1, 1, 1}, sizeof(int), 0) == 2);
  BOOST_TEST(lru_hits(std::array{1, 1, 2}, sizeof(int), 0) == 1);
  BOOST_TEST(lru_hits(std::array{1, 2, 1}, sizeof(int), 0) == 0);
  BOOST_TEST(lru_hits(std::array{1, 2, 3}, 2 * sizeof(int), 0) == 0);
  BOOST_TEST(lru_hits(std::array{1, 2, 1}, 2 * sizeof(int), 0) == 1);
  BOOST_TEST(lru_hits(std::array{1, 2, 3, 1, 2}, 2 * sizeof(int), 0) == 0);
  BOOST_TEST(lru_hits(std::array{1, 2, 3, 2, 3}, 2 * sizeof(int), 0) == 2);
  BOOST_TEST(lru_hits(std::array{1, 2, 3, 1, 2, 4, 5, 1, 7, 3, 2, 6, 1, 2}, 4 * sizeof(int), 0) == 4);
}

BOOST_AUTO_TEST_CASE(CliIntegrationTests) {
  BOOST_TEST(run_cli_test("0 0\n") == 0);
  BOOST_TEST(run_cli_test("0 1 1\n") == 0);
  BOOST_TEST(run_cli_test("0 5 1 2 3 4 5\n") == 0);
  BOOST_TEST(run_cli_test("1 1 1\n") == 0);
  BOOST_TEST(run_cli_test("1 3 1 1 1\n") == 2);
  BOOST_TEST(run_cli_test("1 3 1 1 2\n") == 1);
  BOOST_TEST(run_cli_test("1 3 1 2 1\n") == 0);
  BOOST_TEST(run_cli_test("2 3 1 2 3\n") == 0);
  BOOST_TEST(run_cli_test("2 3 1 2 1\n") == 1);
  BOOST_TEST(run_cli_test("2 4 1 2 3 1 2\n") == 0);
  BOOST_TEST(run_cli_test("2 5 1 2 3 2 3\n") == 2);
  BOOST_TEST(run_cli_test("4 14 1 2 3 1 2 4 5 1 7 3 2 6 1 2\n") == 4);
}

BOOST_AUTO_TEST_CASE(InvalidInput) {
  auto const [exit_code, stdout_str, stderr_str] =
      cpp_contests::run_shell(TestArgsFixture::cli_tools.at("lru_cache_cli"), "1 2 1\n", {}, {}, {}, false);
  BOOST_TEST(exit_code != 0);
  BOOST_TEST(stdout_str.empty());
  BOOST_TEST(!stderr_str.empty());
}
} // namespace
