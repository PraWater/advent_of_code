#include "UnionFind.hpp"
#include <cmath>
#include <cstddef>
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
      long dist = distance(points[i], points[j]);
      if (distances.size() < 1000)
        distances[dist] = {i, j};
      else if (std::prev(distances.end())->first > dist) {
        distances.erase(std::prev(distances.end()));
        distances[dist] = {i, j};
      }
    }
  }

  UnionFind dsu = UnionFind(points.size());

  for (auto &key : distances)
    dsu.unionBySize(key.second.first, key.second.second);

  int ans{1};
  std::vector<int> set_sizes;

  for (size_t i = 0; i < points.size(); ++i) {
    if (dsu.Parent[i] == i)
      set_sizes.push_back(dsu.Size[i]);
  }

  for (size_t cnt = 0; cnt < 3; ++cnt) {
    size_t max_ind = 0;
    for (size_t i = 0; i < set_sizes.size(); ++i) {
      if (set_sizes[i] > set_sizes[max_ind])
        max_ind = i;
    }
    ans *= set_sizes[max_ind];
    set_sizes[max_ind] = 0;
  }

  std::cout << ans << std::endl;

  return 0;
}
