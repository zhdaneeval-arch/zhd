#include <cstddef>
#include <cassert>

namespace zhdaneev
{
  struct p_t
  {
    int x, y;
  };

  struct IDraw
  {
    virtual p_t begin() const = 0;
    virtual p_t next(p_t curr) const = 0;
    virtual ~IDraw() = default;
  };

  bool operator==(p_t a, p_t b);
  bool operator!=(p_t a, p_t b);

  template< class T >
  T * extend(const T * a, size_t sz, size_t d)
  {
    T * r = new T[sz + d];
    for (size_t i = 0; i < sz; ++i) {
      try {
        r[i] = a[i];
      } catch (...) {
        delete [] r;
        throw;
      }
    }
    return r;
  }

  void points(const IDraw & shp, p_t ** pts, size_t & sz)
  {
    const p_t start = shp.begin();
    size_t cap = 1, cnt = 0;
    p_t * res = new p_t[cap];
    try {
      p_t curr = start;
      do {
        if (cnt == cap) {
          p_t * tmp = extend(res, cnt, cnt);
          delete [] res;
          res = tmp;
          cap *= 2;
        }
        res[cnt++] = curr;
        curr = shp.next(curr);
      } while (curr != start);
    } catch (...) {
      delete [] res;
      throw;
    }
    sz = cnt;
    *pts = res;
  }

  struct Pt: IDraw
  {
    explicit Pt(p_t t);
    p_t begin() const override;
    p_t next(p_t) const override;
  private:
    p_t a;
  };

  // Горизонтальный отрезок от (x1, y) до (x2, y), x1 <= x2
  struct HLine: IDraw
  {
    HLine(int x1, int x2, int y);
    p_t begin() const override;
    p_t next(p_t curr) const override;
  private:
    int x1_, x2_, y_;
  };
}

int main()
{
  using namespace zhdaneev;

  IDraw * shp = new Pt(p_t{1, 2});
  p_t * dots[1] = {};
  size_t sz = 0;
  try {
    points(*shp, dots, sz);
  } catch (...) {
    delete shp;
    return 1;
  }
  assert(sz == 1 && "bad points extraction");
  assert((dots[0][0] == p_t{1, 2}) && "bad point inside");
  delete [] dots[0];
  delete shp;

  IDraw * line = new HLine(0, 4, 3);
  p_t * pts = nullptr;
  sz = 0;
  try {
    points(*line, &pts, sz);
  } catch (...) {
    delete line;
    return 1;
  }
  assert(sz == 5 && "bad line size");
  assert((pts[0] == p_t{0, 3}) && "bad first point");
  assert((pts[4] == p_t{4, 3}) && "bad last point");
  delete [] pts;
  delete line;
}

bool zhdaneev::operator==(p_t a, p_t b)
{
  return a.x == b.x && a.y == b.y;
}

bool zhdaneev::operator!=(p_t a, p_t b)
{
  return !(a == b);
}

zhdaneev::Pt::Pt(p_t t):
  a{t}
{}

zhdaneev::p_t zhdaneev::Pt::begin() const
{
  return a;
}

zhdaneev::p_t zhdaneev::Pt::next(p_t) const
{
  return a;
}

zhdaneev::HLine::HLine(int x1, int x2, int y):
  x1_(x1),
  x2_(x2),
  y_(y)
{
  assert(x1 <= x2 && "bad line bounds");
}

zhdaneev::p_t zhdaneev::HLine::begin() const
{
  return {x1_, y_};
}

zhdaneev::p_t zhdaneev::HLine::next(p_t curr) const
{
  if (curr.x >= x2_) {
    return begin();
  }
  return {curr.x + 1, curr.y};
}
