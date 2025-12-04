#include "../utils.hpp"
#include <iostream>

void adjustNeighbourCount(const size_t i, const size_t j,
                          std::vector<std::vector<int>> &counts,
                          const bool increment) {

  static const std::vector<std::pair<size_t, size_t>> directions = {
      {-1, -1}, {-1, 0}, {-1, 1}, {0, -1}, {0, 1}, {1, -1}, {1, 0}, {1, 1}};

  for (auto const [x, y] : directions) {
    if (i + x >= 0 && i + x < counts.size() && j + y >= 0 &&
        j + y < counts.size()) {
      if (increment)
        ++counts[i + x][j + y];
      else
        --counts[i + x][j + y];
    }
  }
}

int main() {
  std::vector<std::string> lines = readLines();
  int ans{0};
  bool check{true};

  std::vector<std::vector<int>> counts(lines.size(),
                                       std::vector<int>(lines[0].size(), 0));

  for (size_t i = 0; i < lines.size(); ++i) {
    for (size_t j = 0; j < lines[i].size(); ++j) {
      if (lines[i][j] == '@') {
        adjustNeighbourCount(i, j, counts, true);
      }
    }
  }

  while (check) {
    check = false;

    for (size_t i = 0; i < lines.size(); ++i) {
      for (size_t j = 0; j < lines[i].size(); ++j) {
        if (lines[i][j] == '@' && counts[i][j] < 4) {
          ++ans;
          check = true;
          lines[i][j] = '.';

          adjustNeighbourCount(i, j, counts, false);
        }
      }
    }
  }

  std::cout << ans << std::endl;
  return 0;
}
