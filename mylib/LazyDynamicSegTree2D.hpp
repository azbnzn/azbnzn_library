#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <vector>

using namespace std;

// 1. 遅延評価動的 2 次元セグメント木 (動的四分木ベース / Lazy Dynamic Quadtree)
// 矩形区間 [x1, x2) × [y1, y2) に対する任意の遅延作用 (Range Assign, Range Affine,
// Range Add + Min/Max 等) と矩形集約クエリに対応します。
// ※ 矩形加算 + 矩形和だけを高速に処理したい場合は下の LazyDynamicAddSum2D を推奨します。
//
// mapping(F f, S s, long long h, long long w): 高さ h × 幅 w の矩形領域 s への作用
// init_node(xl, xr, yl, yr): (省略可) 未生成ノードの初期値
template <class S, S (*op)(S, S), S (*e)(), class F,
          S (*mapping)(F, S, long long, long long), F (*composition)(F, F),
          F (*id)(),
          S (*init_node)(long long, long long, long long, long long) = nullptr>
struct LazyDynamicSegTree2D {
  using Index = long long;

private:
  struct Node {
    S val;
    F lazy;
    int ch[4];
    bool has_lazy;
    Node(S v, F lz)
        : val(v), lazy(lz), ch{-1, -1, -1, -1}, has_lazy(false) {}
  };

  Index XL, XR, YL, YR;
  vector<Node> pool;
  int root;

public:
  LazyDynamicSegTree2D(Index max_x = (1LL << 15), Index max_y = (1LL << 15))
      : LazyDynamicSegTree2D(0, max_x, 0, max_y) {}

  LazyDynamicSegTree2D(Index xl, Index xr, Index yl, Index yr)
      : XL(xl), XR(xr), YL(yl), YR(yr), root(-1) {
    assert(xl <= xr && yl <= yr);
    clear();
  }

  void clear() {
    pool.clear();
    if (XL < XR && YL < YR) {
      root = new_node(XL, XR, YL, YR);
    } else {
      root = -1;
    }
  }

  void reserve(size_t cap) { pool.reserve(cap); }

  // (x, y) を val に更新
  void set(Index x, Index y, S val) {
    assert(XL <= x && x < XR && YL <= y && y < YR);
    set(root, XL, XR, YL, YR, x, y, val);
  }

  // (x, y) の値を取得
  S get(Index x, Index y) {
    assert(XL <= x && x < XR && YL <= y && y < YR);
    return get(root, XL, XR, YL, YR, x, y);
  }

  // 矩形区間 [x1, x2) × [y1, y2) に作用素 f を適用
  void apply(Index x1, Index y1, Index x2, Index y2, F f) {
    if (x1 >= x2 || y1 >= y2)
      return;
    assert(XL <= x1 && x2 <= XR && YL <= y1 && y2 <= YR);
    apply(root, XL, XR, YL, YR, x1, y1, x2, y2, f);
  }

  // 矩形区間 [x1, x2) × [y1, y2) の総積を取得
  S prod(Index x1, Index y1, Index x2, Index y2) {
    if (x1 >= x2 || y1 >= y2)
      return e();
    assert(XL <= x1 && x2 <= XR && YL <= y1 && y2 <= YR);
    return prod(root, XL, XR, YL, YR, x1, y1, x2, y2);
  }

  // 全矩形領域の総積を取得 (O(1))
  S all_prod() const { return root == -1 ? e() : pool[root].val; }

  int size() const { return (int)pool.size(); }

private:
  static inline bool is_unit(Index l, Index r) {
    return static_cast<uint64_t>(r) - static_cast<uint64_t>(l) == 1ULL;
  }

  static inline Index midpoint(Index l, Index r) {
    uint64_t diff = static_cast<uint64_t>(r) - static_cast<uint64_t>(l);
    return static_cast<Index>(static_cast<uint64_t>(l) + (diff >> 1));
  }

  static S default_val(Index xl, Index xr, Index yl, Index yr) {
    if constexpr (init_node != nullptr) {
      return init_node(xl, xr, yl, yr);
    } else {
      (void)xl;
      (void)xr;
      (void)yl;
      (void)yr;
      return e();
    }
  }

  int new_node(Index xl, Index xr, Index yl, Index yr) {
    pool.emplace_back(default_val(xl, xr, yl, yr), id());
    return (int)pool.size() - 1;
  }

  static void child_bounds(Index xl, Index xr, Index yl, Index yr, Index xs[2],
                           int &nx, Index ys[2], int &ny) {
    bool ux = is_unit(xl, xr), uy = is_unit(yl, yr);
    xs[0] = xl;
    xs[1] = ux ? xr : midpoint(xl, xr);
    nx = ux ? 1 : 2;
    ys[0] = yl;
    ys[1] = uy ? yr : midpoint(yl, yr);
    ny = uy ? 1 : 2;
  }

