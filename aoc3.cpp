#include <fstream>
#include <print>
#include <sstream>
#include <string>

constexpr char TREE = '#';

auto main(int argc, char **argv) -> int {
  if (argc < 2) {
    return -1;
  }

  int width = 0, height = 0;

  std::ifstream file(argv[1]);
  if (!file.is_open())
    return -1;

  std::stringstream ss;
  for (std::string line; std::getline(file, line); height++) {
    if (width == 0) {
      width = line.length();
    }
    ss << line;
  }

  std::string map = ss.str();
  int squares = 0;
  for (int y = 0; y < height - 1; ++y) {
    for (int x = 0; x < width - 1; ++x) {
      char leftcorner = map[y * height + x];
      if (leftcorner == TREE) {
        for (int size = 1; x + size < width && y + size < height; ++size) {
          char rightcorner = map[y * height + x + size];
          char bottomleft = map[(y + size) * height + x];
          char bottomright = map[(y + size) * height + x + size];
          if (rightcorner == TREE && bottomleft == TREE && bottomright == TREE)
            ++squares;
        }
      }
    }
  }

  std::println("Squares: {:d}", squares);

  return 0;
}