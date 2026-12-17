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

export module minimum_road_cost;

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
using bridge_list = std::vector<Edge>;
using component_ids = std::vector<std::size_t>;

template <typename F, typename... Args>
concept Callback = std::invocable<F &, const dfs_path &, const visited_state &, Args...>;

struct Noop {
  template <typename... Args> constexpr auto operator()(Args &&.../*unused*/) const noexcept -> void {}
};

struct TrueNoop {
  template <typename... Args> constexpr auto operator()(Args &&.../*unused*/) const noexcept -> bool { return true; }
};

template <Callback<> Enter = Noop, Callback<> Exit = Noop, typename AllowEdge = TrueNoop,
          Callback<const Edge &> ExamineEdge = Noop>
  requires std::predicate<AllowEdge &, const dfs_path &, const visited_state &, Edge>
struct DFSCallbacks {
  Enter enter = {};
  Exit exit = {};
  AllowEdge allow_edge = {};
  ExamineEdge examine_edge = {};
};

template <bool Oriented = true> class Graph final {
  struct Frame {
    std::size_t next_neighbor = 0;
  };

  std::vector<Edge> edges_;
  std::vector<std::vector<edge_id>> adjacency_;
  std::vector<std::vector<edge_id>> reversed_adjacency_;

public:
  explicit Graph(std::size_t vertex_count)
      : adjacency_(vertex_count), reversed_adjacency_(Oriented ? vertex_count : 0) {}

  [[nodiscard]] constexpr auto size() const noexcept -> std::size_t { return adjacency_.size(); }

  auto add_edge(Edge edge) -> edge_id {
    auto id = static_cast<edge_id>(edges_.size());
    adjacency_[edge.from].push_back(id);
    if constexpr (Oriented) {
      reversed_adjacency_[edge.to].push_back(id);
    } else {
      adjacency_[edge.to].push_back(id);
    }
    edges_.push_back(edge);
    return id;
  }

  auto add_edge(vertex_id from, vertex_id destination, edge_weight weight) -> edge_id {
    return add_edge(Edge{.from = from, .to = destination, .weight = weight});
  }

  [[nodiscard]] auto edges() const noexcept -> std::vector<Edge> { return edges_; }

  template <bool Reversed = false> auto edge_ids(vertex_id vertex) -> std::vector<edge_id> const & {
    if constexpr (Oriented && Reversed) {
      return reversed_adjacency_[vertex];
    } else {
      return adjacency_[vertex];
    }
  }

  template <bool Reversed = false> [[nodiscard]] auto sources() const -> std::vector<vertex_id> {
    if constexpr (!Oriented) {
      return {};
    }

    const auto &incoming = Reversed ? adjacency_ : reversed_adjacency_;
    auto sources = std::vector<vertex_id>{};
    for (auto vertex = vertex_id{0}; vertex < incoming.size(); ++vertex) {
      if (incoming[vertex].empty()) {
        sources.push_back(vertex);
      }
    }
    return sources;
  }

  template <bool Reversed = false> [[nodiscard]] auto sinks() const -> std::vector<vertex_id> {
    return sources<!Reversed>();
  }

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

  template <bool Reversed = false, typename... Callbacks>
  // NOLINTNEXTLINE(readability-function-size)
  auto dfs(vertex_id start = {}, DFSCallbacks<Callbacks...> callbacks = {},
           visited_state *shared_visited = nullptr) const -> void {
    const auto &adjacency = Oriented && Reversed ? reversed_adjacency_ : adjacency_;
    auto stack = dfs_path{start};
    auto frames = std::vector<Frame>(1);

    auto local_visited = visited_state{};
    auto &visited = shared_visited ? *shared_visited : local_visited;
    visited.resize(adjacency_.size(), Color::WHITE);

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
        auto neighbor = neighbor_of<Reversed>(edge, current);
        const auto k_traversed_edge = Edge{.from = current, .to = neighbor, .weight = edge.weight};
        if (!std::invoke(callbacks.allow_edge, std::as_const(stack), std::as_const(visited), Edge{k_traversed_edge})) {
          continue;
        }
        std::invoke(callbacks.examine_edge, std::as_const(stack), std::as_const(visited), k_traversed_edge);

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

  template <typename AllowEdge = TrueNoop>
    requires std::predicate<AllowEdge &, const dfs_path &, const visited_state &, Edge>
  auto condense(AllowEdge allow_edge = {}) const -> std::pair<Graph, component_ids> {
    if constexpr (Oriented) {
      return kosaraju(allow_edge);
    } else {
      return connected_components(allow_edge);
    }
  }

  template <typename AllowEdge = TrueNoop>
    requires std::predicate<AllowEdge &, Edge>
  auto remove_edges(AllowEdge allow_edge = {}) const -> Graph {
    auto result = Graph(size());
    for (auto edge : edges()) {
      if (!std::invoke(allow_edge, edge)) {
        continue;
      }
      result.add_edge(edge);
    }
    return result;
  }

  // NOLINTNEXTLINE(readability-function-size)
  [[nodiscard]] auto compute_bridges() const -> bridge_list
    requires(!Oriented)
  {
    auto constexpr k_null = std::numeric_limits<std::size_t>::max();
    auto timer = std::size_t{0};
    auto tin = std::vector<std::size_t>(adjacency_.size(), k_null);
    auto low = std::vector<std::size_t>(adjacency_.size(), k_null);
    auto parent_weights = std::vector<edge_weight>(adjacency_.size());
    auto bridges = bridge_list{};

    auto enter = [&](const dfs_path &path, const visited_state &) -> void {
      auto current = path.back();
      tin[current] = low[current] = timer++;
    };

    auto examine_edge = [&](const dfs_path &path, const visited_state &visited, Edge const &edge) -> void {
      if (visited[edge.to] != Color::GREY) {
        return;
      }
      // Back edge.
      if (path.size() > 1 && path[path.size() - 2] == edge.to) {
        parent_weights[path.back()] = edge.weight;
        return;
      }
      auto current = path.back();
      low[current] = std::min(low[current], tin[edge.to]);
    };

    auto exit = [&](const dfs_path &path, const visited_state &) -> void {
      auto current = path.back();
      if (path.size() > 1) {
        auto parent = path[path.size() - 2];
        low[parent] = std::min(low[parent], low[current]);
        if (low[current] > tin[parent]) {
          bridges.emplace_back(parent, current, parent_weights[current]);
        }
      }
    };

    dfs(0, DFSCallbacks{.enter = enter, .exit = exit, .examine_edge = examine_edge});

    return bridges;
  }

  [[nodiscard]] auto bridge_tree(const bridge_list &bridges) const -> std::pair<Graph, component_ids>
    requires(!Oriented)
  {
    auto bridge_parent = std::vector<vertex_id>(adjacency_.size(), kNoEdge);
    for (const auto &bridge : bridges) {
      bridge_parent[bridge.to] = bridge.from;
    }

    auto allow_edge = [&](Edge edge) -> bool {
      return bridge_parent[edge.from] != edge.to && bridge_parent[edge.to] != edge.from;
    };

    return connected_components(allow_edge);
  }

private:
  template <bool Reversed> static auto neighbor_of(const Edge &edge, vertex_id current) -> vertex_id {
    if constexpr (Oriented) {
      return Reversed ? edge.from : edge.to;
    } else {
      return edge.from == current ? edge.to : edge.from;
    }
  }

  template <typename AllowEdge> auto kosaraju(AllowEdge &allow_edge) const {
    auto order = std::vector<vertex_id>();
    order.reserve(adjacency_.size());
    auto visited = visited_state(adjacency_.size(), Color::WHITE);

    for (auto vertex = std::size_t{0}; vertex < adjacency_.size(); ++vertex) {
      if (visited[vertex] == Color::BLACK) {
        continue;
      }

      dfs(static_cast<vertex_id>(vertex),
          DFSCallbacks{
              .exit = [&](const dfs_path &path, const visited_state &) -> void { order.push_back(path.back()); },
              .allow_edge = allow_edge,
          },
          &visited);
    }

    visited.assign(adjacency_.size(), Color::WHITE);
    auto components = component_ids(adjacency_.size(), kNoEdge);
    auto last_component = std::size_t{0};
    for (auto vertex : order | std::views::reverse) {
      if (visited[vertex] == Color::BLACK) {
        continue;
      }

      dfs<true>(vertex,
                DFSCallbacks{
                    .exit = [&](const dfs_path &path, const visited_state &) -> void {
                      components[path.back()] = last_component;
                    },
                    .allow_edge = allow_edge,
                },
                &visited);
      ++last_component;
    }

    return contract(last_component, std::move(components));
  }

  template <typename AllowEdge> auto connected_components(AllowEdge &allow_edge) const {
    auto visited = visited_state(size(), Color::WHITE);
    auto components = component_ids(size(), kNoEdge);
    auto last_component = std::size_t{0};
    for (auto vertex = vertex_id{0}; vertex < size(); ++vertex) {
      if (visited[vertex] != Color::WHITE) {
        continue;
      }
      dfs(vertex,
          DFSCallbacks{
              .exit = [&](const dfs_path &path, const visited_state &) -> void {
                components[path.back()] = last_component;
              },
              .allow_edge = allow_edge,
          },
          &visited);
      ++last_component;
    }
    return contract(last_component, std::move(components));
  }

  [[nodiscard]] auto contract(std::size_t component_count, component_ids components) const {
    auto condensed_graph = Graph(component_count);
    for (const auto &edge : edges_) {
      auto from = components[edge.from];
      auto to = components[edge.to];
      if (from != to) {
        condensed_graph.add_edge(static_cast<vertex_id>(from), static_cast<vertex_id>(to), edge.weight);
      }
    }
    return std::pair{std::move(condensed_graph), std::move(components)};
  }
};

auto solve(Graph<false> const &graph) -> edge_weight {
  auto bridges = graph.compute_bridges();

  auto res = std::ranges::min_element(bridges, {}, &Edge::weight);
  if (res == bridges.end()) {
    return std::numeric_limits<edge_weight>::max();
  }
  return res->weight;
}

auto run() -> void {
  auto city_count = std::size_t{0};
  auto road_count = std::size_t{0};
  std::cin >> city_count >> road_count;
  auto graph = Graph<false>(city_count);

  for (std::size_t i = 0; i < road_count; ++i) {
    auto from = vertex_id{0};
    auto to = vertex_id{0};
    auto weight = edge_weight{0};
    std::cin >> from >> to >> weight;
    graph.add_edge(from - 1, to - 1, weight);
  }
  auto result = solve(graph);
  if (result == std::numeric_limits<edge_weight>::max()) {
    std::println("-1");
  } else {
    std::println("{}", result);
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
