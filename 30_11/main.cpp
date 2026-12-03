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

  void points(const IDraw ** shp, size_t size_shapes, p_t ** pts, size_t & size) {

  }

  void clear(IDraw ** shapes, size_t & size) {
    for (size_t i = 0; i < size; ++i) {
      delete shapes[i];
    }
    delete [] shapes;
    size = 0;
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

  struct frame_t {
    p_t aa, bb;
  };

  frame_t frame(const p_t * points, size_t size) {
    assert(size > 0 && "size should be greater than 0");
    int minx = points[0].x, maxx = minx;
    int miny = points[0].y, maxy = miny;

    for (size_t i = 1; i < size; ++i) {
      minx = std::min(minx, points[i].x);
      maxx = std::max(maxx, points[i].x);
      miny = std::min(miny, points[i].y);
      maxy = std::max(maxy, points[i].y);
    }

    p_t aa{minx, miny};
    p_t bb{maxx, miny};

    return frame_t(aa, bb);
  }

  size_t cols(frame_t frame) {return frame.bb.x - frame.aa.x;}
  size_t rows(frame_t frame) {return frame.bb.y - frame.aa.y;}

  char * canvas(frame_t frame) {
    return new char[cols(frame) * rows(frame)];
  }

  // Пусто - * НЕпусто - #

  void draw(frame_t frame, char * chs, const p_t * points, size_t size) {
    char * res = canvas(frame);
    const size_t canvas_size = cols(frame) * rows(frame);
    for (size_t i = 0; i < canvas_size; ++i) {
      res[i] = '*';
    }
    for (size_t i = 0; i < size; ++i) {
      int x = points[i].x;
      int y = rows(frame) - points[i].y;
      res[y * cols(frame) + x] = '#';
    }
    res = chs;
  }

  void out(std::ostream & out, frame_t frame, const char * chs) {
    for (size_t i = 0; i < rows(frame); ++i) {
      for (size_t j = 0; j < cols(frame); ++j) {
        out << chs[i * cols(frame) + j];
      }
    }
  }
}

int main() {
  constexpr size_t SIZE = 2;

  IDraw * shapes[SIZE] = {};
  shapes[0] = new Pt(p_t{1, 2});

  p_t arr[4] = {{1, 1}, {2, 1}, {2, 2}, {1, 2}};
  shapes[1] = new Square(arr);

  size_t size = 0;
  p_t * dots = nullptr;

  try {
    points(*shapes, SIZE ,&dots, size);
  } catch (...) {
    clear(shapes, size);
    delete[] dots;
    return 1;
  }

  assert(size >= 1 && "bad points extraction");
  // assert((dots[0] == p_t{1, 2}) && "bad point inside");

  clear(shapes, size);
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