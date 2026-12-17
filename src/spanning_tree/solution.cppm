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

export module spanning_tree;

namespace cpp_contests {
namespace {

using vertex_id = std::uint32_t;
using edge_id = std::uint32_t;
using edge_weight = std::uint32_t;

constexpr auto kNoEdge = std::numeric_limits<edge_id>::max();

struct Edge {
  vertex_id from;
  vertex_id to;
  edge_weight weight;
};

enum class Color : std::uint8_t {
  WHITE,
  GREY,
  BLACK,
};

using dfs_path = std::vector<vertex_id>;
using visited_state = std::vector<Color>;

template <typename F, typename... Args>
concept Callback = std::invocable<F &, const dfs_path &, const visited_state &, Args...>;

struct Noop {
  template <typename... Args> constexpr auto operator()(Args &&.../*unused*/) const noexcept -> void {}
};

struct TrueNoop {
  template <typename... Args> constexpr auto operator()(Args &&.../*unused*/) const noexcept -> bool { return true; }
};

class Graph final {
  struct Frame {
    std::size_t next_neighbor = 0;
    edge_id incoming_edge = kNoEdge;
  };

  std::vector<Edge> edges_;
  std::vector<std::vector<edge_id>> adjacency_;

public:
  explicit Graph(std::size_t vertex_count) : adjacency_(vertex_count) {}

  [[nodiscard]] constexpr auto size() const noexcept -> std::size_t { return adjacency_.size(); }

  auto add_edge(Edge edge) -> edge_id {
    auto id = static_cast<edge_id>(edges_.size());
    adjacency_[edge.from].push_back(id);
    adjacency_[edge.to].push_back(id);
    edges_.push_back(edge);
    return id;
  }

  auto add_edge(vertex_id from, vertex_id destination, edge_weight weight) -> edge_id {
    return add_edge(Edge{.from = from, .to = destination, .weight = weight});
  }

  [[nodiscard]] auto edges() const noexcept -> std::vector<Edge> { return edges_; }

  template <typename AllowEdge = TrueNoop>
    requires std::predicate<AllowEdge &, Edge>
  auto allowed_edges(AllowEdge allow_edge = {}) const noexcept -> std::vector<Edge> {
    auto result = std::vector<Edge>{};
    for (const auto &edge : edges_) {
      if (std::invoke(allow_edge, edge)) {
        result.push_back(edge);
      }
    }
    return result;
  }

  template <Callback<> Enter = Noop, Callback<vertex_id &> BackEdge = Noop, typename AllowEdge = TrueNoop,
            Callback<> Exit = Noop>
    requires std::predicate<AllowEdge &, const dfs_path &, const visited_state &, Edge>

  // NOLINTNEXTLINE(readability-function-size)
  auto dfs(vertex_id start = {}, Enter enter = {}, BackEdge backedge = {}, Exit exit = {}, AllowEdge allow_edge = {},
           visited_state *shared_visited = nullptr) const -> void {
    auto stack = dfs_path{start};
    auto frames = std::vector<Frame>(1);

    auto local_visited = visited_state{};
    auto &visited = shared_visited ? *shared_visited : local_visited;
    visited.resize(adjacency_.size(), Color::WHITE);

    while (!stack.empty()) {
      auto current = stack.back();
      if (visited[current] == Color::WHITE) {
        visited[current] = Color::GREY;
        std::invoke(enter, std::as_const(stack), std::as_const(visited));
      }

      const auto &neighbors = adjacency_[current];
      while (frames.back().next_neighbor < neighbors.size()) {
        auto id = neighbors[frames.back().next_neighbor++];
        const auto &edge = edges_[id];
        auto neighbor = edge.from == current ? edge.to : edge.from;
        if (!std::invoke(allow_edge, std::as_const(stack), std::as_const(visited),
                         Edge{.from = current, .to = neighbor, .weight = edge.weight})) {
          continue;
        }

        if (visited[neighbor] == Color::WHITE) {
          stack.push_back(neighbor);
          frames.push_back({.incoming_edge = id});
          break;
        }

        if (visited[neighbor] == Color::GREY && id != frames.back().incoming_edge) {
          std::invoke(backedge, std::as_const(stack), std::as_const(visited), neighbor);
        }
      }

      if (stack.back() != current) {
        continue;
      }

      visited[current] = Color::BLACK;
      std::invoke(exit, std::as_const(stack), std::as_const(visited));
      stack.pop_back();
      frames.pop_back();
    }
  }

