#pragma once

#include <cstdlib>
#include <fstream>
#include <string>
#include <vector>

inline std::vector<std::string> readLines() {
  std::ifstream f;

  const char *env_var_name = "AOC";
  const char *env_var_value = std::getenv(env_var_name);

  if (env_var_value == nullptr || env_var_value == "sample") {
    f.open("sample.txt");
  } else {
    f.open("input.txt");
  }
  std::string line;
  std::vector<std::string> lines;

  while (std::getline(f, line))
    lines.push_back(line);

  return lines;
}
