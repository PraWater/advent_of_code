#include <fstream>
#include <iostream>
#include <string>
#include <vector>

int main() {
  std::ifstream f("input.txt");
  std::string line;
  std::vector<std::string> columns;

  std::getline(f, line);
  for (char c : line) {
    std::string s{c};
    columns.push_back(s);
  }

  while (std::getline(f, line)) {
    for (size_t i = 0; i < line.size(); ++i)
      columns[i].push_back(line[i]);
  }

  bool inOperation{false};
  long long acc, ans{0};
  char op;
  for (std::string col : columns) {
    if (col.find_first_not_of(' ') != std::string::npos) {
      int num = std::stoi(col);
      if (inOperation) {
        if (op == '+')
          acc += num;
        else
          acc *= num;
      } else {
        op = col.back();
        acc = num;
        inOperation = true;
      }
    } else {
      ans += acc;
      inOperation = false;
    }
  }
  ans += acc;

  std::cout << ans << std::endl;
  return 0;
}
