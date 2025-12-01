#include <fstream>
#include <iostream>

int main() {
  char direction;
  int steps, position{50}, count{0};
  std::fstream f("input.txt");

  while (f >> direction >> steps) {
    position += (direction == 'L') ? -steps : steps;

    if (position % 100 == 0)
      ++count;
  }

  std::cout << count << std::endl;
}
