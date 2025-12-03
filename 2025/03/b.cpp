#include <cmath>
#include <fstream>
#include <iostream>

int main() {
  std::string bank;
  std::ifstream f("input.txt");
  long long ans{0};

  while (f >> bank) {
    size_t last{0};
    for (int place = 0; place < 12; ++place) {
      size_t x = last;
      for (size_t i = x + 1; i < bank.length() - 11 + place; ++i) {
        if (bank[x] == '9')
          break;
        if (bank[i] > bank[x])
          x = i;
      }
      last = x + 1;

      ans += (std::pow(10, 11 - place) * (bank[x] - '0'));
    }
  }

  std::cout << ans << std::endl;
  return 0;
}
