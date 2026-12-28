project(AdventOfCode)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_library(AOCHelper SHARED
  src/helpers/md5.cc
  src/helpers/parser.cc
)

add_library(AOCSolutionLib SHARED
  src/year2015/day01/part1.cc
  src/year2015/day01/part2.cc
  src/year2015/day02/part1.cc
  src/year2015/day02/part2.cc
  src/year2015/day02/parse.cc
  src/year2015/day03/common.cc
  src/year2015/day03/parse.cc
  src/year2015/day03/part1.cc
  src/year2015/day03/part2.cc
  src/year2015/day04/part1.cc
  src/year2015/day04/part2.cc
  src/year2015/day05/part1.cc
  src/year2015/day05/part2.cc
  src/year2015/day06/part1.cc
  src/year2015/day06/part2.cc
  src/year2015/day07/part1.cc
  src/year2015/day07/part2.cc
  src/year2015/day07/parse.cc
  src/year2015/day08/part1.cc
  src/year2015/day08/part2.cc
  src/year2015/day09/part1.cc
  src/year2015/day09/part2.cc
  src/year2015/day09/common.cc
  src/year2015/day10/part1.cc
  src/year2015/day10/part2.cc
  src/year2015/day11/part1.cc
  src/year2015/day11/part2.cc
  src/year2015/day11/common.cc
  src/year2015/day12/part1.cc
  src/year2015/day12/part2.cc
  src/year2015/day12/common.cc
  src/year2015/day13/part1.cc
  src/year2015/day13/part2.cc
  src/year2015/day13/common.cc
  src/year2015/day14/part1.cc
  src/year2015/day14/part2.cc
  src/year2015/day14/common.cc
  src/year2015/day15/part1.cc
  src/year2015/day15/part2.cc
  src/year2015/day15/common.cc
  src/year2015/day16/part1.cc
  src/year2015/day16/part2.cc
  src/year2015/day16/common.cc
  src/year2015/day17/part1.cc
  src/year2015/day17/part2.cc
  src/year2015/day18/part1.cc
  src/year2015/day18/part2.cc
  src/year2015/day18/common.cc
  src/year2015/day19/part1.cc
  src/year2015/day19/part2.cc
  src/year2015/day19/common.cc
  src/year2015/day20/part1.cc
  src/year2015/day20/part2.cc
  src/year2015/day20/common.cc
)

add_executable(AOC
  src/main.cc
)

add_executable(AOCTests
  src/tests/main.cc
)

target_link_libraries(AOCSolutionLib AOCHelper)
target_link_libraries(AOC AOCSolutionLib)
target_link_libraries(AOCTests AOCSolutionLib)