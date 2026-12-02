#include <iostream>
#include <cassert>

namespace {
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
  T * extend(const T * a, size_t & cap, const size_t k) {
    T * r = new T[cap + k];
    for (size_t i = 0; i < cap; i++) {
      try {
        r[i] = a[i];
      } catch (...) {
        delete [] r;
        throw;
      }
    }
    cap+=k;
    return r;
  }

  void points(const IDraw& shp, p_t ** pts, size_t & size) {
    p_t first = shp.begin();
    size_t cap = 1;
    size = 0;
    p_t * res = new p_t[cap];
    do {
      if (size == cap) {
        try {
          p_t * tmp = extend(res, cap, cap);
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
    } while (shp.begin() != shp.next(first));
    *pts = res;
  }

  struct Pt: IDraw {
    explicit Pt(p_t p);
    p_t begin() const override;
    p_t next(p_t curr) const override;

  private:
    p_t point;
  };

  struct Square: IDraw {
    explicit Square(p_t * p);
    p_t begin() const override;
    p_t next(p_t curr) const override;

    private:
      p_t * points;
  };
}

int main() {
  IDraw * shapes[2] = {};
  shapes[0] = new Pt(p_t{1, 2});

  p_t arr[4] = {{1, 1}, {2, 1}, {2, 2}, {1, 2}};
  shapes[1] = new Square(arr);

  size_t size = 0;
  p_t * dots = nullptr;

  try {
    points(*shapes[1], &dots, size);
  } catch (...) {
    for (size_t j = 0; j < 2; ++j) {
      delete shapes[j];
    }
    delete[] dots;
    return 1;
  }

  assert(size >= 1 && "bad points extraction");
  // assert((dots[0] == p_t{1, 2}) && "bad point inside");

  for (size_t j = 0; j < 2; ++j) {
    delete shapes[j];
  }
  delete[] dots;
  return 0;
}

Pt::Pt(p_t p):
point(p)
{}

p_t Pt::begin() const {return point;}
p_t Pt::next(p_t) const {return point;}


Square::Square(p_t * p):
points(p)
{}

p_t Square::begin() const {return points[0];}
p_t Square::next(p_t curr) const {
  for (size_t i = 0; i < 4; ++i) {
    if (points[i] == curr) {
      return points[++i % 4];
    }
  }
  throw std::invalid_argument("Point does not exist");
}