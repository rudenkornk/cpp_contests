module;

#include <cassert>
#include <concepts>
#include <cstddef>
#include <functional>
#include <iterator>
#include <list>
#include <queue>
#include <span>
#include <unordered_map>
#include <unordered_set>

export module two_queue_cache;

export namespace cpp_contests {

template <typename Key, typename Value, std::invocable<Key> Load> class TwoQueueCache final {
  using cold_list = std::queue<Key>;
  using hot_list = std::list<Key>;
  using hot_position = hot_list::const_iterator;

  static constexpr double kColdInRatio = 0.25;
  static constexpr double kColdOutRatio = 0.5;
  static constexpr double kHotRatio = 1 - kColdInRatio;

  Load load_;
  static constexpr std::size_t kKeySize = sizeof(Key);
  std::size_t max_length_;
  std::size_t cold_in_max_length_;
  std::size_t cold_out_max_length_;
  std::size_t hot_max_length_;

  std::unordered_map<Key, Value> data_;
  std::unordered_map<Key, hot_position> hot_positions_;
  std::unordered_set<Key> cold_out_set_;
  cold_list cold_in_;
  cold_list cold_out_;
  hot_list hot_;

public:
  // NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
  TwoQueueCache(Load const &load, std::size_t max_size_in_bytes, std::size_t override_value_size = sizeof(Value))
      : load_(load), max_length_(static_cast<std::size_t>(
                         static_cast<double>(max_size_in_bytes) /
                         (static_cast<double>(override_value_size) + (kKeySize * (1 + kColdOutRatio))))),
        cold_in_max_length_(static_cast<std::size_t>(max_length_ * kColdInRatio)),
        cold_out_max_length_(static_cast<std::size_t>(max_length_ * kColdOutRatio)),
        hot_max_length_(max_length_ - cold_in_max_length_) {}

  // Forbid all copies and moves, since storing references inside class fields
  // requires special handling, not supported in these methods by default
  TwoQueueCache(TwoQueueCache const &) = delete;
  TwoQueueCache(TwoQueueCache &&) = delete;
  auto operator=(TwoQueueCache const &) -> TwoQueueCache & = delete;
  auto operator=(TwoQueueCache &&) -> TwoQueueCache & = delete;
  ~TwoQueueCache() = default;

  auto lookup_update(Key const &key) -> Value {
    if (auto it = hot_positions_.find(key); it != hot_positions_.end()) {
      hot_.splice(hot_.end(), hot_, it->second);
      return data_.at(key);
    }

    // key in cold_in_ bucket
    if (auto it = data_.find(key); it != data_.end()) {
      return it->second;
    }

    Value value = load_and_allocate(key);
    if (cold_out_set_.contains(key)) {
      push_hot(key);
    } else {
      push_cold(key);
    }

    verify();
    return value;
  }

private:
  auto load_and_allocate(Key const &key) -> Value {
    assert(!data_.contains(key));
    Value value = std::invoke(load_, key);
    data_.emplace(key, value);
    return value;
  }
  void push_hot(Key const &key) {
    hot_.push_back(key);
    hot_positions_.emplace(key, std::prev(hot_.end()));
    if (hot_.size() > hot_max_length_) {
      assert(hot_.size() == hot_max_length_ + 1);
      data_.erase(hot_.front());
      hot_positions_.erase(hot_.front());
      hot_.pop_front();
    }
  }
  void push_cold(Key const &key) {
    cold_in_.push(key);
    if (cold_in_.size() > cold_in_max_length_) {
      assert(cold_in_.size() == cold_in_max_length_ + 1);
      data_.erase(cold_in_.front());
      push_cold_out(cold_in_.front());
      cold_in_.pop();
    }
  }
  void push_cold_out(Key const &key) {
    cold_out_.push(key);
    cold_out_set_.insert(key);
    if (cold_out_.size() > cold_out_max_length_) {
      assert(cold_out_.size() == cold_out_max_length_ + 1);
      cold_out_set_.erase(cold_out_.front());
      cold_out_.pop();
    }
  }
  void verify() const noexcept {
    assert(data_.size() <= max_length_);
    assert(hot_.size() <= hot_max_length_);
    assert(cold_in_.size() <= cold_in_max_length_);
    assert(cold_out_.size() <= cold_out_max_length_);
    assert(hot_.size() + cold_in_.size() == data_.size());
  }
};

[[nodiscard]] inline auto two_queue_hits(std::span<const int> elements, std::size_t max_size_in_bytes,
                                         std::size_t value_size) -> std::size_t {
  std::size_t misses{0};
  auto load = [&misses](int) -> int {
    ++misses;
    return 0;
  };
  cpp_contests::TwoQueueCache<int, int, decltype(load)> cache{load, max_size_in_bytes, value_size};
  for (auto &&elem : elements) {
    cache.lookup_update(elem);
  }
  return elements.size() - misses;
}

} // namespace cpp_contests
