module;

#include <cstddef>
#include <exception>
#include <iostream>
#include <print>
#include <vector>

export module two_queue_cache.cli;
import two_queue_cache;

namespace {
auto run() -> int {
  std::size_t cache_size = 0;
  std::size_t n_elements = 0;
  std::vector<int> elements{};

  std::cin.exceptions(std::ios_base::failbit);

  std::cin >> cache_size >> n_elements;
  elements.resize(n_elements);
  for (auto &element : elements) {
    std::cin >> element;
  }

  constexpr std::size_t virtual_value_size = std::size_t{1024} * 1024 * 1024;
  constexpr std::size_t key_size = sizeof(int);

  auto two_queue = cpp_contests::two_queue_hits(elements, cache_size * (virtual_value_size + ((key_size * 3) / 2)),
                                                virtual_value_size);
  std::println("{}", two_queue);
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
