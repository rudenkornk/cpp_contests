module;

#include <cstddef>
#include <exception>
#include <iostream>
#include <print>
#include <vector>

export module perfect_cache.cli;
import perfect_cache;

namespace {
auto run() -> int {
  std::size_t cache_length = 0;
  std::size_t n_elements = 0;
  std::vector<int> elements{};

  std::cin.exceptions(std::ios_base::failbit);

  std::cin >> cache_length >> n_elements;
  elements.resize(n_elements);
  for (auto &element : elements) {
    std::cin >> element;
  }

  auto lru = cpp_contests::perfect_cache(elements, cache_length * sizeof(int), 0);
  std::println("{}", lru);
  return 0;
}
} // namespace

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wpedantic"
extern "C++" auto main() -> int {
  try {
    return run();
  } catch (std::exception const &e) {
    std::cerr << e.what() << "\n";
    return 1;
  }
}
#pragma GCC diagnostic pop
