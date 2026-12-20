#include "parse.h"

#include <cstdint>
#include <format>
#include <limits>
#include <map>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace Year2015::Day07 {

Signal::Signal(uint16_t raw) {
  this->type = SignalType::Raw;
  this->raw = raw;
}

Signal::Signal(const std::string_view& wire) {
  this->type = SignalType::Wire;
  new (&this->wire) std::string(wire);
}

Signal::Signal(const Signal& other) {
  this->type = other.type;
  switch (other.type) {
    case SignalType::Raw:
      this->raw = other.raw;
      break;
    case SignalType::Wire:
      new (&this->wire) std::string(other.wire);
      break;
  }
}
Signal& Signal::operator=(const Signal& other) {
  if (this == &other) return *this;
  this->type = other.type;
  switch (other.type) {
    case SignalType::Raw:
      this->raw = other.raw;
      break;
    case SignalType::Wire:
      new (&this->wire) std::string(other.wire);
      break;
  }
  return *this;
}

Signal::~Signal() {
  if (this->type == SignalType::Wire) {
    this->wire.~basic_string();
  }
}

Connection::Connection(const Signal& unary, const ConnectionType type,
                       const std::string_view& dest) {
  this->type = type;
  new (&this->unary) Signal(unary);
  this->dest = dest;
}
Connection::Connection(const Signal& l, const Signal& r,
                       const ConnectionType type,
                       const std::string_view& dest) {
  new (&this->l) Signal(l);
  new (&this->r) Signal(r);
  this->type = type;
  this->dest = dest;
}

Connection::Connection(const Connection& other) {
  switch (other.type) {
    case ConnectionType::Disjoint:
      this->type = other.type;
      break;
    case ConnectionType::Joint:
    case ConnectionType::JointNOT:
      this->type = other.type;
      new (&this->unary) Signal(other.unary);
      this->dest = other.dest;
      break;
    case ConnectionType::JointAnd:
    case ConnectionType::JointOr:
    case ConnectionType::JointLShift:
    case ConnectionType::JointRShift:
      new (&this->l) Signal(other.l);
      new (&this->r) Signal(other.r);
      this->type = other.type;
      this->dest = other.dest;
      break;
  }
}

Connection& Connection::operator=(const Connection& other) {
  if (this == &other) return *this;
  switch (other.type) {
    case ConnectionType::Disjoint:
      this->type = other.type;
      break;
    case ConnectionType::Joint:
    case ConnectionType::JointNOT:
      this->type = other.type;
      new (&this->unary) Signal(other.unary);
      this->dest = other.dest;
      break;
    case ConnectionType::JointAnd:
    case ConnectionType::JointOr:
    case ConnectionType::JointLShift:
    case ConnectionType::JointRShift:
      new (&this->l) Signal(other.l);
      new (&this->r) Signal(other.r);
      this->type = other.type;
      this->dest = other.dest;
      break;
  }
  return *this;
}

Connection::~Connection() {
  switch (this->type) {
    case ConnectionType::Disjoint:
      break;
    case ConnectionType::Joint:
    case ConnectionType::JointNOT:
      this->unary.~Signal();
      break;
    case ConnectionType::JointAnd:
    case ConnectionType::JointOr:
    case ConnectionType::JointLShift:
    case ConnectionType::JointRShift:
      this->l.~Signal();
      this->r.~Signal();
      break;
  }
}

inline auto parseSignal(std::string_view& in) -> Signal {
  if (in.empty()) {
    throw std::runtime_error("Expected signal, found end of file.");
  }
  if (in[0] >= '0' && in[0] <= '9') {
    uint32_t raw = 0;
    while (!in.empty() && in[0] >= '0' && in[0] <= '9') {
      raw *= 10;
      raw += (in[0] - '0');
      if (raw > std::numeric_limits<uint16_t>::max()) {
        throw std::runtime_error("raw signal greater than u16 limits.");
      }
      in = in.substr(1);
    }
    return Signal(static_cast<uint16_t>(raw));
  } else if (in[0] >= 'a' && in[0] <= 'z') {
    std::string wire = "";
    while (!in.empty() && in[0] >= 'a' && in[0] <= 'z') {
      wire += in[0];
      in = in.substr(1);
    }
    return Signal(wire);
  }
  throw std::runtime_error("signal is neither raw nor wire.");
}

