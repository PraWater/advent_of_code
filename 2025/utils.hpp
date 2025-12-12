#pragma once

#include <cstdlib>
#include <fstream>
#include <string>
#include <string_view>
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

inline std::vector<std::string_view> splitStringToViews(std::string_view s,
                                                 char delimiter) {
  std::vector<std::string_view> tokens;
  std::string_view::size_type start = 0;
  std::string_view::size_type end = s.find(delimiter);

  while (end != std::string_view::npos) {
    tokens.push_back(s.substr(start, end - start));
    start = end + 1;
    end = s.find(delimiter, start);
  }

  // Add the last token
  tokens.push_back(s.substr(start));

  return tokens;
}

inline std::vector<std::string> splitString(std::string s,
                                                 char delimiter) {
  std::vector<std::string> tokens;
  std::string_view::size_type start = 0;
  std::string_view::size_type end = s.find(delimiter);

  while (end != std::string_view::npos) {
    tokens.push_back(s.substr(start, end - start));
    start = end + 1;
    end = s.find(delimiter, start);
  }

  // Add the last token
  tokens.push_back(s.substr(start));

  return tokens;
}
