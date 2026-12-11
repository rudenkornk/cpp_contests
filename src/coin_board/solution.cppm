module;

#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <exception>
#include <iostream>
#include <limits>
#include <print>
#include <span>
#include <vector>

export module coin_board;

namespace cpp_contests {
namespace {

auto constexpr kInf = std::numeric_limits<std::uint8_t>::max();

class Board final {
  std::uint32_t state_;
  std::uint8_t width_;
  std::uint8_t height_;

public:
  // NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
  constexpr Board(std::uint32_t state, std::uint8_t width, std::uint8_t height) noexcept
      : state_{state}, width_{width}, height_{height} {}

  auto operator==(const Board &other) const -> bool = default;

  // NOLINTNEXTLINE(readability-function-size)
  [[nodiscard]] static constexpr auto chessboard(std::uint8_t width, std::uint8_t height, bool first_coin) noexcept
      -> Board {
    std::uint32_t target = 0;
    for (std::size_t row = 0; row < height; ++row) {
      for (std::size_t col = 0; col < width; ++col) {
        if (((row + col) % 2 != 0) != first_coin) {
          target |= std::uint32_t{1} << ((row * width) + col);
        }
      }
    }
    return Board{target, width, height};
  }

  [[nodiscard]] constexpr auto state() const noexcept -> std::uint32_t { return state_; }
  [[nodiscard]] constexpr auto width() const noexcept -> std::uint8_t { return width_; }
  [[nodiscard]] constexpr auto height() const noexcept -> std::uint8_t { return height_; }

  [[nodiscard]] constexpr auto mismatches(bool first_coin) const noexcept -> Board {
    auto target = chessboard(width_, height_, first_coin);
    return Board{state_ ^ target.state_, width_, height_};
  }

  // NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
  [[nodiscard]] constexpr auto distance(std::uint8_t from, std::uint8_t dest) const noexcept -> std::uint8_t {
    auto from_row = from / width_;
    auto from_col = from % width_;
    auto to_row = dest / width_;
    auto to_col = dest % width_;

    return static_cast<std::uint8_t>(std::max(from_row, to_row) - std::min(from_row, to_row) +
                                     std::max(from_col, to_col) - std::min(from_col, to_col));
  }
};

// NOLINTNEXTLINE(misc-no-recursion)
[[nodiscard]] constexpr auto rec_solve(Board mismatches, std::vector<std::uint8_t> &mem) noexcept -> std::uint8_t {
  if (mismatches.state() == 0) {
    return 0;
  }
  if (mem[mismatches.state()] != kInf) {
    return mem[mismatches.state()];
  }

  std::uint8_t mindist = kInf;

  auto first = std::countr_zero(mismatches.state());

  const auto k_remaining = mismatches.state() & (mismatches.state() - 1);
  auto bits = k_remaining;

  while (bits != 0) {
    auto last = std::countr_zero(bits);
    auto next_mask = k_remaining ^ (std::uint32_t{1} << static_cast<unsigned>(last));
    auto next_board = Board{next_mask, mismatches.width(), mismatches.height()};

    auto dist = rec_solve(next_board, mem) + mismatches.distance(first, last);
    mindist = std::min<int>(dist, mindist);
    bits &= bits - 1;
  }
  mem[mismatches.state()] = mindist;

  return mindist;
}

[[nodiscard]] constexpr auto solve(Board board) -> std::uint8_t {
  auto true_mismatches = board.mismatches(true);
  auto false_mismatches = board.mismatches(false);

  auto mem = std::vector<std::uint8_t>(1U << static_cast<unsigned>(board.width() * board.height()), kInf);

  auto true_dist = std::popcount(true_mismatches.state()) % 2 == 0 ? rec_solve(true_mismatches, mem) : kInf;

  auto false_dist = std::popcount(false_mismatches.state()) % 2 == 0 ? rec_solve(false_mismatches, mem) : kInf;

  return std::min(true_dist, false_dist);
}

auto run([[maybe_unused]] std::span<char *> args) -> void {
  unsigned kn = 0;
  unsigned km = 0;
  std::cin >> kn >> km;

  std::uint32_t state = 0;
  for (std::size_t i = 0; i < static_cast<std::size_t>(kn) * km; ++i) {
    char coin = 0;
    std::cin >> coin;
    if (coin == '1') {
      state |= std::uint32_t{1} << i;
    }
  }
  Board const board{state, static_cast<std::uint8_t>(km), static_cast<std::uint8_t>(kn)};

  auto dist = solve(board);
  if (dist == kInf) {
    std::println("-1");
  } else {
    std::println("{}", static_cast<int>(dist));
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