auto parse(const std::string& input) -> std::vector<Connection> {
  std::vector<Connection> connections = {};

  std::string_view in(input.begin(), input.end());
  while (in.size() != 0) {
    if (in[0] == '\n' || in[0] == '\r') {
      in = in.substr(1);
      continue;
    }

    if (in.starts_with("NOT ")) {
      in = in.substr(std::string_view("NOT ").length());

      auto from = parseSignal(in);

      if (!in.starts_with(" -> ")) {
        throw std::runtime_error("Expected destination syntax.");
      }
      in = in.substr(std::string_view(" -> ").length());

      auto dest = parseSignal(in);
      if (dest.type != SignalType::Wire) {
        throw std::runtime_error("Expected wire as a destination");
      }

      connections.emplace_back(from, ConnectionType::JointNOT, dest.wire);
      continue;
    }

    auto a = parseSignal(in);

    if (in.starts_with(" -> ")) {
      in = in.substr(std::string_view(" -> ").length());

      auto to = parseSignal(in);
      if (to.type != SignalType::Wire) {
        throw std::runtime_error("Expected wire as destination");
      }

      connections.emplace_back(a, ConnectionType::Joint, to.wire);
      continue;
    }

    ConnectionType connectionType;
    if (in.starts_with(" OR ")) {
      in = in.substr(std::string_view(" OR ").length());
      connectionType = ConnectionType::JointOr;
    } else if (in.starts_with(" AND ")) {
      in = in.substr(std::string_view(" AND ").length());
      connectionType = ConnectionType::JointAnd;
    } else if (in.starts_with(" LSHIFT ")) {
      in = in.substr(std::string_view(" LSHIFT ").length());
      connectionType = ConnectionType::JointLShift;
    } else if (in.starts_with(" RSHIFT ")) {
      in = in.substr(std::string_view(" RSHIFT ").length());
      connectionType = ConnectionType::JointRShift;
    } else {
      throw std::runtime_error("Unable to detect binary operation.");
    }

    auto b = parseSignal(in);

    if (!in.starts_with(" -> ")) {
      throw std::runtime_error("Syntax error expected '->'");
    }
    in = in.substr(std::string_view(" -> ").length());

    auto dest = parseSignal(in);
    if (dest.type != SignalType::Wire) {
      throw std::runtime_error("Expected wire as destination");
    }

    connections.emplace_back(a, b, connectionType, dest.wire);
  }

  return connections;
}

inline void addSignal(Graph& graph, const Signal& signal) {
  if (signal.type != SignalType::Wire) return;
  auto find = graph.wires.find(signal.wire);
  if (find == graph.wires.end()) {
    graph.wires.emplace(
        signal.wire,
        Connection(Signal(0), ConnectionType::Disjoint, signal.wire));
  };
}

Graph::Graph(const std::vector<Connection>& connections) {
  for (const auto& connection : connections) {
    switch (connection.type) {
      case ConnectionType::Disjoint:
        std::unreachable();
        break;
      case ConnectionType::JointOr:
      case ConnectionType::JointAnd:
      case ConnectionType::JointLShift:
      case ConnectionType::JointRShift:
        addSignal(*this, connection.l);
        addSignal(*this, connection.r);
        this->wires.insert_or_assign(connection.dest, connection);
        break;
      case ConnectionType::Joint:
      case ConnectionType::JointNOT:
        addSignal(*this, connection.unary);
        this->wires.insert_or_assign(connection.dest, connection);
        break;
    }
  }
}

inline uint16_t compute_(const Graph& graph,
                         std::map<std::string, uint16_t>& precomp,
                         const std::string& wire);
inline uint16_t compute_(const Graph& graph,
                         std::map<std::string, uint16_t>& precomp,
                         const Signal& signal) {
  switch (signal.type) {
    case SignalType::Raw:
      return signal.raw;
    case SignalType::Wire:
      return compute_(graph, precomp, signal.wire);
  }
}

inline uint16_t compute_(const Graph& graph,
                         std::map<std::string, uint16_t>& precomp,
                         const std::string& wire) {
  {
    auto find = precomp.find(wire);
    if (find != precomp.end()) {
      return find->second;
    }
  }

  auto find = graph.wires.find(wire);
  if (find == graph.wires.end()) {
    throw std::runtime_error(
        "got to an unknown wire while computing the final signal.");
  }

  uint16_t a, b, result;
  switch (find->second.type) {
    case ConnectionType::Disjoint:
      throw std::runtime_error(std::format(
          "Compute result depends on a wire which isn't connected. {}",
          find->first));
      break;
    case ConnectionType::JointOr:
    case ConnectionType::JointAnd:
    case ConnectionType::JointLShift:
    case ConnectionType::JointRShift:
      a = compute_(graph, precomp, find->second.l);
      b = compute_(graph, precomp, find->second.r);
      break;
    case ConnectionType::Joint:
    case ConnectionType::JointNOT:
      a = compute_(graph, precomp, find->second.unary);
      break;
  }
  switch (find->second.type) {
    case ConnectionType::Disjoint:
      std::unreachable();
      break;
    case ConnectionType::JointOr:
      result = a | b;
      break;
    case ConnectionType::JointAnd:
      result = a & b;
      break;
    case ConnectionType::JointLShift:
      result = a << b;
      break;
    case ConnectionType::JointRShift:
      result = a >> b;
      break;
    case ConnectionType::Joint:
      result = a;
      break;
    case ConnectionType::JointNOT:
      result = ~a;
      break;
  }

  precomp[wire] = result;
  return result;
}

auto Graph::compute(const std::string& wire) -> uint16_t {
  std::map<std::string, uint16_t> precomp;
  return compute_(*this, precomp, wire);
}

}  // namespace Year2015::Day07