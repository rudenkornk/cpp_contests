module;

#include <cassert>
#include <cstddef>
#include <ranges>
#include <set>
#include <span>
#include <vector>

export module k_max;

export namespace cpp_contests {

[[nodiscard]] auto k_max(std::span<const int> nums,
                         // NOLINTNEXTLINE(readability-identifier-length)
                         std::size_t k) -> std::vector<int> {
  assert(k > 0 && k <= nums.size());
  // O(k) auxiliary memory, O(n * log(k)) time.
  std::vector<int> result{};
  result.reserve(nums.size() + 1 - k);
  std::multiset<int> window{};
  window.insert_range(nums.first(k));

  result.push_back(*window.rbegin());
  for (auto [outgoing, incoming] : std::views::zip(nums, nums.subspan(k))) {
    window.erase(window.find(outgoing));
    window.insert(incoming);
    result.push_back(*window.rbegin());
  }
  return result;
}

} // namespace cpp_contests
