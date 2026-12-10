module;

#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <exception>
#include <functional>
#include <iostream>
#include <optional>
#include <print>
#include <queue>
#include <ranges>
#include <span>
#include <utility>
#include <vector>

export module postal_robot;

namespace cpp_contests {
namespace {

using usize = std::uint16_t;

enum class Direction : std::uint8_t {
  Up,
  Right,
  Down,
  Left,
};

enum class Turn : std::uint8_t {
  Left,
  Right,
};

constexpr auto rotate(Direction direction, int offset) -> Direction {
  constexpr int k_count = 4;
  return static_cast<Direction>((static_cast<int>(direction) + offset + k_count) % k_count);
}

constexpr auto opposite(Turn turn) -> Turn { return turn == Turn::Left ? Turn::Right : Turn::Left; }

// NOLINTBEGIN(misc-non-private-member-variables-in-classes)
struct Point {
  usize row;
  usize col;

  constexpr auto operator==(const Point &other) const noexcept -> bool = default;
};

struct State {
  Direction direction : 2 = Direction::Up;
  Turn turn : 1 = Turn::Left;

  constexpr static std::uint8_t kStates = 8;

  constexpr auto operator==(const State &other) const noexcept -> bool = default;
};

struct NullableState {
  Direction direction : 2 = Direction::Up;
  Turn turn : 1 = Turn::Left;
  bool has_value : 1 = false;

  constexpr NullableState() noexcept = default;
  // NOLINTNEXTLINE(google-explicit-constructor,hicpp-explicit-conversions)
  constexpr NullableState(State state) noexcept : direction(state.direction), turn(state.turn), has_value(true) {}
  constexpr auto operator==(const NullableState &other) const noexcept -> bool = default;
};
// NOLINTEND(misc-non-private-member-variables-in-classes)

static_assert(sizeof(State) == 1);
static_assert(sizeof(NullableState) == 1);

struct StatePoint {
  Point point;
  State state;
};

class Field {
  std::vector<bool> data_;
  Point size_;

public:
  Field(std::vector<bool> data, Point size) : data_(std::move(data)), size_(size) {}

  auto operator[](Point point) const -> bool { return data_[(point.row * size_.col) + point.col]; }

  [[nodiscard]] auto size() const -> Point { return size_; }

  [[nodiscard]] auto get_neighbor(Point point, Direction direction) const -> std::optional<Point> {
    // clang-format off
    switch (direction) {
      case Direction::Up:    --point.row; break;
      case Direction::Down:  ++point.row; break;
      case Direction::Left:  --point.col; break;
      case Direction::Right: ++point.col; break;
    }
    // clang-format on

    if (point.row >= size_.row || point.col >= size_.col) {
      return std::nullopt;
    }

    if (!(*this)[point]) {
      return std::nullopt;
    }

    return point;
  }
};

class OrderedField {
  Field field_;
  std::vector<NullableState> parents_;
  Point size_;

  [[nodiscard]] auto index(Point point, State state) const -> std::size_t {
    return (((static_cast<std::size_t>(point.row) * size_.col) + point.col) * State::kStates) +
           (static_cast<std::size_t>(state.direction) * 2) + static_cast<std::size_t>(state.turn);
  }

public:
  explicit OrderedField(Field field)
      : field_(std::move(field)),
        parents_(static_cast<std::size_t>(field_.size().row) * field_.size().col * State::kStates, NullableState{}),
        size_(field_.size()) {}

  auto parent(Point point, State state) -> NullableState & { return parents_[index(point, state)]; }

  [[nodiscard]] auto parent(Point point, State state) const -> const NullableState & {
    return parents_[index(point, state)];
  }

  template <typename Callback> auto for_each_neighbor(StatePoint point, Callback const &callback) const -> void {
    const auto [position, state] = point;

    auto visit = [&](Direction direction, Turn turn) -> auto {
      if (auto next = field_.get_neighbor(position, direction)) {
        callback(StatePoint{.point = *next, .state = State{.direction = direction, .turn = turn}});
      }
    };

    const auto k_turn = opposite(state.turn);

    visit(state.direction, state.turn);
    visit(rotate(state.direction, 2), state.turn);
    visit(rotate(state.direction, k_turn == Turn::Left ? -1 : 1), k_turn);
  }

  [[nodiscard]] auto restore_path(Point start, StatePoint curr) const -> std::vector<Point> {
    auto path = std::vector<Point>{curr.point};

    while (curr.point != start) {
      const auto k_parent = parent(curr.point, curr.state);
      if (!k_parent.has_value) {
        return {};
      }

      auto previous = field_.get_neighbor(curr.point, rotate(curr.state.direction, 2));
      assert(previous.has_value());
      curr.point = *previous;
      curr.state = State{.direction = k_parent.direction, .turn = k_parent.turn};

      path.push_back(curr.point);
    }

    std::ranges::reverse(path);
    return path;
  }

  [[nodiscard]] auto restore_path(Point start, Point end) const -> std::vector<Point> {
    for (auto [direction, turn] :
         std::views::cartesian_product(std::array{Direction::Up, Direction::Right, Direction::Down, Direction::Left},
                                       std::array{Turn::Left, Turn::Right})) {
      State const state{.direction = direction, .turn = turn};
      if (parent(end, state).has_value) {
        return restore_path(start, StatePoint{.point = end, .state = state});
      }
    }

    return {};
  }

  auto bfs(Point start, Point end) -> std::vector<Point> {
    auto queue = std::queue<StatePoint>{};

    for (auto [direction, turn] :
         std::views::cartesian_product(std::array{Direction::Up, Direction::Right, Direction::Down, Direction::Left},
                                       std::array{Turn::Left, Turn::Right})) {
      State const state{.direction = direction, .turn = turn};
      parent(start, state) = state;
      queue.push(StatePoint{.point = start, .state = state});
    }

    auto callback = [&](StatePoint curr, StatePoint neighbor) -> void {
      auto &&neighbor_parent = parent(neighbor.point, neighbor.state);
      if (neighbor_parent.has_value) {
        return;
      }
      neighbor_parent = curr.state;
      queue.push(neighbor);
    };

    while (!queue.empty()) {
      auto curr = queue.front();
      queue.pop();

      if (curr.point == end) {
        break;
      }

      for_each_neighbor(curr, std::bind_front(callback, curr));
    }

    return restore_path(start, end);
  }
};

auto run([[maybe_unused]] std::span<char *> args) -> void {
  Point size{};
  std::cin >> size.row >> size.col;
  auto field_data = std::vector<bool>(static_cast<std::size_t>(size.row) * size.col, false);

  for (std::uint16_t i = 0; i < size.row; ++i) {
    for (std::uint16_t j = 0; j < size.col; ++j) {
      char kc = 0;
      std::cin >> kc;
      field_data[(i * size.col) + j] = (kc == '.');
    }
  }

  auto field = Field{std::move(field_data), size};
  Point start{};
  Point end{};
  std::cin >> start.row >> start.col;
  std::cin >> end.row >> end.col;
  start.row--;
  start.col--;
  end.row--;
  end.col--;

  auto ordered_field = OrderedField{std::move(field)};
  auto res = ordered_field.bfs(start, end);
  if (res.empty()) {
    std::println("-1");
    return;
  }

  std::println("{}", res.size() - 1);
  for (const auto &point : res) {
    std::println("{} {}", point.row + 1, point.col + 1);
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
