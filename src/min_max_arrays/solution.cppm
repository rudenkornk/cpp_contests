module;

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <exception>
#include <functional>
#include <iostream>
#include <print>
#include <ranges>
#include <span>
#include <vector>

export module min_max_arrays;

namespace cpp_contests {
namespace {

[[nodiscard]] constexpr auto solve(std::span<const std::int32_t> a_inc, std::span<const std::int32_t> b_dec) noexcept
    -> std::size_t {
  auto diff = std::views::zip_transform(std::minus<int>{}, a_inc, b_dec);
  const std::size_t idx = std::ranges::lower_bound(diff, 0) - diff.begin();
  if (idx == 0) {
    return 0;
  }
  if (idx == a_inc.size()) {
    return idx - 1;
  }
  if (a_inc[idx] >= b_dec[idx - 1]) {
    return idx - 1;
  }
  return idx;
}

auto run() -> void {
  std::size_t n_len = 0;
  std::size_t m_len = 0;
  std::size_t len = 0;
  std::size_t q_queries = 0;

  std::cin >> n_len >> m_len >> len;

  std::vector<std::int32_t> a_inc(n_len * len);
  std::vector<std::int32_t> b_dec(m_len * len);

  for (auto &num : a_inc) {
    std::cin >> num;
  }
  for (auto &num : b_dec) {
    std::cin >> num;
  }
  std::cin >> q_queries;
  std::vector<std::size_t> its(q_queries);
  std::vector<std::size_t> jts(q_queries);

  for (auto &&[ith, jth] : std::views::zip(its, jts)) {
    std::cin >> ith >> jth;
  }
  std::vector<std::size_t> results(q_queries);

  for (auto &&[ith, jth, res] : std::views::zip(its, jts, results)) {
    res = solve(std::span{a_inc}.subspan((ith - 1) * len, len), std::span{b_dec}.subspan((jth - 1) * len, len)) + 1;
  }
  for (auto res : results) {
    std::print("{} ", res);
  }
}

} // namespace
} // namespace cpp_contests

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wpedantic"
extern "C++" auto main() -> int {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);
  try {
    cpp_contests::run();
  } catch (std::exception const &e) {
    std::cerr << e.what() << "\n";
    return 1;
  }
}
#pragma GCC diagnostic pop
