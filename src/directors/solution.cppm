module;

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <exception>
#include <iostream>
#include <limits>
#include <optional>
#include <print>
#include <span>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

export module directors;

namespace cpp_contests {
namespace {

using employee_id = std::uint32_t;

constexpr employee_id kNull = std::numeric_limits<employee_id>::max();

struct Node {
  employee_id parent = kNull;
  employee_id director = kNull; // Makes sense only for root nodes.
  std::uint8_t rank = 0;
};

struct Query {
  employee_id emp{};
  std::optional<employee_id> manager;
};

class DSU final {
  std::vector<Node> nodes_;

public:
  constexpr explicit DSU(std::size_t n) : nodes_(n) {
    for (employee_id emp = 0; emp < n; ++emp) {
      nodes_[emp].director = emp;
    }
  }

  // NOLINTNEXTLINE(misc-no-recursion)
  [[nodiscard]] constexpr auto root(employee_id emp) noexcept -> employee_id {
    // Ranks remain upper bounds on tree heights after path compression.
    if (nodes_[emp].parent == kNull) {
      return emp;
    }
    return nodes_[emp].parent = root(nodes_[emp].parent);
  }

  [[nodiscard]] constexpr auto director(employee_id emp) noexcept -> employee_id {
    auto emp_root = root(emp);
    return nodes_[emp_root].director;
  }

  [[nodiscard]] constexpr auto add_manager(employee_id emp, employee_id manager) noexcept -> bool {
    auto emp_root = root(emp);
    auto manager_root = root(manager);
    auto emp_director = nodes_[emp_root].director;
    auto director = nodes_[manager_root].director;

    // The DSU root is not necessarily the actual director.
    if (emp_director != emp) {
      return false;
    }

    if (emp_root == manager_root) {
      return false;
    }

    if (nodes_[emp_root].rank > nodes_[manager_root].rank) {
      std::swap(emp_root, manager_root);
    }

    nodes_[emp_root].parent = manager_root;
    if (nodes_[emp_root].rank == nodes_[manager_root].rank) {
      ++nodes_[manager_root].rank;
    }
    nodes_[manager_root].director = director;

    return true;
  }
};

[[nodiscard]] constexpr auto solve(std::span<const Query> queries, employee_id n_emps) -> std::vector<employee_id> {
  auto dsu = DSU(n_emps);
  auto res = std::vector<employee_id>();
  res.reserve(queries.size());

  for (auto query : queries) {
    if (query.manager.has_value()) {
      res.push_back(static_cast<employee_id>(dsu.add_manager(query.emp - 1, query.manager.value() - 1)));
    } else {
      res.push_back(dsu.director(query.emp - 1) + 1);
    }
  }

  return res;
}

auto run([[maybe_unused]] std::span<char *> args) -> void {
  std::size_t n_emps = 0;
  std::size_t n_requests = 0;
  std::cin >> n_emps >> n_requests;

  auto queries = std::vector<Query>(n_requests);
  std::string line;
  for (auto &query : queries) {
    std::getline(std::cin >> std::ws, line);
    auto input = std::istringstream(line);
    input >> query.emp;
    employee_id emp = 0;
    if (input >> emp) {
      query.manager = query.emp;
      query.emp = emp;
    }
  }
  auto res = solve(queries, n_emps);
  for (auto ans : res) {
    std::println("{}", ans);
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
