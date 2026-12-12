module;

#include <algorithm>
#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <exception>
#include <iostream>
#include <limits>
#include <numeric>
#include <print>
#include <utility>
#include <vector>

export module carnotaur_guardians;

namespace cpp_contests {
namespace {

// The problem is solved with Binary Lifts and DSU.
// Alternatively we could have used Tarjan's offline LCA algorithm,
// similar to the `magic` problem.
// It would go in two steps: first, as in `magic` we are computing LCA's
// with one DFS for all queries, ignoring deletes.
// Second, using second DSU we are post-processing found LCA's while "replaying"
// add (do nothing) and delete (unite) operations to find actual LCA's.

using vertex_id = std::uint32_t;

constexpr auto kNull = std::numeric_limits<vertex_id>::max();

class DSU final {
  struct Node {
    vertex_id parent = kNull;
    std::uint8_t rank = 0;
  };

  std::vector<Node> nodes_;

public:
  constexpr explicit DSU() = default;

  // NOLINTNEXTLINE(misc-no-recursion)
  [[nodiscard]] constexpr auto root(vertex_id vertex) -> vertex_id {
    nodes_.resize(std::max(nodes_.size(), std::size_t{vertex + 1}));
    auto &parent = nodes_[vertex].parent;
    if (parent == kNull) {
      return vertex;
    }
    return parent = root(parent);
  }

  [[nodiscard]] constexpr auto unite(vertex_id first, vertex_id second) -> vertex_id {
    auto first_root = root(first);
    auto second_root = root(second);
    if (first_root == second_root) {
      return first_root;
    }

    if (nodes_[first_root].rank > nodes_[second_root].rank) {
      std::swap(first_root, second_root);
    }
    nodes_[first_root].parent = second_root;
    if (nodes_[first_root].rank == nodes_[second_root].rank) {
      ++nodes_[second_root].rank;
    }
    return second_root;
  }
};

struct LCAQuery {
  vertex_id first;
  vertex_id second;
};

struct Query {
  char operation{};
  vertex_id first{};
  vertex_id second = kNull;
};

// The jump table has enough levels for every depth allowed by the event limit.
// NOLINTBEGIN(cppcoreguidelines-pro-bounds-constant-array-index)
template <std::size_t Levels = std::numeric_limits<vertex_id>::digits> class BinaryLifts final {
  std::vector<std::array<vertex_id, Levels>> up_;
  std::vector<vertex_id> depth_;

  static constexpr auto null_arr() noexcept {
    auto arr = std::array<vertex_id, Levels>();
    arr.fill(kNull);
    return arr;
  }

  auto upsize(std::size_t size) {
    if (size <= up_.size()) {
      return;
    }
    up_.resize(size, null_arr());
    depth_.resize(size);
  }

public:
  explicit BinaryLifts() { upsize(1); }

  [[nodiscard]] constexpr auto size() const noexcept -> std::size_t { return up_.size(); }

  auto add_vertex(vertex_id parent) -> vertex_id {
    auto vertex = static_cast<vertex_id>(up_.size());
    upsize(up_.size() + 1);
    up_[vertex][0] = parent;
    depth_[vertex] = depth_[parent] + 1;
    auto ancestor = parent;
    for (auto i = std::size_t{0}; i < Levels - 1; ++i) {
      ancestor = up_[ancestor][i];
      if (ancestor == kNull) {
        break;
      }
      up_[vertex][i + 1] = ancestor;
    }
    return vertex;
  }

  [[nodiscard]] constexpr auto parent(vertex_id vertex) const noexcept -> vertex_id {
    return vertex < up_.size() ? up_[vertex][0] : kNull;
  }

  [[nodiscard]] constexpr auto lca(LCAQuery query) const noexcept -> vertex_id {
    auto [first, second] = query;
    if (depth_[first] < depth_[second]) {
      std::swap(first, second);
    }
    auto depth_diff = depth_[first] - depth_[second];
    while (depth_diff != 0) {
      first = up_[first][std::bit_width(depth_diff) - 1];
      depth_diff -= std::bit_floor(depth_diff);
    }

    if (first == second) {
      return first;
    }

    auto largest_jump = std::bit_width(depth_[first]);
    for (auto level = largest_jump; level != 0;) {
      --level;
      auto next_first = up_[first][level];
      auto next_second = up_[second][level];
      if (next_first != next_second) {
        first = next_first;
        second = next_second;
      }
    }
    return up_[first][0];
  }
};
// NOLINTEND(cppcoreguidelines-pro-bounds-constant-array-index)

// NOLINTNEXTLINE(readability-function-size)
auto solve(const std::vector<Query> &queries) {
  auto constexpr jump_levels = std::bit_width(200'000U);
  auto lifts = BinaryLifts<jump_levels>();
  auto dsu = DSU();
  auto res = std::vector<vertex_id>();
  auto alive = std::vector<vertex_id>(queries.size() + 1);
  std::ranges::iota(alive, vertex_id{0});

  for (auto query : queries) {
    switch (query.operation) {
    case '+':
      lifts.add_vertex(query.first);
      break;
    case '-': {
      auto parent = lifts.parent(query.first);
      auto guardian = alive[dsu.root(parent)];
      auto new_root = dsu.unite(query.first, parent);
      alive[new_root] = guardian;
      break;
    }
    case '?': {
      auto lca = lifts.lca({.first = query.first, .second = query.second});
      res.push_back(alive[dsu.root(lca)]);
      break;
    }
    default:
      break;
    }
  }

  return res;
}

auto run() -> void {
  std::size_t n_queries = 0;
  std::cin >> n_queries;
  auto queries = std::vector<Query>(n_queries);
  for (auto &query : queries) {
    std::cin >> query.operation >> query.first;
    --query.first;
    if (query.operation == '?') {
      std::cin >> query.second;
      --query.second;
    }
  }

  auto res = solve(queries);
  for (auto ans : res) {
    std::println("{}", ans + 1);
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
  } catch (const std::exception &error) {
    std::cerr << error.what() << "\n";
    return 1;
  }
}
#pragma GCC diagnostic pop
