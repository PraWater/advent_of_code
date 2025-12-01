#include <fstream>
#include <iostream>

int main() {
  char direction;
  int steps, position{50}, count{0};
  std::fstream f("input.txt");

  while (f >> direction >> steps) {
    if (direction == 'L') {
      bool wasZero = (position == 0);
      position -= steps;
      if (position <= 0) {
        count -= (position / 100) - (wasZero ? 0 : 1);
        position = position % 100;
        if (position < 0)
          position += 100;
      }
    } else {
      position += steps;
      count += position / 100;
      position %= 100;
    }
  }

  std::cout << count << std::endl;
}
