
#include "common.h"

#include <algorithm>
#include <cstddef>
#include <cstdio>
#include <ranges>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

#include "../../helpers/parser.h"

namespace Year2015::Day18 {

auto parse(const std::string_view& input)
    -> std::vector<std::vector<std::pair<bool, bool>>> {
  auto lights = Helpers::Parser(input).lines() |
                std::ranges::views::transform([](const Helpers::Parser& line) {
                  const auto parsedLine =
                      line.get() |
                      std::ranges::views::transform([](const char ch) {
                        switch (ch) {
                          case '#':
                            return true;
                          case '.':
                            return false;
                          default:
                            throw std::runtime_error("Invalid input.");
                        }
                      }) |
                      std::ranges::views::transform([](const bool value) {
                        return std::make_pair(value, false);
                      }) |
                      std::ranges::to<std::vector>();

                  if (parsedLine.size() != N) {
                    throw std::runtime_error(std::format(
                        "Expected line to have exactly {} characters, found {}",
                        N, parsedLine.size()));
                  }

                  return parsedLine;
                }) |
                std::ranges::to<std::vector>();
  if (lights.size() != N) {
    throw std::runtime_error(
        std::format("Expected {} lines, found {}", N, lights.size()));
  }
  return lights;
}

inline auto proximity_count(
    const std::vector<std::vector<std::pair<bool, bool>>>& lights, ssize_t x,
    ssize_t y) -> int {
  int count = 0;
  for (ssize_t xi = std::max(x - 1, static_cast<ssize_t>(0));
       xi <= std::min(static_cast<ssize_t>(N) - 1, x + 1); xi++) {
    for (ssize_t yi = std::max(y - 1, static_cast<ssize_t>(0));
         yi <= std::min(static_cast<ssize_t>(N) - 1, y + 1); yi++) {
      if (x == xi && y == yi) continue;
      if (lights[xi][yi].first) {
        count++;
      }
    }
  }
  return count;
}
auto count_on(const std::vector<std::vector<std::pair<bool, bool>>>& lights)
    -> int {
  int count = 0;
  for (size_t x = 0; x < N; x++) {
    for (size_t y = 0; y < N; y++) {
      if (lights[x][y].first) {
        count++;
      }
    }
  }
  return count;
}

void simulate(std::vector<std::vector<std::pair<bool, bool>>>& lights) {
  // Calculate in place
  for (size_t x = 0; x < N; x++) {
    for (size_t y = 0; y < N; y++) {
      const auto count = proximity_count(lights, x, y);
      if (lights[x][y].first) {
        if (count == 2 || count == 3) {
          lights[x][y].second = true;
        } else {
          lights[x][y].second = false;
        }
      } else {
        if (count == 3) {
          lights[x][y].second = true;
        } else {
          lights[x][y].second = false;
        }
      }
    }
  }

  // Rotate to the new state
  for (size_t x = 0; x < N; x++) {
    for (size_t y = 0; y < N; y++) {
      lights[x][y].first = lights[x][y].second;
    }
  }
}
}  // namespace Year2015::Day18