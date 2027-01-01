#include <iostream>
#include "Vector.h"

int main(void) {
  MyVector::Vector a = {1, 2, 3};
  for (const auto& val : a) {
    std::cout << val << '\n';
  }
  return 0;
}
