#include <array>
#include <cassert>
#include <cstdio>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>

#include "../solutions.h"

auto Year2015::Day06::Part2(const std::string& input) -> std::string {
  std::string_view in(input.begin(), input.end());

  constexpr std::string_view kTurnOn = "turn on ";
  constexpr std::string_view kTurnOff = "turn off ";
  constexpr std::string_view kToggle = "toggle ";

  enum class Operation {
    TurnOn,
    TurnOff,
    Toggle,
    Unknown,
  };

  std::array<std::array<int, 1000>, 1000> lights;
  for (int x = 0; x < lights.size(); x++) {
    for (int y = 0; y < lights[0].size(); y++) {
      lights[x][y] = 0;
    }
  }

  while (in.size() != 0) {
    Operation op = Operation::Unknown;
    if (in.starts_with(kTurnOn)) {
      op = Operation::TurnOn;
      in = in.substr(kTurnOn.size());
    }
    if (in.starts_with(kTurnOff)) {
      op = Operation::TurnOff;
      in = in.substr(kTurnOff.size());
    }
    if (in.starts_with(kToggle)) {
      op = Operation::Toggle;
      in = in.substr(kToggle.size());
    }
    if (op == Operation::Unknown) {
      throw std::runtime_error("Unknown operation.");
    }

    int x1, y1, x2, y2;
    int len = 0;
    if (std::sscanf(in.data(), "%d,%d through %d,%d%n", &x1, &y1, &x2, &y2,
                    &len) != 4) {
      throw std::runtime_error("Failed to parse coordinates.");
    }
    in = in.substr(len);
    while (in.size() > 0 && (in[0] == '\n' || in[0] == '\r')) {
      in = in.substr(1);
    }

    if (x2 < x1) std::swap(x1, x2);
    if (y2 < y1) std::swap(y1, y2);

    switch (op) {
      case Operation::TurnOn: {
        for (int x = x1; x <= x2; x++) {
          for (int y = y1; y <= y2; y++) {
            lights[x][y]++;
          }
        }
        break;
      }
      case Operation::TurnOff: {
        for (int x = x1; x <= x2; x++) {
          for (int y = y1; y <= y2; y++) {
            lights[x][y] = std::max(0, lights[x][y] - 1);
          }
        }
        break;
      }
      case Operation::Toggle: {
        for (int x = x1; x <= x2; x++) {
          for (int y = y1; y <= y2; y++) {
            lights[x][y] += 2;
          }
        }
        break;
      }
      default:
        std::unreachable();
    }
  }

  int ans = 0;
  for (int x = 0; x < lights.size(); x++) {
    for (int y = 0; y < lights[x].size(); y++) {
      ans += lights[x][y];
    }
  }
  return std::to_string(ans);
}