  void all_apply(int u, Index xl, Index xr, Index yl, Index yr, F f) {
    pool[u].val = mapping(f, pool[u].val, xr - xl, yr - yl);
    if (!(is_unit(xl, xr) && is_unit(yl, yr))) {
      if (pool[u].has_lazy) {
        pool[u].lazy = composition(f, pool[u].lazy);
      } else {
        pool[u].lazy = f;
        pool[u].has_lazy = true;
      }
    }
  }

  void push(int u, Index xl, Index xr, Index yl, Index yr) {
    if (is_unit(xl, xr) && is_unit(yl, yr))
      return;
    Index xs[2], ys[2];
    int nx, ny;
    child_bounds(xl, xr, yl, yr, xs, nx, ys, ny);

    for (int ix = 0; ix < nx; ++ix) {
      Index cxl = xs[ix], cxr = (ix + 1 < nx ? xs[ix + 1] : xr);
      for (int iy = 0; iy < ny; ++iy) {
        Index cyl = ys[iy], cyr = (iy + 1 < ny ? ys[iy + 1] : yr);
        int cid = ix * 2 + iy;
        if (pool[u].ch[cid] == -1) {
          int nxt = new_node(cxl, cxr, cyl, cyr);
          pool[u].ch[cid] = nxt;
        }
        if (pool[u].has_lazy) {
          all_apply(pool[u].ch[cid], cxl, cxr, cyl, cyr, pool[u].lazy);
        }
      }
    }
    pool[u].lazy = id();
    pool[u].has_lazy = false;
  }

  void update(int u, Index xl, Index xr, Index yl, Index yr) {
    Index xs[2], ys[2];
    int nx, ny;
    child_bounds(xl, xr, yl, yr, xs, nx, ys, ny);

    S res = e();
    bool first = true;
    for (int ix = 0; ix < nx; ++ix) {
      Index cxl = xs[ix], cxr = (ix + 1 < nx ? xs[ix + 1] : xr);
      for (int iy = 0; iy < ny; ++iy) {
        Index cyl = ys[iy], cyr = (iy + 1 < ny ? ys[iy + 1] : yr);
        int cid = ix * 2 + iy;
        int cu = pool[u].ch[cid];
        S cv = (cu == -1 ? default_val(cxl, cxr, cyl, cyr) : pool[cu].val);
        if (first) {
          res = cv;
          first = false;
        } else {
          res = op(res, cv);
        }
      }
    }
    pool[u].val = res;
  }

  void set(int u, Index xl, Index xr, Index yl, Index yr, Index x, Index y,
           S val) {
    if (is_unit(xl, xr) && is_unit(yl, yr)) {
      pool[u].val = val;
      return;
    }
    push(u, xl, xr, yl, yr);
    Index xs[2], ys[2];
    int nx, ny;
    child_bounds(xl, xr, yl, yr, xs, nx, ys, ny);

    int ix = (nx == 2 && x >= xs[1]) ? 1 : 0;
    int iy = (ny == 2 && y >= ys[1]) ? 1 : 0;
    Index cxl = xs[ix], cxr = (ix + 1 < nx ? xs[ix + 1] : xr);
    Index cyl = ys[iy], cyr = (iy + 1 < ny ? ys[iy + 1] : yr);
    set(pool[u].ch[ix * 2 + iy], cxl, cxr, cyl, cyr, x, y, val);
    update(u, xl, xr, yl, yr);
  }

  S get(int u, Index xl, Index xr, Index yl, Index yr, Index x, Index y) {
    if (u == -1)
      return default_val(x, x + 1, y, y + 1);
    if (is_unit(xl, xr) && is_unit(yl, yr))
      return pool[u].val;
    if (pool[u].has_lazy)
      push(u, xl, xr, yl, yr);
    Index xs[2], ys[2];
    int nx, ny;
    child_bounds(xl, xr, yl, yr, xs, nx, ys, ny);

    int ix = (nx == 2 && x >= xs[1]) ? 1 : 0;
    int iy = (ny == 2 && y >= ys[1]) ? 1 : 0;
    Index cxl = xs[ix], cxr = (ix + 1 < nx ? xs[ix + 1] : xr);
    Index cyl = ys[iy], cyr = (iy + 1 < ny ? ys[iy + 1] : yr);
    return get(pool[u].ch[ix * 2 + iy], cxl, cxr, cyl, cyr, x, y);
  }

