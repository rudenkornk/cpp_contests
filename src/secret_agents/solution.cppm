module;

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <exception>
#include <iostream>
#include <limits>
#include <print>
#include <ranges>
#include <span>
#include <vector>

export module secret_agents;

namespace cpp_contests {
namespace {

using coordinate = std::int64_t;
using squared_distance = std::uint64_t;

struct Point {
  coordinate x;
  coordinate y;
};

[[nodiscard]] constexpr auto dist2(const Point &first, const Point &second) noexcept -> squared_distance {
  auto dx = first.x - second.x;
  auto dy = first.y - second.y;
  return (dx * dx) + (dy * dy);
}

// NOLINTNEXTLINE(readability-function-size)
[[nodiscard]] auto prim(std::span<const Point> points) -> double {
  auto constexpr k_inf = std::numeric_limits<squared_distance>::max();
  auto max_dist = squared_distance{0};
  auto reached = std::vector<bool>(points.size(), false);
  auto dist = std::vector<squared_distance>(points.size(), k_inf);

  dist[0] = 0;

  while (true) {
    auto candidates = std::views::iota(std::size_t{0}, points.size()) |
                      std::views::filter([&](auto idx) -> bool { return !reached[idx]; });

    auto it = std::ranges::min_element(candidates, {}, [&](auto idx) -> squared_distance { return dist[idx]; });
    if (it == candidates.end()) {
      break;
    }

    auto curr = *it;
    reached[curr] = true;
    max_dist = std::max(max_dist, dist[curr]);

    for (auto idx = std::size_t{0}; idx < points.size(); ++idx) {
      if (reached[idx]) {
        continue;
      }
      dist[idx] = std::min(dist[idx], dist2(points[curr], points[idx]));
    }
  }

  return std::sqrt(max_dist);
}

auto run([[maybe_unused]] std::span<char *> args) -> void {
  std::size_t len = 0;
  std::cin >> len;

  auto points = std::vector<Point>(len);
  for (auto &point : points) {
    std::cin >> point.x >> point.y;
  }

  constexpr auto k_precision = 10;
  std::println("{:.{}f}", prim(points), k_precision);
}

} // namespace
} // namespace cpp_contests

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wpedantic"
extern "C++" auto main(int argc, char **argv) -> int {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);
  try {
    cpp_contests::run(std::span(argv, static_cast<std::size_t>(argc)));
  } catch (const std::exception &error) {
    std::cerr << error.what() << "\n";
    return 1;
  }
}
#pragma GCC diagnostic pop
