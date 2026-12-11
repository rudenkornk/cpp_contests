module;
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <exception>
#include <iostream>
#include <limits>
#include <optional>
#include <print>
#include <ranges>
#include <utility>
#include <vector>

export module artifacts;

namespace cpp_contests {
namespace {
// Keep the sliding-window state and its advance operation in one place.
// NOLINTNEXTLINE(readability-function-size)
auto solution() -> void {
  std::size_t n_epochs = 0;
  std::size_t m_arts = 0;

  std::cin >> n_epochs >> m_arts;

  std::vector<std::pair<std::uint64_t, std::size_t>> tagged(m_arts * n_epochs);
  for (auto [idx, item] : std::views::enumerate(tagged)) {
    std::cin >> item.first;
    item.second = static_cast<std::size_t>(idx) / m_arts;
  }

  std::ranges::sort(tagged);

  std::vector<std::size_t> epoch_counters(n_epochs);

  std::size_t covered_epochs = 0;

  std::size_t begin_ptr = 0;
  std::size_t end_ptr = 0;
  while (covered_epochs < n_epochs) {
    const auto &[art, epoch] = tagged[end_ptr];
    covered_epochs += static_cast<std::size_t>(epoch_counters[epoch] == 0);
    ++epoch_counters[epoch];
    ++end_ptr;
  }
  --end_ptr;

  std::size_t optimal_begin = begin_ptr;
  std::size_t optimal_end = end_ptr;
  auto optimal_score = std::numeric_limits<std::uint64_t>::max();
  std::optional<std::uint64_t> last_being_art;

  auto advance = [&]() -> bool {
    while (last_being_art == tagged[begin_ptr].first) {
      const auto &[_art, epoch] = tagged[begin_ptr];
      if (epoch_counters[epoch] > 0) {
        --epoch_counters[epoch];
        covered_epochs -= static_cast<std::size_t>(epoch_counters[epoch] == 0);
      }
      ++begin_ptr;
      if (begin_ptr == tagged.size()) {
        return false;
      }
    }
    last_being_art = tagged[begin_ptr].first;

    end_ptr = std::max(begin_ptr, end_ptr);

    while (covered_epochs < n_epochs) {
      ++end_ptr;
      if (end_ptr == tagged.size()) {
        return false;
      }

      const auto &[art, epoch] = tagged[end_ptr];
      covered_epochs += static_cast<std::size_t>(epoch_counters[epoch] == 0);
      ++epoch_counters[epoch];
    }
    return true;
  };

  while (advance()) {
    const std::uint64_t score = tagged[end_ptr].first - tagged[begin_ptr].first;
    if (score < optimal_score) {
      optimal_score = score;
      optimal_begin = begin_ptr;
      optimal_end = end_ptr;
    }
  }

  auto seen_epochs = std::vector<bool>(n_epochs, false);
  for (std::size_t i = optimal_begin; i <= optimal_end; ++i) {
    const auto &[art, epoch] = tagged[i];

    if (seen_epochs[epoch]) {
      continue;
    }
    std::print("{} ", art);
    seen_epochs[epoch] = true;
  }
}
} // namespace
} // namespace cpp_contests

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wpedantic"
extern "C++" auto main() -> int {
  try {
    cpp_contests::solution();
  } catch (std::exception const &e) {
    std::cerr << e.what() << "\n";
    return 1;
  }
  return 0;
}
#pragma GCC diagnostic pop