  void apply(int u, Index xl, Index xr, Index yl, Index yr, Index qx1,
             Index qy1, Index qx2, Index qy2, F f) {
    if (qx2 <= xl || xr <= qx1 || qy2 <= yl || yr <= qy1)
      return;
    if (qx1 <= xl && xr <= qx2 && qy1 <= yl && yr <= qy2) {
      all_apply(u, xl, xr, yl, yr, f);
      return;
    }
    push(u, xl, xr, yl, yr);
    Index xs[2], ys[2];
    int nx, ny;
    child_bounds(xl, xr, yl, yr, xs, nx, ys, ny);

    for (int ix = 0; ix < nx; ++ix) {
      Index cxl = xs[ix], cxr = (ix + 1 < nx ? xs[ix + 1] : xr);
      for (int iy = 0; iy < ny; ++iy) {
        Index cyl = ys[iy], cyr = (iy + 1 < ny ? ys[iy + 1] : yr);
        apply(pool[u].ch[ix * 2 + iy], cxl, cxr, cyl, cyr, qx1, qy1, qx2, qy2,
              f);
      }
    }
    update(u, xl, xr, yl, yr);
  }

  S prod(int u, Index xl, Index xr, Index yl, Index yr, Index qx1, Index qy1,
         Index qx2, Index qy2) {
    if (qx2 <= xl || xr <= qx1 || qy2 <= yl || yr <= qy1)
      return e();
    if (u == -1) {
      return default_val(max(xl, qx1), min(xr, qx2), max(yl, qy1),
                         min(yr, qy2));
    }
    if (qx1 <= xl && xr <= qx2 && qy1 <= yl && yr <= qy2)
      return pool[u].val;
    if (pool[u].has_lazy)
      push(u, xl, xr, yl, yr);

    Index xs[2], ys[2];
    int nx, ny;
    child_bounds(xl, xr, yl, yr, xs, nx, ys, ny);

    S res = e();
    bool first = true;
    for (int ix = 0; ix < nx; ++ix) {
      Index cxl = xs[ix], cxr = (ix + 1 < nx ? xs[ix + 1] : xr);
      for (int iy = 0; iy < ny; ++iy) {
        Index cyl = ys[iy], cyr = (iy + 1 < ny ? ys[iy + 1] : yr);
        S cv = prod(pool[u].ch[ix * 2 + iy], cxl, cxr, cyl, cyr, qx1, qy1,
                    qx2, qy2);
        if (first) {
          res = cv;
          first = false;
        } else {
          res = op(res, cv);
        }
      }
    }
    return res;
  }
};

