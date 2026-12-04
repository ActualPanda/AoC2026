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
  for (int y = 0; y < height; ++y) {
    for (int x = 0; x < width; ++x) {
      char leftcorner = map[y * height + x];
      if (leftcorner == TREE) {
        for (int roty = y; roty < height; ++roty) {
          for (int rotx = width - 1; rotx > x; --rotx) {
            if (map[roty * height + rotx] != TREE)
              continue;
            int difx = x - rotx;
            int dify = roty - y;

            int bottomrightx = rotx + dify;
            int bottomrighty = roty + difx;
            if ((bottomrightx < 0 || bottomrightx >= width) ||
                (bottomrighty < 0 || bottomrighty >= height) ||
                map[bottomrighty * height + bottomrightx] != TREE)
              continue;

            int rightcornerx = x + dify;
            int rightcornery = y + difx;
            if ((rightcornerx < 0 || rightcornerx >= width) ||
                (rightcornery < 0 || rightcornery >= height) ||
                map[rightcornery * height + rightcornerx] != TREE)
              continue;

            ++squares;
          }
        }
      }
    }
  }

  std::println("Squares: {:d}", squares);

  return 0;
}