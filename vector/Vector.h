#include <initializer_list>
namespace MyVector {
class Vector {
public:
  Vector();
  Vector(std::initializer_list<int> lst);
  Vector(int s);
  Vector(const Vector& a); // copy constructor
  ~Vector();

  int& operator[](int i);
  const int& operator[](int i) const;
  Vector& operator=(const Vector& a);

  void push_back(int);
  int size() const;

  class iterator {
  public:
    iterator(int *x);
    int& operator*() const;
    iterator& operator++();

    friend bool operator==(const iterator& a, const iterator& b) {
      return a.p == b.p;
    }
    friend bool operator!=(const iterator& a, const iterator& b) {
      return !(a.p == b.p);
    }
  private:
    int* p;
  };

  Vector::iterator begin();
  Vector::iterator end();

private:
  int *elem;
  int sz;
  int top;
};

} // namespace MyVector
