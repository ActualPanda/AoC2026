#include <fstream>
#include <print>
#include <string>
#include <vector>

const std::string replacements = "roygbv";

auto substitute(const std::string &input, const std::string &pattern) -> int {
  bool found = true;
  for (int i = 0; i < input.length(); i += pattern.length()) {
    for (int j = 0; j < pattern.length() && i + j < input.length(); ++j) {
      if (pattern[j] == '?' && input[i + j] != '?') {
        std::string newpattern = pattern;
        newpattern[j] = input[i + j];
        return substitute(input, newpattern);
      }
      if (pattern[j] != input[i + j] && input[i + j] != '?')
        found = false;
    }
    if (!found)
      break;
  }
  if (found) {
    return pattern.length();
  }
  return -1;
}

auto main(int argc, char **argv) -> int {
  if (argc < 2) {
    return -1;
  }

  std::ifstream file(argv[1]);
  if (!file.is_open())
    return -1;

  std::vector<std::string> inputs;
  for (std::string line; std::getline(file, line);) {
    inputs.push_back(line);
  }

  std::string pattern;

  int instructions = 0;
  int number = 0;
  for (const auto &v : inputs) {
    std::string pattern;
    int value = -1;
    for (const auto &c : v) {
      pattern += c;
      value = substitute(v, pattern);
      if (value != -1) {
        instructions += value;
        break;
      }
    }
    if (value == -1) {
      std::println("FAILED {:s} {:d}", v, number);
      return -1;
    }
    ++number;
  }

  std::println("{:d}", instructions);

  return 0;
}