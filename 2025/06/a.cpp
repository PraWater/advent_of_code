#include "../utils.hpp"
#include <iostream>
#include <sstream>

int main() {
  std::vector<std::string> lines = readLines();
  std::vector<std::vector<int>> nums;

  for (size_t i = 0; i < lines.size() - 1; ++i) {
    std::stringstream ss(lines[i]);
    std::vector<int> row;
    int x;
    while (ss >> x)
      row.push_back(x);
    nums.push_back(row);
  }

  long long ans{0};
  char c;
  std::stringstream ss(lines[lines.size() - 1]);
  for (size_t i = 0; ss >> c; ++i) {
    long long acc = c == '+' ? 0 : 1;

    if (c == '+') {
      for (size_t j = 0; j < nums.size(); ++j)
        acc += nums[j][i];
    } else {
      for (size_t j = 0; j < nums.size(); ++j)
        acc *= nums[j][i];
    }
    ans += acc;
  }

  std::cout << ans << std::endl;
  return 0;
}
