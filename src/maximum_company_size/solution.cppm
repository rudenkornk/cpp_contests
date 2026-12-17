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
#include <ranges>
#include <utility>
#include <vector>

export module maximum_company_size;

namespace cpp_contests {
namespace {

using vertex_id = std::uint32_t;
using edge_id = std::uint32_t;

struct Edge {
  vertex_id from;
  vertex_id to;
};

enum class Color : std::uint8_t {
  WHITE,
  GREY,
  BLACK,
};

using dfs_path = std::vector<vertex_id>;
using visited_state = std::vector<Color>;

struct Noop {
  template <typename... Args> constexpr auto operator()(Args &&.../*unused*/) const noexcept -> void {}
};

struct TrueNoop {
  template <typename... Args> constexpr auto operator()(Args &&.../*unused*/) const noexcept -> bool { return true; }
};

template <typename Fn, typename... Args>
concept Callback = std::invocable<Fn &, const dfs_path &, const visited_state &, Args...>;

template <Callback<> Enter = Noop, Callback<> Exit = Noop, typename AllowEdge = TrueNoop,
          Callback<const Edge &> ExamineEdge = Noop>
  requires std::predicate<AllowEdge &, const dfs_path &, const visited_state &, Edge>
struct DFSCallbacks {
  Enter enter = {};
  Exit exit = {};
  AllowEdge allow_edge = {};
  ExamineEdge examine_edge = {};
};

class Graph final {
  struct Frame {
    std::size_t next_neighbor = 0;
  };

  std::vector<Edge> edges_;
  std::vector<std::vector<edge_id>> adjacency_;
  std::vector<std::vector<edge_id>> reversed_adjacency_;

public:
  explicit Graph(std::size_t vertex_count) : adjacency_(vertex_count), reversed_adjacency_(vertex_count) {}

  [[nodiscard]] auto size() const noexcept -> std::size_t { return adjacency_.size(); }

  auto add_edge(vertex_id from, vertex_id destination) -> void {
    auto id = static_cast<edge_id>(edges_.size());
    adjacency_[from].push_back(id);
    reversed_adjacency_[destination].push_back(id);
    edges_.push_back(Edge{.from = from, .to = destination});
  }

  [[nodiscard]] auto sources() const -> std::vector<vertex_id> {
    auto result = std::vector<vertex_id>{};
    for (auto vertex = vertex_id{0}; vertex < size(); ++vertex) {
      if (reversed_adjacency_[vertex].empty()) {
        result.push_back(vertex);
      }
    }
    return result;
  }

  template <bool Reversed = false, typename... Callbacks>
  // NOLINTNEXTLINE(readability-function-size)
  auto dfs(vertex_id start, DFSCallbacks<Callbacks...> callbacks, visited_state &visited) const -> void {
    const auto &adjacency = Reversed ? reversed_adjacency_ : adjacency_;
    auto stack = dfs_path{start};
    auto frames = std::vector<Frame>(1);

    while (!stack.empty()) {
      auto current = stack.back();
      if (visited[current] == Color::WHITE) {
        visited[current] = Color::GREY;
        std::invoke(callbacks.enter, std::as_const(stack), std::as_const(visited));
      }

      const auto &neighbors = adjacency[current];
      while (frames.back().next_neighbor < neighbors.size()) {
        auto id = neighbors[frames.back().next_neighbor++];
        const auto &edge = edges_[id];
        auto neighbor = Reversed ? edge.from : edge.to;
        const auto traversed_edge = Edge{.from = current, .to = neighbor};
        if (!std::invoke(callbacks.allow_edge, std::as_const(stack), std::as_const(visited), Edge{traversed_edge})) {
          continue;
        }
        std::invoke(callbacks.examine_edge, std::as_const(stack), std::as_const(visited), traversed_edge);

        if (visited[neighbor] == Color::WHITE) {
          stack.push_back(neighbor);
          frames.emplace_back();
          break;
        }
      }

      if (stack.back() != current) {
        continue;
      }

      visited[current] = Color::BLACK;
      std::invoke(callbacks.exit, std::as_const(stack), std::as_const(visited));
      stack.pop_back();
      frames.pop_back();
    }
  }

  [[nodiscard]] auto condense() const -> std::pair<Graph, std::vector<vertex_id>> {
    auto order = std::vector<vertex_id>{};
    order.reserve(size());
    auto visited = visited_state(size(), Color::WHITE);
    for (auto vertex = vertex_id{0}; vertex < size(); ++vertex) {
      if (visited[vertex] == Color::BLACK) {
        continue;
      }
      dfs(vertex, DFSCallbacks{.exit = [&](const dfs_path &path, const visited_state &) -> void {
            order.push_back(path.back());
          }},
          visited);
    }

    visited.assign(size(), Color::WHITE);
    auto components = std::vector<vertex_id>(size(), std::numeric_limits<vertex_id>::max());
    auto component_count = vertex_id{0};
    for (auto vertex : order | std::views::reverse) {
      if (visited[vertex] == Color::BLACK) {
        continue;
      }
      dfs<true>(vertex, DFSCallbacks{.exit = [&](const dfs_path &path, const visited_state &) -> void {
                  components[path.back()] = component_count;
                }},
                visited);
      ++component_count;
    }

    auto condensed = Graph(component_count);
    for (const auto &edge : edges_) {
      if (components[edge.from] != components[edge.to]) {
        condensed.add_edge(components[edge.from], components[edge.to]);
      }
    }
    return {std::move(condensed), std::move(components)};
  }
};

auto solve(const Graph &graph) -> std::size_t {
  auto [condensed, components] = graph.condense();
  auto sizes = std::vector<std::size_t>(condensed.size());
  for (auto component : components) {
    ++sizes[component];
  }
  auto sources = condensed.sources();
  auto chosen = *std::ranges::min_element(sources, {}, [&](vertex_id vertex) -> auto { return sizes[vertex]; });
  return graph.size() - sizes[chosen] + 1;
}

auto run() -> void {
  auto candidate_count = std::size_t{0};
  auto game_count = std::size_t{0};
  std::cin >> candidate_count >> game_count;
  auto graph = Graph(candidate_count);

  for (std::size_t i = 0; i < game_count; ++i) {
    auto first = vertex_id{0};
    auto second = vertex_id{0};
    auto result = 0;
    std::cin >> first >> second >> result;
    if (result == 1) {
      graph.add_edge(first - 1, second - 1);
    } else if (result == 2) {
      graph.add_edge(second - 1, first - 1);
    }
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
