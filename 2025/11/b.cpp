#include "../utils.hpp"
#include <iostream>
#include <unordered_map>
#include <unordered_set>

struct dp_val {
  long long vals[4] = {-1, -1, -1, -1};
};

long long
dfs(std::string curr,
    std::unordered_map<std::string, std::vector<std::string>> &adj_list,
    int state, std::unordered_map<std::string, dp_val> &dp) {
  if (curr == "out") {
    if (state == 3)
      return 1;
    return 0;
  }

  if (dp[curr].vals[state] != -1)
    return dp[curr].vals[state];

  if (curr == "dac")
    state += 1;
  else if (curr == "fft")
    state += 2;

  long long &val = dp[curr].vals[state];
  val = 0;
  for (std::string &node : adj_list[curr]) {
    val += dfs(node, adj_list, state, dp);
  }
  return val;
}

int main() {
  auto lines = readLines();
  std::unordered_map<std::string, std::vector<std::string>> adj_list;
  std::unordered_set<std::string> visited;
  std::unordered_map<std::string, dp_val> dp;

  for (std::string &line : lines) {
    auto split_line = splitString(line, ' ');
    std::string node = split_line[0].substr(0, 3);

    for (size_t i = 1; i < split_line.size(); ++i)
      adj_list[node].push_back(split_line[i]);
  }

  std::cout << dfs("svr", adj_list, 0, dp) << std::endl;

  return 0;
}
