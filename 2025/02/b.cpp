#include <fstream>
#include <iostream>
#include <string>
#include <string_view>

std::string repeat(const std::string &input, unsigned num) {
  std::string ret;
  ret.reserve(input.size() * num);
  while (num--)
    ret += input;
  return ret;
}

bool isRepeated(const std::string_view str) {
  for (int i = 1; i <= str.length() / 2; ++i) {
    if (str.length() % i)
      continue;
    std::string_view sv = str.substr(0, i);
    bool check{true};
    for (int j = sv.length(); j < str.length(); j += sv.length()) {
      if (str.substr(j, i) != sv) {
        check = false;
        break;
      }
    }
    if (check)
      return check;
  }
  return false;
}

long long getInvalidSum(const std::string low, const std::string high) {
  if (low.length() <= 1)
    return 0;
  long long ans{0};

  long long full_low = std::stoll(low);
  long long full_high = std::stoll(high);
  long long num;

  for (int i = low[0] - '0'; i <= high[0] - '0'; ++i) {
    num = std::stoll(std::string(low.length(), '0' + i));
    if (num >= full_low && num <= full_high)
      ans += num;
  }

  for (int factor = 2; factor <= low.length() / 2; ++factor) {
    if (low.length() % factor)
      continue;
    for (int i = std::stoi(low.substr(0, factor));
         i <= std::stoi(high.substr(0, factor)); ++i) {
      std::string repeatable = std::to_string(i);
      if (!isRepeated(repeatable)) {
        num = std::stoll(repeat(repeatable, low.length() / factor));
        if (num >= full_low && num <= full_high)
          ans += num;
      }
    }
  }

  return ans;
}

int main() {
  std::ifstream f("input.txt");
  std::string low, high;
  long long ans{0};

  while (std::getline(f, low, '-')) {
    std::getline(f, high, ',');
    if (high.back() == '\n')
      high.pop_back();

    if (low.length() == high.length()) {
      ans += getInvalidSum(low, high);
    } else {
      ans += getInvalidSum(low, std::string(low.length(), '9'));
      ans += getInvalidSum("1" + std::string(low.length(), '0'), high);
    }
  }
  std::cout << ans << std::endl;
  return 0;
}
