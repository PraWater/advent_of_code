#include "UnionFind.hpp"
#include <cmath>
#include <fstream>
#include <iostream>
#include <map>
#include <vector>

struct Point {
  int x, y, z;
};

long distance(const Point &a, const Point &b) {
  return std::pow(a.x - b.x, 2) + std::pow(a.y - b.y, 2) +
         std::pow(a.z - b.z, 2);
}

int main() {
  std::ifstream f("input.txt");
  std::vector<Point> points;
  int x, y, z;
  char temp;

  while (f >> x >> temp >> y >> temp >> z)
    points.push_back({x, y, z});

  std::map<long, std::pair<size_t, size_t>> distances;

  for (size_t i = 0; i < points.size(); ++i) {
    for (size_t j = i + 1; j < points.size(); ++j) {
      distances[distance(points[i], points[j])] = {i, j};
    }
  }

  UnionFind dsu = UnionFind(points.size());

  for (auto &key : distances) {
    if (dsu.unionBySize(key.second.first, key.second.second) == points.size()) {
      std::cout << static_cast<long>(points[key.second.first].x) *
                       static_cast<long>(points[key.second.second].x)
                << std::endl;
      break;
    }
  }

  return 0;
}
