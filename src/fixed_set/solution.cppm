module;

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <exception>
#include <functional>
#include <iostream>
#include <iterator>
#include <numeric>
#include <optional>
#include <print>
#include <random>
#include <span>
#include <utility>
#include <vector>

export module fixed_set;

namespace cpp_contests {
namespace {

constexpr std::uint64_t kPrime = 2'000'000'011;
constexpr std::uint64_t kSpaceFactor = 4;

class HashFunction final {
private:
  std::uint64_t modulus_;
  std::uint64_t multiplier_;
  std::uint64_t increment_;

public:
  // NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
  constexpr HashFunction(std::uint64_t modulus, std::uint64_t multiplier, std::uint64_t increment) noexcept
      : modulus_(modulus), multiplier_(multiplier), increment_(increment) {}

  [[nodiscard]] constexpr auto operator()(int item) const noexcept -> std::size_t {
    auto residue = static_cast<std::int64_t>(item);
    if (residue < 0) {
      residue += static_cast<std::int64_t>(modulus_);
    }
    return ((multiplier_ * static_cast<std::uint64_t>(residue)) + increment_) % modulus_;
  }
};

template <typename Generator, typename Predicate>
[[nodiscard]] auto find_hash(Generator generate, Predicate accepts) -> HashFunction {
  for (;;) {
    auto hash = generate();
    if (accepts(hash)) {
      return hash;
    }
  }
}

template <typename Insert>
auto distribute_keys(std::span<const int> keys, const HashFunction &hash, std::size_t bucket_count, Insert insert)
    -> bool {
  // Insertion changes the table, so this is not a pure predicate for all_of.
  // NOLINTNEXTLINE(readability-use-anyofallof)
  for (const int key : keys) {
    if (!insert(hash(key) % bucket_count, key)) {
      return false;
    }
  }
  return true;
}

class SecondaryTable final {
private:
  std::vector<std::optional<int>> items_;
  HashFunction hash_{kPrime, 1, 0};

public:
  template <typename Generator> auto initialize(std::span<const int> keys, Generator generate) -> void {
    std::vector<std::optional<int>> items;
    auto size = keys.size() * keys.size();
    auto insert = [&](std::size_t idx, int key) -> bool {
      if (items[idx].has_value()) {
        return false;
      }
      items[idx] = key;
      return true;
    };
    hash_ = find_hash(generate, [&](const HashFunction &hash) -> bool {
      items.assign(size, std::nullopt);
      return distribute_keys(keys, hash, items.size(), insert);
    });
    items_ = std::move(items);
  }

  [[nodiscard]] constexpr auto contains(int number) const noexcept -> bool {
    if (items_.empty()) {
      return false;
    }
    const auto &item = items_[hash_(number) % items_.size()];
    return item == number;
  }
};

[[nodiscard]] constexpr auto sum_squared_bucket_sizes(std::span<const std::vector<int>> buckets) noexcept
    -> std::uint64_t {
  return std::transform_reduce(buckets.begin(), buckets.end(), std::uint64_t{0}, std::plus{},
                               [](const auto &bucket) -> std::uint64_t {
                                 auto size = static_cast<std::uint64_t>(bucket.size());
                                 return size * size;
                               });
}

class FixedSet final {
private:
  std::vector<SecondaryTable> tables_;
  HashFunction hash_{kPrime, 1, 0};
  std::mt19937_64 engine_;
  std::uniform_int_distribution<std::uint32_t> a_dist_ = std::uniform_int_distribution<std::uint32_t>(1, kPrime - 1);
  std::uniform_int_distribution<std::uint32_t> b_dist_ = std::uniform_int_distribution<std::uint32_t>(0, kPrime - 1);

  auto random_hash() -> HashFunction { return {kPrime, a_dist_(engine_), b_dist_(engine_)}; }

  static auto try_initialize(const std::vector<int> &keys, const HashFunction &hash,
                             std::vector<std::vector<int>> &buckets) -> bool {
    auto n_len = keys.size();
    buckets.clear();
    buckets.resize(n_len);

    distribute_keys(keys, hash, buckets.size(), [&](std::size_t idx, int key) -> bool {
      buckets[idx].push_back(key);
      return true;
    });

    return sum_squared_bucket_sizes(buckets) <= kSpaceFactor * n_len;
  }

public:
  // NOLINTNEXTLINE(bugprone-random-generator-seed, cert-msc32-c, cert-msc51-cpp)
  FixedSet() = default;

  auto initialize(const std::vector<int> &keys) -> void {
    std::vector<std::vector<int>> buckets;
    auto generate = [&] -> HashFunction { return random_hash(); };
    hash_ = find_hash(generate, [&](const HashFunction &hash) -> bool { return try_initialize(keys, hash, buckets); });
    std::vector<SecondaryTable>{}.swap(tables_);
    tables_.resize(buckets.size());
    for (std::size_t idx = 0; idx < buckets.size(); ++idx) {
      tables_[idx].initialize(buckets[idx], generate);
    }
  }

  [[nodiscard]] auto contains(int number) const noexcept -> bool {
    if (tables_.empty()) {
      return false;
    }

    return tables_[hash_(number) % tables_.size()].contains(number);
  }
};

auto read_sequence() -> std::vector<int> {
  std::size_t size = 0;
  std::cin >> size;
  std::vector<int> sequence(size);
  for (auto &current : sequence) {
    std::cin >> current;
  }
  return sequence;
}

[[nodiscard]] auto perform_requests(std::span<const int> requests, const FixedSet &set) -> std::vector<bool> {
  std::vector<bool> request_answers;
  request_answers.reserve(requests.size());
  std::ranges::transform(requests, std::back_inserter(request_answers),
                         [&](int request) -> bool { return set.contains(request); });
  return request_answers;
}

auto print_requests_response(const std::vector<bool> &request_answers) -> void {
  for (auto answer : request_answers) {
    std::println("{}", answer ? "Yes" : "No");
  }
}

auto run([[maybe_unused]] std::span<char *> args) -> void {
  auto keys = read_sequence();
  auto requests = read_sequence();
  FixedSet set;
  set.initialize(keys);
  print_requests_response(perform_requests(requests, set));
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
  } catch (const std::exception &e) {
    std::cerr << e.what() << "\n";
    return 1;
  }
}
#pragma GCC diagnostic pop
