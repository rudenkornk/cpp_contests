module;

#include <cstddef>
#include <cstdint>
#include <exception>
#include <iostream>
#include <limits>
#include <print>
#include <random>
#include <ranges>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

export module encrypted_message;

namespace cpp_contests {
namespace {

using node_index = std::uint16_t;
using node_size = std::uint16_t;
using priority_type = std::uint16_t;
using seed_type = std::uint16_t;

constexpr auto kNull = std::numeric_limits<node_index>::max();

struct Node {
  priority_type priority;
  node_size size = 1;
  node_index left = kNull;
  node_index right = kNull;
  char value;
};

struct Shift {
  node_index left;
  node_index right;
  node_size shift;
};

class Treap final {
  node_index root_;
  std::vector<Node> nodes_;

  constexpr auto update_size(node_index node) noexcept -> void {
    if (node == kNull) {
      return;
    }
    nodes_[node].size = 1 + size(nodes_[node].left) + size(nodes_[node].right);
  }

public:
  constexpr Treap(node_index root, std::vector<Node> nodes) noexcept : root_(root), nodes_(std::move(nodes)) {}
  [[nodiscard]] static auto build(std::string_view chars, seed_type seed = 0) -> Treap {
    auto rng = std::mt19937(seed);

    auto treap = Treap(kNull, {});
    treap.nodes_.reserve(chars.size());

    for (char const ch : chars) {
      auto priority = static_cast<priority_type>(rng());

      treap.nodes_.push_back(Node{.priority = priority, .value = ch});
      treap.merge(static_cast<node_index>(treap.nodes_.size() - 1));
    }
    return treap;
  }

  [[nodiscard]] constexpr auto size(node_index node) const noexcept -> node_size {
    return node == kNull ? 0 : nodes_[node].size;
  }

  constexpr auto merge(node_index node) noexcept -> void { root_ = merge(root_, node); }
  // NOLINTNEXTLINE(misc-no-recursion)
  [[nodiscard]] constexpr auto merge(node_index left, node_index right) noexcept -> node_index {
    if (left == kNull) {
      return right;
    }
    if (right == kNull) {
      return left;
    }

    if (nodes_[left].priority > nodes_[right].priority) {
      nodes_[left].right = merge(nodes_[left].right, right);
      update_size(left);
      return left;
    }

    nodes_[right].left = merge(left, nodes_[right].left);
    update_size(right);
    return right;
  }

  // NOLINTNEXTLINE(misc-no-recursion)
  [[nodiscard]] constexpr auto split(node_index root, node_size count) noexcept -> std::pair<node_index, node_index> {
    if (root == kNull) {
      return {kNull, kNull};
    }

    if (size(nodes_[root].left) >= count) {
      auto [left, right] = split(nodes_[root].left, count);
      nodes_[root].left = right;
      update_size(root);
      return {left, root};
    }

    auto [left, right] = split(nodes_[root].right, count - size(nodes_[root].left) - 1);

    nodes_[root].right = left;
    update_size(root);
    return {root, right};
  }

  constexpr auto rotate_left(Shift shift) noexcept -> void {
    auto [first, other] = split(root_, shift.left);
    auto [left_part, remaining] = split(other, shift.shift);
    auto [right_part, last] = split(remaining, shift.right - shift.left + 1 - shift.shift);

    root_ = merge(merge(merge(first, right_part), left_part), last);
  }

  // NOLINTNEXTLINE(misc-no-recursion)
  constexpr auto traverse_in_order(node_index root, std::string &result) const -> void {
    if (root == kNull) {
      return;
    }

    traverse_in_order(nodes_[root].left, result);
    result.push_back(nodes_[root].value);
    traverse_in_order(nodes_[root].right, result);
  }
  [[nodiscard]] constexpr auto to_string() const -> std::string {
    std::string result;
    result.reserve(size(root_));
    traverse_in_order(root_, result);
    return result;
  }
};

auto run([[maybe_unused]] std::span<char *> args) -> void {
  std::string message;
  std::cin >> message;

  std::size_t n_shifts = 0;
  std::cin >> n_shifts;
  auto shifts = std::vector<Shift>(n_shifts);
  for (auto &shift : shifts) {
    std::cin >> shift.left >> shift.right >> shift.shift;
    --shift.left;
    --shift.right;
  }

  auto treap = Treap::build(message, 0);
  for (auto shift : shifts | std::views::reverse) {
    treap.rotate_left(shift);
  }
  std::println("{}", treap.to_string());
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
