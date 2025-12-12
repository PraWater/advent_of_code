#include "../utils.hpp"
#include <cstddef>
#include <iostream>
#include <map>

void dfs(std::string curr,
         std::map<std::string, std::vector<std::string>> &adj_list,
         int &ans) {
  if (curr == "out") {
    ++ans;
    return;
  }
  for (std::string &node : adj_list[curr]) {
      dfs(node, adj_list, ans);
  }
}

int main() {
  auto lines = readLines();
  std::map<std::string, std::vector<std::string>> adj_list;

  for (std::string &line : lines) {
    auto split_line = splitString(line, ' ');
    std::string node = split_line[0].substr(0, 3);

    for (size_t i = 1; i < split_line.size(); ++i)
      adj_list[node].push_back(split_line[i]);
  }

  int ans{0};
  dfs("you", adj_list, ans);
  std::cout << ans << std::endl;

  return 0;
}
