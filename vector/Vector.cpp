#include "Vector.h"
#include <stdexcept>

namespace MyVector {

Vector::Vector(std::initializer_list<int> lst) {
  int *p = new int[lst.size()];
  int i = 0;
  for (const auto& x : lst) {
    p[i++] = x;
  }
  elem = p;
  sz = lst.size();
  top = lst.size();
}

Vector::Vector(int s) {
  if (s < 0)
    throw std::length_error("Vector constructor: negative size");
  elem = new int[s];
  sz = s;
  top = 0;
}

Vector::Vector(const Vector& a) : elem{new int[a.sz]}, sz{a.sz}, top{a.sz} {
    for (int i = 0; i < a.sz; ++i) {
        elem[i] = a.elem[i];
    }
}

Vector::~Vector() { delete[] elem; }

int& Vector::operator[](int i) {
  if (!(0 <= i && i < size()))
    throw std::out_of_range("Vector::operator[]");
  return *(elem + i);
}

const int& Vector::operator[](int i) const {
  if (!(0 <= i && i < size()))
    throw std::out_of_range("Vector::operator[]");
  return *(elem + i);
}

Vector& Vector::operator=(const Vector& a) {
    int* p = new int[a.sz];
    for (int i = 0; i < a.sz; ++i)
        p[i] = a.elem[i];
    delete[] elem;
    elem = p;
    sz = a.sz;
    top = a.sz;
    return *this;
}

void Vector::push_back(int val) {
    if (top == sz)
        throw std::length_error("Vector::push_back");
    elem[top++] = val;
}

int Vector::size() const { return sz; }

int& Vector::iterator::operator*() const { return *p; }

Vector::iterator& Vector::iterator::operator++() {
  ++p;
  return *this;
}

Vector::iterator::iterator(int *x) : p(x) {};

Vector::iterator Vector::begin() {
  return iterator(elem + 0);
}

Vector::iterator Vector::end() {
  return iterator(elem + sz);
}

} // namespace MyVector
