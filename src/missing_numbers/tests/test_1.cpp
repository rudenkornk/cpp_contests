#define BOOST_TEST_MODULE Matrix
#define _CRT_SECURE_NO_WARNINGS // NOLINT(bugprone-reserved-identifier,cert-dcl37-c,cert-dcl51-cpp,readability-identifier-naming)

#include <array>
#include <cassert>
#include <filesystem>
#include <fstream>
#include <functional>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#include <boost/test/included/unit_test.hpp>
#include <boost/test/tools/interface.hpp>
#include <boost/test/unit_test_suite.hpp>

import utils;
import missing_numbers;

using cpp_contests::missing_numbers;
using cpp_contests::run_shell;
using cpp_contests::TestArgsFixture;

BOOST_GLOBAL_FIXTURE(TestArgsFixture);

namespace {
BOOST_AUTO_TEST_CASE(LibraryFunctionTests) {
  BOOST_TEST((std::pair(0U, 1U) == missing_numbers({})));
  BOOST_TEST((std::pair(0U, 1U) == missing_numbers(std::array{2U})));
  BOOST_TEST((std::pair(0U, 1U) == missing_numbers(std::array{3U, 2U})));
  BOOST_TEST((std::pair(0U, 1U) == missing_numbers(std::array{4U, 3U, 2U})));
  BOOST_TEST((std::pair(2U, 6U) == missing_numbers(std::array{7U, 4U, 1U, 0U, 3U, 5U})));
  BOOST_TEST((std::pair(2U, 5U) == missing_numbers(std::array{7U, 4U, 1U, 0U, 3U, 6U})));
  BOOST_TEST((std::pair(2U, 5U) == missing_numbers(std::array{7U, 4U, 1U, 0U, 3U, 6U, 9U, 11U, 10U, 8U})));
  static_assert(missing_numbers(std::array{3U, 2U}) == std::pair(0U, 1U));
}

auto run_cli_test(std::string const &file_content) -> std::pair<unsigned, unsigned> {
  auto content_hash = std::hash<std::string>{}(file_content);
  auto temp_path =
      std::filesystem::temp_directory_path() / ("missing_numbers_test_" + std::to_string(content_hash) + ".txt");

  {
    std::ofstream temp_file(temp_path);
    temp_file << file_content;
  }

  auto [exit_code, stdout_str, stderr_str] =
      run_shell(TestArgsFixture::cli_tools.at("missing_numbers_cli") + " " + temp_path.string());

  // Clean up temporary file
  std::filesystem::remove(temp_path);

  std::istringstream iss(stdout_str);
  unsigned first = 0;
  unsigned second = 0;
  iss >> first >> second;
  return {first, second};
}

BOOST_AUTO_TEST_CASE(CliIntegrationTests) {
  BOOST_TEST((std::pair(0U, 1U) == run_cli_test("")));
  BOOST_TEST((std::pair(2U, 5U) == run_cli_test("7 4 1 0 3 6")));
}
} // namespace
