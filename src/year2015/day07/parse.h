#ifndef ADVENT_OF_CODE_YEAR2015_DAY07_PARSE_H
#define ADVENT_OF_CODE_YEAR2015_DAY07_PARSE_H

#include <cstdint>
#include <map>
#include <string>
#include <string_view>
#include <vector>

namespace Year2015::Day07 {

enum class ConnectionType {
  JointAnd,
  JointOr,
  JointLShift,
  JointRShift,
  JointNOT,
  Joint,
  Disjoint,
};

enum class SignalType {
  Wire,
  Raw,
};

struct Signal {
  SignalType type;
  union {
    std::string wire;
    uint16_t raw;
  };
  Signal(const uint16_t raw);
  Signal(const std::string_view& wire);
  Signal(const Signal& other);
  Signal& operator=(const Signal& other);
  ~Signal();
};

struct Connection {
  ConnectionType type;
  union {
    Signal unary;
    struct {
      Signal l, r;
    };
  };
  std::string dest;
  Connection(const Signal& unary, const ConnectionType type,
             const std::string_view& dest);
  Connection(const Signal& l, const Signal& r, const ConnectionType type,
             const std::string_view& dest);
  Connection(const Connection& other);
  Connection& operator=(const Connection& other);
  ~Connection();
};

auto parse(const std::string& input) -> std::vector<Connection>;

struct Graph {
  std::map<std::string, Connection> wires;

  Graph(const std::vector<Connection>& connections);
  auto compute(const std::string& wire) -> uint16_t;
};

}  // namespace Year2015::Day07

#endif