// 2. 矩形加算・矩形和特化 タグ永続型動的 2 次元セグメント木 (LazyDynamicAddSum2D)
// 10^9 × 10^9 以上の巨大座標や細長い矩形に対しても、1 クエリあたり必ず O(log X * log Y) で
// 矩形加算 (add) と矩形総和 (sum) を処理できる (push 不要のため高速かつ省メモリ)。
template <typename T = long long> struct LazyDynamicAddSum2D {
  using Index = long long;

private:
  struct YNode {
    T add_tag;
    T sub_sum;
    int left, right;
    YNode() : add_tag(0), sub_sum(0), left(-1), right(-1) {}
  };

  struct XNode {
    int left, right;
    int y_tag_root;
    int y_sub_root;
    XNode() : left(-1), right(-1), y_tag_root(-1), y_sub_root(-1) {}
  };

  Index XL, XR, YL, YR;
  vector<XNode> x_pool;
  vector<YNode> y_pool;
  int x_root;

public:
  LazyDynamicAddSum2D(Index max_x = (1LL << 30), Index max_y = (1LL << 30))
      : LazyDynamicAddSum2D(0, max_x, 0, max_y) {}

  LazyDynamicAddSum2D(Index xl, Index xr, Index yl, Index yr)
      : XL(xl), XR(xr), YL(yl), YR(yr), x_root(-1) {
    assert(xl <= xr && yl <= yr);
    clear();
  }

  void clear() {
    x_pool.clear();
    y_pool.clear();
    if (XL < XR && YL < YR) {
      x_root = new_x_node();
    } else {
      x_root = -1;
    }
  }

  void reserve(size_t x_cap, size_t y_cap) {
    x_pool.reserve(x_cap);
    y_pool.reserve(y_cap);
  }

  // 矩形区間 [x1, x2) × [y1, y2) の全要素に val を加算 (O(log X * log Y))
  void add(Index x1, Index y1, Index x2, Index y2, T val) {
    if (x1 >= x2 || y1 >= y2 || val == T(0))
      return;
    assert(XL <= x1 && x2 <= XR && YL <= y1 && y2 <= YR);
    add_x(x_root, XL, XR, x1, x2, y1, y2, val);
  }

  // 矩形区間 [x1, x2) × [y1, y2) の総和を取得 (O(log X * log Y))
  T sum(Index x1, Index y1, Index x2, Index y2) const {
    if (x1 >= x2 || y1 >= y2)
      return T(0);
    assert(XL <= x1 && x2 <= XR && YL <= y1 && y2 <= YR);
    return sum_x(x_root, XL, XR, x1, x2, y1, y2);
  }

  // 1 点 (x, y) の値を取得 (O(log X * log Y))
  T get(Index x, Index y) const {
    assert(XL <= x && x < XR && YL <= y && y < YR);
    return sum(x, y, x + 1, y + 1);
  }

  // 全矩形領域の総和を取得 (O(log Y))
  T all_sum() const {
    if (x_root == -1)
      return T(0);
    return sum_x(x_root, XL, XR, XL, XR, YL, YR);
  }

  int x_node_count() const { return (int)x_pool.size(); }
  int y_node_count() const { return (int)y_pool.size(); }
  int size() const { return x_node_count() + y_node_count(); }

private:
  static inline Index midpoint(Index l, Index r) {
    uint64_t diff = static_cast<uint64_t>(r) - static_cast<uint64_t>(l);
    return static_cast<Index>(static_cast<uint64_t>(l) + (diff >> 1));
  }

  int new_x_node() {
    x_pool.emplace_back();
    return (int)x_pool.size() - 1;
  }

  int new_y_node() {
    y_pool.emplace_back();
    return (int)y_pool.size() - 1;
  }

  int add_y(int yu, Index l, Index r, Index qy1, Index qy2, T val) {
    if (qy2 <= l || r <= qy1)
      return yu;
    if (yu == -1)
      yu = new_y_node();
    if (qy1 <= l && r <= qy2) {
      y_pool[yu].add_tag += val;
      return yu;
    }
    Index ov = min(r, qy2) - max(l, qy1);
    y_pool[yu].sub_sum += val * static_cast<T>(ov);
    Index m = midpoint(l, r);
    int nl = add_y(y_pool[yu].left, l, m, qy1, qy2, val);
    y_pool[yu].left = nl;
    int nr = add_y(y_pool[yu].right, m, r, qy1, qy2, val);
    y_pool[yu].right = nr;
    return yu;
  }

  T sum_y(int yu, Index l, Index r, Index qy1, Index qy2) const {
    if (yu == -1 || qy2 <= l || r <= qy1)
      return T(0);
    Index ov = min(r, qy2) - max(l, qy1);
    T res = y_pool[yu].add_tag * static_cast<T>(ov);
    if (qy1 <= l && r <= qy2) {
      return res + y_pool[yu].sub_sum;
    }
    Index m = midpoint(l, r);
    res += sum_y(y_pool[yu].left, l, m, qy1, qy2);
    res += sum_y(y_pool[yu].right, m, r, qy1, qy2);
    return res;
  }

  void add_x(int xu, Index l, Index r, Index qx1, Index qx2, Index qy1,
             Index qy2, T val) {
    if (qx2 <= l || r <= qx1)
      return;
    if (qx1 <= l && r <= qx2) {
      int nt = add_y(x_pool[xu].y_tag_root, YL, YR, qy1, qy2, val);
      x_pool[xu].y_tag_root = nt;
      return;
    }
    Index ov = min(r, qx2) - max(l, qx1);
    int ns = add_y(x_pool[xu].y_sub_root, YL, YR, qy1, qy2,
                   val * static_cast<T>(ov));
    x_pool[xu].y_sub_root = ns;

    Index m = midpoint(l, r);
    if (qx1 < m) {
      if (x_pool[xu].left == -1) {
        int nxt = new_x_node();
        x_pool[xu].left = nxt;
      }
      add_x(x_pool[xu].left, l, m, qx1, qx2, qy1, qy2, val);
    }
    if (m < qx2) {
      if (x_pool[xu].right == -1) {
        int nxt = new_x_node();
        x_pool[xu].right = nxt;
      }
      add_x(x_pool[xu].right, m, r, qx1, qx2, qy1, qy2, val);
    }
  }

  T sum_x(int xu, Index l, Index r, Index qx1, Index qx2, Index qy1,
          Index qy2) const {
    if (xu == -1 || qx2 <= l || r <= qx1)
      return T(0);
    Index ov = min(r, qx2) - max(l, qx1);
    T res = static_cast<T>(ov) * sum_y(x_pool[xu].y_tag_root, YL, YR, qy1, qy2);
    if (qx1 <= l && r <= qx2) {
      return res + sum_y(x_pool[xu].y_sub_root, YL, YR, qy1, qy2);
    }
    Index m = midpoint(l, r);
    res += sum_x(x_pool[xu].left, l, m, qx1, qx2, qy1, qy2);
    res += sum_x(x_pool[xu].right, m, r, qx1, qx2, qy1, qy2);
    return res;
  }
};
