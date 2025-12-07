#include "../utils.hpp"
#include <iostream>

#define EMPTY_SPACE '.'
#define BEAM 'S'
#define SPLITTER '^'

int main() {
  std::vector<std::string> tachyon_manifold = readLines();
  std::vector<bool> curr(tachyon_manifold[0].size(), 0);
  unsigned int ans{0};

  for (size_t i = 0; i < tachyon_manifold[0].size(); ++i) {
    if (tachyon_manifold[0][i] == BEAM)
      curr[i] = 1;
  }

  for (size_t i = 1; i < tachyon_manifold.size(); ++i) {
    for (size_t j = 0; j < tachyon_manifold[0].size(); ++j) {
      if (curr[j] == 0)
        continue;
      if (tachyon_manifold[i][j] == SPLITTER) {
        ++ans;
        curr[j - 1] = true;
        curr[j + 1] = true;
        curr[j] = false;
      }
    }
  }

  std::cout << ans << std::endl;
  return 0;
}
