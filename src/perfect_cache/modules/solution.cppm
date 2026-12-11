module;

#include <cassert>
#include <cstddef>
#include <ranges>
#include <set>
#include <span>
#include <tuple>
#include <unordered_map>
#include <vector>

export module perfect_cache;

export namespace cpp_contests {

using key_type = int;

struct KeyNextpos {
  key_type key;
  std::size_t nextpos;
};

struct KeyNextposCompare {
  constexpr auto operator()(KeyNextpos const &lhs, KeyNextpos const &rhs) const noexcept -> bool {
    return std::tie(lhs.nextpos, lhs.key) > std::tie(rhs.nextpos, rhs.key);
  }
};

[[nodiscard]] auto perfect_cache(std::span<const key_type> keys, std::size_t max_size_in_bytes,
                                 std::size_t value_size_in_bytes) -> std::size_t {
  std::size_t const max_length = max_size_in_bytes / (value_size_in_bytes + sizeof(key_type));
  if (max_length == 0) {
    return 0;
  }

  std::unordered_map<key_type, std::vector<std::size_t>> positions{};
  for (auto index : std::views::iota(std::size_t{0}, keys.size()) | std::views::reverse) {
    positions[keys[index]].push_back(index);
  }

  std::set<KeyNextpos, KeyNextposCompare> farthest_keys{};

  std::unordered_map<key_type, decltype(farthest_keys)::const_iterator> cache{};
  cache.reserve(max_length);
  std::size_t hits{0};
  for (auto &&key : keys) {
    auto &key_positions = positions.at(key);
    key_positions.pop_back();
    if (auto it = cache.find(key); it != cache.end()) {
      ++hits;
      farthest_keys.erase(it->second);
    }

    auto const nextpos = key_positions.empty() ? keys.size() : key_positions.back();
    auto const res = farthest_keys.insert({.key = key, .nextpos = nextpos});
    assert(res.second);
    cache.insert_or_assign(key, res.first);
    if (cache.size() > max_length) {
      assert(cache.size() == max_length + 1);
      auto const erase_key = farthest_keys.begin()->key;
      farthest_keys.erase(farthest_keys.begin());
      cache.erase(erase_key);
    }
  }
  return hits;
}

} // namespace cpp_contests
