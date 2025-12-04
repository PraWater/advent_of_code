#include "../utils.hpp"
#include <iostream>

int main() {
  std::vector<std::string> lines = readLines();
  int ans{0};

  std::vector<std::vector<int>> counts(lines.size(),
                                       std::vector<int>(lines[0].size(), 0));

  const std::vector<std::pair<int, int>> directions = {
      {-1, -1}, {-1, 0}, {-1, 1}, {0, -1}, {0, 1}, {1, -1}, {1, 0}, {1, 1}};

  for (size_t i = 0; i < lines.size(); ++i) {
    for (size_t j = 0; j < lines[i].size(); ++j) {
      if (lines[i][j] == '@') {
        for (auto const [x, y] : directions) {
          if (i + x >= 0 && i + x < lines.size() && j + y >= 0 &&
              j + y < lines.size())
            ++counts[i + x][j + y];
        }
      }
    }
  }

  for (size_t i = 0; i < lines.size(); ++i) {
    for (size_t j = 0; j < lines[i].size(); ++j) {
      if (lines[i][j] == '@' && counts[i][j] < 4)
        ++ans;
    }
  }

  std::cout << ans << std::endl;
  return 0;
}
