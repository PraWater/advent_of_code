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
  int ans{0};

  while (std::getline(f, input)) {
    if (input == "")
      break;
    const size_t dash = input.find('-');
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

  while (f >> input) {
    long long available = std::stoll(input);
    std::pair<long long, long long> key = {available, 0};
    auto range = std::upper_bound(fresh.begin(), fresh.end(), key);
    if (range != fresh.begin())
      --range;

    if (available >= range->first && available <= range->second)
      ++ans;
  }

  std::cout << ans << std::endl;
  return 0;
}
