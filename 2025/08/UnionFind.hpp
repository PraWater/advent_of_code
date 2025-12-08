#include <vector>

class UnionFind {
public:
  std::vector<int> Parent;
  std::vector<int> Size;

  UnionFind(int n) {
    Parent.resize(n);
    for (int i = 0; i < n; i++) {
      Parent[i] = i;
    }
    Size.resize(n, 1);
  }

  int find(int i) {
    int root = Parent[i];
    if (Parent[root] != root) {
      return Parent[i] = find(root);
    }
    return root;
  }

  int unionBySize(int i, int j) {
    int irep = find(i);
    int jrep = find(j);

    if (irep == jrep)
      return Size[irep];

    int isize = Size[irep];
    int jsize = Size[jrep];

    if (isize < jsize) {
      Parent[irep] = jrep;
      Size[jrep] += Size[irep];
      return Size[jrep];
    }

    Parent[jrep] = irep;
    Size[irep] += Size[jrep];
    return Size[irep];
  }
};
