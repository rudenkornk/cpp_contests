module;

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <exception>
#include <functional>
#include <iostream>
#include <limits>
#include <numeric>
#include <print>
#include <ranges>
#include <span>
#include <utility>
#include <vector>

export module lonely_camel;

namespace cpp_contests {
namespace {

// Large enough for the maximum number of vertices and edges.
using e_size = std::uint16_t;

using distance = std::uint16_t;

auto constexpr kInf = std::numeric_limits<distance>::max();

struct Edge {
  e_size to;
  std::uint8_t weight;
};

struct Query {
  e_size from;
  e_size to;
};

using graph_type = std::vector<std::vector<Edge>>;

// Reuse the workspace to avoid thousands of allocations for repeated BFS calls.
template <std::size_t N> struct BFSWorkspace {
  std::vector<distance> dist;
  std::array<std::vector<e_size>, N> buckets;
};

// NOLINTNEXTLINE(readability-function-size)
template <std::size_t N> auto bfs(graph_type const &graph, e_size from, BFSWorkspace<N> &work) -> void {
  work.dist.assign(graph.size(), kInf);
  for (auto &bucket : work.buckets) {
    bucket.clear();
  }

  work.dist[from] = 0;
  work.buckets[0].push_back(from);
  e_size current_dist = 0;

  while (true) {
    while (!work.buckets[0].empty()) {
      auto curr = work.buckets[0].back();
      work.buckets[0].pop_back();

      if (work.dist[curr] != current_dist) {
        // A better path has already been found.
        // No need to process this vertex again.
        continue;
      }

      for (auto &&neighbor : graph[curr]) {
        auto new_dist = work.dist[curr] + neighbor.weight;
        if (new_dist < work.dist[neighbor.to]) {
          work.dist[neighbor.to] = new_dist;
          work.buckets.at(neighbor.weight).push_back(neighbor.to);
        }
      }
    }

    auto shift = std::ranges::find_if(work.buckets, [](const auto &bucket) -> bool { return !bucket.empty(); });
    if (shift == work.buckets.end()) {
      break;
    }

    current_dist += std::distance(work.buckets.begin(), shift);
    std::ranges::rotate(work.buckets, shift);
  }
}

[[nodiscard]] auto solve(graph_type const &graph, std::span<const Query> queries) -> std::vector<distance> {
  auto indices = std::vector<e_size>(queries.size());
  std::ranges::iota(indices, 0);
  std::ranges::sort(indices, {}, [&](e_size idx) -> e_size { return queries[idx].from; });

  auto workspace = BFSWorkspace<3>{};
  auto res = std::vector<distance>(queries.size(), kInf);

  for (auto first = indices.begin(); first != indices.end();) {
    auto last = std::ranges::adjacent_find(first, indices.end(), std::not_equal_to{},
                                           [&](e_size idx) -> e_size { return queries[idx].from; });

    if (last != indices.end()) {
      ++last;
    }

    auto group = std::ranges::subrange(first, last);
    bfs(graph, queries[*group.begin()].from, workspace);
    for (auto el : group) {
      res[el] = workspace.dist[queries[el].to];
    }

    first = last;
  }

  return res;
}

auto run([[maybe_unused]] std::span<char *> args) -> void {
  e_size n_vertices = 0;
  e_size n_edges = 0;
  std::cin >> n_vertices >> n_edges;

  auto graph = graph_type(n_vertices);
  for (e_size i = 0; i < n_edges; ++i) {
    e_size from = 0;
    e_size to = 0;
    unsigned int weight = 0;
    std::cin >> from >> to >> weight;
    graph[from - 1].push_back(Edge{.to = static_cast<e_size>(to - 1), .weight = static_cast<std::uint8_t>(weight)});
  }

  e_size n_queries = 0;
  std::cin >> n_queries;
  auto queries = std::vector<Query>(n_queries);
  for (auto &query : queries) {
    std::cin >> query.from >> query.to;
    --query.from;
    --query.to;
  }

  auto res = solve(graph, queries);
  for (auto dist : res) {
    if (dist == kInf) {
      std::println("-1");
    } else {
      std::println("{}", dist);
    }
  }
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
  } catch (const std::exception &error) {
    std::cerr << error.what() << "\n";
    return 1;
  }
}
#pragma GCC diagnostic pop