  template <typename AllowEdge = TrueNoop>
    requires std::predicate<AllowEdge &, const dfs_path &, const visited_state &, Edge>
  [[nodiscard]] auto condense(AllowEdge allow_edge = {}) const -> Graph {
    auto components = std::vector<std::size_t>(adjacency_.size(), kNoEdge);
    auto last_component = std::size_t{0};
    auto visited = visited_state(adjacency_.size(), Color::WHITE);

    for (auto vertex = std::size_t{0}; vertex < adjacency_.size(); ++vertex) {
      if (components[vertex] != kNoEdge) {
        continue;
      }

      dfs(
          static_cast<vertex_id>(vertex), Noop{}, Noop{},
          [&](const dfs_path &path, const visited_state &) -> void { components[path.back()] = last_component; },
          allow_edge, &visited);

      ++last_component;
    }
    auto condensed_graph = Graph(last_component);
    for (auto edge : edges()) {
      if (components[edge.from] == components[edge.to]) {
        continue;
      }
      condensed_graph.add_edge(static_cast<vertex_id>(components[edge.from]),
                               static_cast<vertex_id>(components[edge.to]), edge.weight);
    }
    return condensed_graph;
  }

  template <typename AllowEdge = TrueNoop>
    requires std::predicate<AllowEdge &, Edge>
  [[nodiscard]] auto remove_edges(AllowEdge allow_edge = {}) const -> Graph {
    auto result = Graph(size());
    for (auto edge : edges()) {
      if (!std::invoke(allow_edge, edge)) {
        continue;
      }
      result.add_edge(edge);
    }
    return result;
  }
};

auto median_of_edges(Graph const &graph) -> Edge {
  auto edges = graph.edges();
  auto med = edges.begin() + static_cast<std::ptrdiff_t>(edges.size() / 2);
  // `std::nth_element` does not guarantee linear time in the worst case.
  std::nth_element(edges.begin(), med, edges.end(),
                   [](const Edge &lhs, const Edge &rhs) -> bool { return lhs.weight < rhs.weight; });
  return *med;
}

auto solve(Graph const &graph) -> edge_weight {
  auto reduced_graph = graph;

  while (true) {
    auto weight = median_of_edges(reduced_graph).weight;
    auto is_lighter = [weight](const Edge &edge) -> bool { return edge.weight < weight; };
    auto counter = std::size_t{0};
    reduced_graph.dfs(
        vertex_id{0}, [&](const dfs_path &, const visited_state &) -> void { ++counter; }, Noop{}, Noop{},
        [&is_lighter](const dfs_path &, const visited_state &, const Edge &edge) -> bool { return is_lighter(edge); });

    if (counter == reduced_graph.size()) {
      reduced_graph = reduced_graph.remove_edges(is_lighter);
      continue;
    }

    reduced_graph = reduced_graph.condense(
        [weight](const dfs_path &, const visited_state &, const Edge &edge) -> bool { return edge.weight <= weight; });
    if (reduced_graph.size() == 1) {
      return weight;
    }
  }
}

auto run() -> void {
  std::size_t n_vertices = 0;
  std::size_t n_edges = 0;
  std::cin >> n_vertices >> n_edges;

  auto graph = Graph(n_vertices);
  for (std::size_t i = 0; i < n_edges; ++i) {
    vertex_id from = 0;
    vertex_id to = 0;
    edge_weight weight = 0;
    std::cin >> from >> to >> weight;
    graph.add_edge(from - 1, to - 1, weight);
  }

  std::println("{}", solve(graph));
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
