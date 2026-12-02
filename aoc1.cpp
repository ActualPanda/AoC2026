#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <ranges>
#include <string>
#include <utility>
#include <vector>

auto main(int argc, char **argv) -> int {
  std::map<int, int> data;

  if (argc < 2) {
    return -1;
  }

  std::ifstream file(argv[1]);
  if (!file.is_open())
    return -1;

  for (std::string line; std::getline(file, line);) {
    int value = std::stoi(line);
    if (data.contains(value)) {
      data[value] += 1;
    } else {
      data[value] = 1;
    }
  }

  std::vector<std::pair<int, int>> sorted_data;
  for (const auto &it : data) {
    sorted_data.push_back(std::make_pair(it.first, it.second));
  }

  std::sort(sorted_data.begin(), sorted_data.end(),
            [](auto a, auto b) { return a.second > b.second; });

  int product = 1;
  std::ranges::for_each(sorted_data | std::views::take(3),
                        [&product](auto it) { product *= it.first; });
  std::cout << "Part 1: " << product << std::endl;

  std::sort(sorted_data.begin(), sorted_data.end(),
            [](auto a, auto b) { return a.second < b.second; });

  product = 1;
  std::ranges::for_each(sorted_data | std::views::take(3),
                        [&product](auto it) { product *= it.first; });
  std::cout << "Part 2: " << product << std::endl;

  return 0;
}