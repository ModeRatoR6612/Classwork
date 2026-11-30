#include <iostream>
#include <cassert>

struct p_t { int x, y; };

bool operator!=(p_t p1, p_t p2) {
  return p1.x != p2.x || p1.y != p2.y;
}

bool operator==(p_t p1, p_t p2) {
  return p1.x == p2.x && p1.y == p2.y;
}

struct IDraw {
  virtual ~IDraw() = default;

  virtual p_t begin() const = 0;
  virtual p_t next(p_t curr) const = 0;
  // virtual size_t size() const = 0;
  // virtual bool hasNext() const = 0;
};

template< class T >
T * extend(const T * a, size_t & size, const size_t cap) {
  T * r = new T[size + cap];
  for (size_t i = 0; i < size; i++) {
    try {
      r[i] = a[i];
    } catch (...) {
      delete [] r;
      throw;
    }
  }
  return r;
}

void points(const IDraw& shp, p_t ** pts, size_t & size) {
  p_t first = shp.begin();
  size_t cap = 1;
  size = 0;
  p_t * res = new p_t[1];
  while (shp.begin() != shp.next(first)) {
    if (size == cap) {
      try {
        p_t * tmp = extend(res, size, size);
        delete [] res;
        res = tmp;
        cap *= 2;
      } catch (...) {
        delete [] res;
        throw;
      }
    }
    res[size++] = first;
    first = shp.next(first);
  }
  *pts = res;
}


struct Pt: IDraw {
  explicit Pt(p_t p);
  p_t begin() const override;
  p_t next(const p_t curr) const override;

private:
  p_t a;
};


int main() {
  IDraw * shp = new Pt(p_t{1, 2});
  p_t * dots[1] = {};
  size_t size = 0;
  try {
    points(*shp, dots, size);
  } catch (...) {
    delete shp;
    return 1;
  }

  assert(size == 1 && "bad points extraction");
  assert( == 1 && "bad points extraction");

  delete shp;
  return 0;
}

Pt::Pt(p_t p):
a(p)
{}

p_t Pt::begin() const {return a;}
p_t Pt::next(const p_t curr) const {return curr;}
