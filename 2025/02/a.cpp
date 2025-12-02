#include <cmath>
#include <fstream>
#include <iostream>
#include <string>

int main() {
  std::ifstream f("input.txt");
  std::string low, high;
  long long ans{0};

  while (std::getline(f, low, '-')) {
    std::getline(f, high, ',');
    if (high.back() == '\n')
      high.pop_back();

    if (low.length() % 2 && high.length() % 2)
      continue;

    if (low.length() % 2)
      low = "1" + std::string(low.length(), '0');

    if (high.length() % 2)
      high = std::string(low.length(), '9');

    long long pre_low = std::stoll(low.substr(0, low.length() / 2));
    long long post_low = std::stoll(low.substr(low.length() / 2));
    long long pre_high = std::stoll(high.substr(0, high.length() / 2));
    long long post_high = std::stoll(high.substr(high.length() / 2));

    if (pre_low == pre_high) {
      if (pre_low >= post_low && pre_low <= post_high)
        ans += (pre_low * std::pow(10, low.length() / 2)) + pre_low;
    } else {
      if (pre_low >= post_low)
        ans += (pre_low * std::pow(10, low.length() / 2)) + pre_low;

      for (long long i = pre_low + 1; i < pre_high; ++i)
        ans += (i * std::pow(10, low.length() / 2)) + i;

      if (pre_high <= post_high)
        ans += (pre_high * std::pow(10, low.length() / 2)) + pre_high;
    }
  }
  std::cout << ans << std::endl;
  return 0;
}
