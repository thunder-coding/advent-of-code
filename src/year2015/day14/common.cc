#include "common.h"

#include <string_view>
#include <vector>

#include "../../helpers/parser.h"

namespace Year2015::Day14 {
auto parse(const std::string_view& input) -> std::vector<Reindeer> {
  std::vector<Reindeer> reindeers;
  for (auto& line : Helpers::Parser(input).lines()) {
    Reindeer reindeer;
    reindeer.name = line.eatTill(' ');
    line.eatPrefix(" can fly ");
    reindeer.flySpeed = line.eatNumber();
    line.eatPrefix(" km/s for ");
    reindeer.flyTime = line.eatNumber();
    line.eatPrefix(" seconds, but then must rest for ");
    reindeer.restTime = line.eatNumber();
    line.eatPrefix(" seconds.");
    line.expectEmpty();
    reindeers.push_back(reindeer);
  }
  return reindeers;
}

int Reindeer::calculatePos(const int time) const {
  int pos = 0;
  int ply = this->flyTime + this->restTime;
  int count = (time / ply);
  pos += count * this->flySpeed * this->flyTime;
  pos += std::min((time - count * ply), this->flyTime) * this->flySpeed;
  return pos;
}
}  // namespace Year2015::Day14