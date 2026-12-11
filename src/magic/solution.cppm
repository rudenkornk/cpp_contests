module;

#include <algorithm>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <exception>
#include <functional>
#include <iostream>
#include <limits>
#include <print>
#include <utility>
#include <vector>

export module magic;

namespace cpp_contests {
namespace {

using vertex_id = std::uint32_t;

constexpr auto kNull = std::numeric_limits<vertex_id>::max();

class DSU final {
  struct Node {
    vertex_id parent = kNull;
    std::uint8_t rank = 0;
  };

  std::vector<Node> nodes_;

public:
  constexpr explicit DSU(std::size_t count) : nodes_(count) {}

  // NOLINTNEXTLINE(misc-no-recursion)
  [[nodiscard]] constexpr auto root(vertex_id vertex) noexcept -> vertex_id {
    auto &parent = nodes_[vertex].parent;
    if (parent == kNull) {
      return vertex;
    }
    return parent = root(parent);
  }

  [[nodiscard]] constexpr auto unite(vertex_id first, vertex_id second) noexcept -> vertex_id {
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

struct Edge {
  vertex_id from;
  vertex_id to;
};

struct Query {
  vertex_id yellow;
  vertex_id blue;
};

enum class Color : std::uint8_t {
  WHITE,
  GREY,
  BLACK,
};

using dfs_path = std::vector<vertex_id>;
using bridge_list = std::vector<Edge>;
using component_ids = std::vector<std::size_t>;
using vertex_colors = std::vector<Color>;
using query_list = std::vector<Query>;

template <typename F, typename... Args>
concept Callback = std::invocable<F &, const dfs_path &, const vertex_colors &, Args...>;

struct Noop {
  template <typename... Args>
  constexpr auto operator()(const dfs_path & /*unused*/, const vertex_colors & /*unused*/,
                            Args &&.../*unused*/) const noexcept -> void {}
};

struct TrueNoop {
  template <typename... Args>
  constexpr auto operator()(const dfs_path & /*unused*/, const vertex_colors & /*unused*/,
                            Args &&.../*unused*/) const noexcept -> bool {
    return true;
  }
};

class Graph final {
  std::vector<std::vector<vertex_id>> adjacency_;

public:
  explicit Graph(std::size_t vertex_count) : adjacency_(vertex_count) {}

  [[nodiscard]] constexpr auto size() const noexcept -> std::size_t { return adjacency_.size(); }

  auto add_edge(vertex_id from, vertex_id dest) -> void {
    adjacency_[from].push_back(dest);
    adjacency_[dest].push_back(from);
  }

  template <Callback<> Enter = Noop, Callback<vertex_id &> BackEdge = Noop, typename AllowEdge = TrueNoop,
            Callback<> Exit = Noop>
    requires std::predicate<AllowEdge &, const dfs_path &, const vertex_colors &, Edge>
  // NOLINTNEXTLINE(readability-function-size)
  auto dfs(vertex_id start = {}, Enter enter = {}, BackEdge backedge = {}, Exit exit = {}, AllowEdge allow_edge = {},
           vertex_colors *shared_visited = nullptr) const -> void {
    auto stack = std::vector<vertex_id>();
    auto next_neighbors = std::vector<std::size_t>();

    auto local_visited = vertex_colors{};
    auto &visited = shared_visited ? *shared_visited : local_visited;
    visited.resize(adjacency_.size(), Color::WHITE);

    stack.push_back(start);
    next_neighbors.push_back(0);

    while (!stack.empty()) {
      auto current = stack.back();

      if (visited[current] == Color::WHITE) {
        // First time?
        visited[current] = Color::GREY;
        std::invoke(enter, std::as_const(stack), std::as_const(visited));
      }

      const auto &neighbors = adjacency_[current];
      while (next_neighbors.back() < neighbors.size()) {
        auto neighbor = neighbors[next_neighbors.back()];
        ++next_neighbors.back();

        if (!std::invoke(allow_edge, std::as_const(stack), std::as_const(visited),
                         Edge{.from = current, .to = neighbor})) {
          continue;
        }

        if (visited[neighbor] == Color::WHITE) {
          // Unvisited neighbor, go deeper.
          stack.push_back(neighbor); // Would invalidate current, if
                                     // it was a reference.
          next_neighbors.push_back(0);
          break;
        }

        if (visited[neighbor] == Color::GREY) {
          // Back edge.
          if (stack.size() > 1 && stack[stack.size() - 2] == neighbor) {
            // Parent, ignore.
            continue;
          }

          std::invoke(backedge, std::as_const(stack), std::as_const(visited), neighbor);
        }
      }

      if (stack.back() != current) {
        // Found white neighbor, going deeper.
        continue;
      }

      // All neighbors processed, finally exit this vertex.
      visited[current] = Color::BLACK;
      std::invoke(exit, std::as_const(stack), std::as_const(visited));

      stack.pop_back();
      next_neighbors.pop_back();
    }
  }

  // NOLINTNEXTLINE(readability-function-size)
  [[nodiscard]] auto compute_bridges() const -> bridge_list {
    auto timer = std::size_t{0};
    auto tin = std::vector<std::size_t>(adjacency_.size(), kNull);
    auto low = std::vector<std::size_t>(adjacency_.size(), kNull);
    auto bridges = bridge_list{};

    auto enter = [&](const dfs_path &path, const vertex_colors &) -> void {
      auto current = path.back();
      tin[current] = low[current] = timer++;
    };

    auto backedge = [&](const dfs_path &path, const vertex_colors &, vertex_id neighbor) -> void {
      auto current = path.back();
      low[current] = std::min(low[current], tin[neighbor]);
    };

    auto exit = [&](const dfs_path &path, const vertex_colors &) -> void {
      auto current = path.back();
      if (path.size() > 1) {
        auto parent = path[path.size() - 2];
        low[parent] = std::min(low[parent], low[current]);
        if (low[current] > tin[parent]) {
          bridges.emplace_back(parent, current);
        }
      }
    };

    dfs(0, enter, backedge, exit);

    return bridges;
  }

  [[nodiscard]] auto bridge_tree(const bridge_list &bridges) const -> std::pair<Graph, component_ids> {
    auto components = component_ids(adjacency_.size(), kNull);
    auto current_component = std::size_t{0};

    auto bridge_parent = std::vector<vertex_id>(adjacency_.size(), kNull);
    for (const auto &bridge : bridges) {
      bridge_parent[bridge.to] = bridge.from;
    }

    auto allow_edge = [&](const dfs_path &, const vertex_colors &, Edge edge) -> bool {
      return bridge_parent[edge.from] != edge.to && bridge_parent[edge.to] != edge.from;
    };

    auto exit = [&](const dfs_path &path, const vertex_colors &) -> void {
      auto current = path.back();
      components[current] = current_component;
    };

    // Avoid repeated allocation of visited vector for each component in
    // DFS.
    auto shared_visited = std::vector<Color>(adjacency_.size(), Color::WHITE);

    for (vertex_id vertex = 0; vertex < adjacency_.size(); ++vertex) {
      if (components[vertex] != kNull) {
        continue;
      }
      dfs(vertex, Noop{}, Noop{}, exit, allow_edge, &shared_visited);
      ++current_component;
    }

    auto bridge_tree = Graph(current_component);

    for (const auto &bridge : bridges) {
      auto from_component = components[bridge.from];
      auto to_component = components[bridge.to];
      bridge_tree.add_edge(static_cast<vertex_id>(from_component), static_cast<vertex_id>(to_component));
    }

    return {std::move(bridge_tree), std::move(components)};
  }

  // NOLINTNEXTLINE(readability-function-size)
  [[nodiscard]] auto lca(const query_list &queries, vertex_id root) const {
    auto queries_at = std::vector<std::vector<std::pair<vertex_id, vertex_id>>>(size());
    for (auto i = std::size_t{0}; i < queries.size(); ++i) {
      auto query = queries[i];
      queries_at[query.yellow].emplace_back(query.blue, i);
      queries_at[query.blue].emplace_back(query.yellow, i);
    }

    auto dsu = DSU(size());
    auto ancestors = std::vector<vertex_id>(size(), 0);
    auto depth = std::vector<std::size_t>(size());
    auto lcas = std::vector<vertex_id>(queries.size(), 0);

    auto enter = [&](const dfs_path &path, const vertex_colors &) -> void {
      depth[path.back()] = path.size() - 1;
      ancestors[path.back()] = path.back();
    };

    auto exit = [&](const dfs_path &path, const vertex_colors &visited) -> void {
      auto curr = path.back();
      for (auto [neighbour, idx] : queries_at[curr]) {
        if (visited[neighbour] != Color::BLACK) {
          continue;
        }
        lcas[idx] = ancestors[dsu.root(neighbour)];
      }

      if (path.size() <= 1) {
        return;
      }
      auto parent = path[path.size() - 2];
      auto new_dsu_root = dsu.unite(parent, curr);
      ancestors[new_dsu_root] = parent;
    };

    dfs(root, enter, {}, exit);

    return std::pair{std::move(lcas), std::move(depth)};
  }
};

[[nodiscard]] auto solve(const Graph &graph, const query_list &queries, vertex_id capital) {
  auto bridges = graph.compute_bridges();
  auto [tree, components] = graph.bridge_tree(bridges);

  auto tree_queries = query_list();
  tree_queries.reserve(queries.size());
  for (auto query : queries) {
    tree_queries.emplace_back(components[query.yellow], components[query.blue]);
  }
  auto tree_capital = components[capital];

  return tree.lca(tree_queries, tree_capital);
}

auto run() -> void {
  std::size_t n_vertices = 0;
  std::size_t n_edges = 0;
  vertex_id capital = 0;
  std::cin >> n_vertices >> n_edges >> capital;
  --capital;

  auto graph = Graph(n_vertices);
  for (std::size_t i = 0; i < n_edges; ++i) {
    vertex_id from = 0;
    vertex_id to = 0;
    std::cin >> from >> to;
    --from;
    --to;
    graph.add_edge(from, to);
  }

  std::size_t n_queries = 0;
  std::cin >> n_queries;
  auto queries = query_list(n_queries);
  for (auto &query : queries) {
    std::cin >> query.yellow >> query.blue;
    --query.yellow;
    --query.blue;
  }

  auto [lcas, depths] = solve(graph, queries, capital);
  for (auto lca : lcas) {
    std::println("{}", depths[lca]);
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
