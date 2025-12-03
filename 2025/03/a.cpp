#include <fstream>
#include <iostream>

int main() {
  std::string bank;
  std::ifstream f("input.txt");
  int ans{0};

  while (f >> bank) {
    size_t x = 0, y;
    for (size_t i = 1; i < bank.length() - 1; ++i) {
      if (bank[x] == '9')
        break;
      if (bank[i] > bank[x])
        x = i;
    }

    y = x + 1;
    for (size_t i = y + 1; i < bank.length(); ++i) {
      if (bank[y] == '9')
        break;
      if (bank[i] > bank[y])
        y = i;
    }

    ans += (10 * (bank[x] - '0')) + (bank[y] - '0');
  }

  std::cout << ans << std::endl;
  return 0;
}
