#include <algorithm>
#include <fstream>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

int main() {
  std::ifstream f("input.txt");
  std::string input;
  std::vector<long long> availables;
  std::vector<std::pair<long long, long long>> fresh;
  long long ans{0};

  while (std::getline(f, input)) {
    if (input == "")
      break;
    size_t dash = input.find('-');
    fresh.push_back({std::stoll(input.substr(0, dash)),
                     std::stoll(input.substr(dash + 1))});
  }

  std::sort(fresh.begin(), fresh.end());

  for (size_t i = 0; i < fresh.size() - 1; ++i) {
    size_t x = i + 1;
    while (x < fresh.size() && fresh[x].first <= fresh[i].second) {
      fresh[i].second = std::max(fresh[i].second, fresh[x].second);
      ++x;
    }
    if (x - 1 > i)
      fresh.erase(fresh.begin() + i + 1, fresh.begin() + x);
  }

  for (const auto &[first, second] : fresh)
    ans += second - first + 1;

  std::cout << ans << std::endl;
  return 0;
}
