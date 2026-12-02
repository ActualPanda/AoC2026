#include <cstdio>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <string>

auto map_empty(const std::map<char, int> &input) -> bool {
  for (const auto &it : input) {
    if (it.second != 0)
      return false;
  }
  return true;
}

auto rearrange(const std::string &input, char starting_char) -> std::string {
  std::map<char, int> buckets = {{'r', 1}, {'o', 0}, {'y', 0},
                                 {'g', 0}, {'b', 0}, {'v', 0}};
  for (const auto &c : input) {
    buckets[c] += 1;
  }

  std::stringstream ss;

  for (int i = 0; i < buckets['r']; ++i) {
    ss << 'r';
  }
  buckets['r'] = 0;

  for (const auto &ch : input) {
    printf("%c\n", ch);
    if (buckets[ch] != 0) {
      for (int c = 0; c < buckets[ch]; ++c) {
        ss << ch;
      }
      buckets[ch] = 0;
    }
    if (map_empty(buckets)) {
      break;
    }
  }

  return ss.str();
}

auto main(int argc, char **argv) -> int {
  if (argc < 2)
    return -1;

  std::stringstream ss;
  std::ifstream file(argv[1]);
  if (!file.is_open())
    return -1;

  ss << file.rdbuf();
  std::string program = ss.str();

  std::map<char, std::map<char, int>> distances{};
  std::string chars = "roygbvroygbv";
  for (int i = 0; i < 6; ++i) {
    std::map<char, int> distance;
    for (int j = 1; j < 7; ++j) {
      distance[chars[i + j]] = j;
    }
    distances[chars[i]] = distance;
  }

  int distance = 0;
  char previous_char = 'r';
  for (const auto &c : program) {
    distance += distances[previous_char][c];
    previous_char = c;
  }

  std::cout << "Part one: " << distance << std::endl;

  // part two
  std::string part_two = rearrange(program, 'r');

  std::cout << part_two << std::endl;

  distance = 0;
  previous_char = 'r';
  for (const auto &c : part_two) {
    distance += distances[previous_char][c];
    previous_char = c;
  }

  std::cout << "Part two: " << distance << std::endl;

  return 0;
}