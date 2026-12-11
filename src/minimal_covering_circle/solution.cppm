module;
#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <exception>
#include <iostream>
#include <numeric>
#include <print>
#include <ranges>
#include <span>
#include <vector>

export module minimal_covering_circle;

namespace cpp_contests {
namespace {

auto constexpr kEps = 0.00001;

struct Point {
  std::int16_t x;
  std::int16_t y;
};

struct Bracket {
  double pos;
  bool starting;
};

[[nodiscard]] auto max_r(std::span<Point const> coords) -> double {
  auto rads = coords | std::views::transform([](Point const &point) -> double {
                return static_cast<double>((point.x * point.x) + (point.y * point.y));
              });

  return std::sqrt(std::ranges::max(rads));
}

[[nodiscard]] auto get_brackets(std::span<Point const> coords, double rad) -> std::vector<Bracket> {
  auto brackets = std::vector<Bracket>();
  brackets.reserve(2 * coords.size());
  for (auto point : coords) {
    if (point.y > rad) {
      continue;
    }

    const double x_delta = std::sqrt((rad * rad) - (point.y * point.y));
    brackets.push_back({.pos = static_cast<double>(point.x) - x_delta, .starting = true});
    brackets.push_back({.pos = static_cast<double>(point.x) + x_delta, .starting = false});
  }
  return brackets;
}

// NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
[[nodiscard]] auto fit(std::span<Point const> coords, std::size_t k_len, double rad) -> bool {
  auto brackets = get_brackets(coords, rad);
  std::ranges::sort(brackets, [](Bracket left, Bracket right) -> bool {
    return (left.pos < right.pos) || (left.pos == right.pos && left.starting && !right.starting);
  });
  std::size_t current = 0;
  for (auto bracket : brackets) {
    current += (bracket.starting ? 1 : -1);
    if (current >= k_len) {
      return true;
    }
  }

  return false;
}

[[nodiscard]] auto solve(std::span<Point const> coords, std::size_t k_len) -> double {
  auto left = 0.0;
  auto right = max_r(coords);
  auto constexpr k_max_iter = 100;
  auto iter = 0;

  while ((right - left > kEps) && iter < k_max_iter) {
    auto mid = std::midpoint(left, right);
    if (fit(coords, k_len, mid)) {
      right = mid;
    } else {
      left = mid;
    }
    ++iter;
  }

  return right;
}

auto run() -> void {
  std::size_t n_len = 0;
  std::size_t k_len = 0;

  std::cin >> n_len >> k_len;

  std::vector<Point> coords(n_len);

  for (auto &point : coords) {
    std::cin >> point.x >> point.y;
    point.y = static_cast<std::int16_t>(std::abs(point.y));
  }

  auto result = solve(coords, k_len);
  std::println("{:.6f}", result);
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
