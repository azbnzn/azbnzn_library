#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <vector>

using namespace std;

// 1. 完全永続遅延 2 次元セグメント木 (永続四分木 + Copy-on-Push)
// 過去バージョンをすべて保持したまま、矩形区間 [x1, x2) × [y1, y2) への任意の遅延作用
// (Range Assign, Range Affine, Range Add + Min/Max 等) と copy_rect を処理する。
// 参照クエリ (get / prod / all_prod) はノードを生成しない (const)。
// ※ 矩形加算 + 矩形和だけを高速に処理したい場合は下の LazyPersistentAddSum2D を推奨。
template <class S, S (*op)(S, S), S (*e)(), class F,
          S (*mapping)(F, S, long long, long long), F (*composition)(F, F),
          F (*id)(),
          S (*init_node)(long long, long long, long long, long long) = nullptr>
struct LazyPersistentSegTree2D {
  using Index = long long;

private:
  struct Node {
    S val;
    F lazy;
    int ch[4];
    bool has_lazy;
    Node(S v, F lz, int c0, int c1, int c2, int c3, bool hl)
        : val(v), lazy(lz), ch{c0, c1, c2, c3}, has_lazy(hl) {}
  };

  Index XL, XR, YL, YR;
  vector<Node> pool;

public:
  LazyPersistentSegTree2D(Index max_x = (1LL << 15), Index max_y = (1LL << 15))
      : LazyPersistentSegTree2D(0, max_x, 0, max_y) {}

  LazyPersistentSegTree2D(Index xl, Index xr, Index yl, Index yr)
      : XL(xl), XR(xr), YL(yl), YR(yr) {
    assert(xl <= xr && yl <= yr);
  }

  int empty_root() const { return -1; }
  void clear() { pool.clear(); }
  void reserve(size_t cap) { pool.reserve(cap); }
  int node_count() const { return (int)pool.size(); }

  // version root の (x, y) を val に更新した新しい根IDを返す
  int set(int root, Index x, Index y, S val) {
    assert(XL <= x && x < XR && YL <= y && y < YR);
    return set_rec(root, XL, XR, YL, YR, x, y, val);
  }

  // version root の矩形区間 [x1, x2) × [y1, y2) に作用素 f を適用した新しい根IDを返す
  int apply(int root, Index x1, Index y1, Index x2, Index y2, F f) {
    if (x1 >= x2 || y1 >= y2)
      return root;
    assert(XL <= x1 && x2 <= XR && YL <= y1 && y2 <= YR);
    return apply_rec(root, XL, XR, YL, YR, x1, y1, x2, y2, f);
  }

  // version dst_root の矩形 [x1, x2) × [y1, y2) を src_root の同じ矩形で置き換えた新しい根IDを返す
  int copy_rect(int dst_root, int src_root, Index x1, Index y1, Index x2,
                Index y2) {
    if (x1 >= x2 || y1 >= y2)
      return dst_root;
    assert(XL <= x1 && x2 <= XR && YL <= y1 && y2 <= YR);
    return copy_rec(dst_root, src_root, XL, XR, YL, YR, x1, y1, x2, y2);
  }

  // version root における (x, y) を取得 (ノード生成なし)
  S get(int root, Index x, Index y) const {
    assert(XL <= x && x < XR && YL <= y && y < YR);
    int u = root;
    Index xl = XL, xr = XR, yl = YL, yr = YR;
    bool has_acc = false;
    F acc = id();
    while (u != -1 && !(is_unit(xl, xr) && is_unit(yl, yr))) {
      if (pool[u].has_lazy) {
        acc = has_acc ? composition(acc, pool[u].lazy) : pool[u].lazy;
        has_acc = true;
      }
      Index xs[2], ys[2];
      int nx, ny;
      child_bounds(xl, xr, yl, yr, xs, nx, ys, ny);
      int ix = (nx == 2 && x >= xs[1]) ? 1 : 0;
      int iy = (ny == 2 && y >= ys[1]) ? 1 : 0;
      xl = xs[ix];
      xr = (ix + 1 < nx ? xs[ix + 1] : xr);
      yl = ys[iy];
      yr = (iy + 1 < ny ? ys[iy + 1] : yr);
      u = pool[u].ch[ix * 2 + iy];
    }
    if (u == -1) {
      S base = default_val(x, x + 1, y, y + 1);
      return has_acc ? mapping(acc, base, 1, 1) : base;
    }
    return has_acc ? mapping(acc, pool[u].val, 1, 1) : pool[u].val;
  }

  // version root における矩形区間 [x1, x2) × [y1, y2) の総積を取得 (ノード生成なし)
  S prod(int root, Index x1, Index y1, Index x2, Index y2) const {
    if (x1 >= x2 || y1 >= y2)
      return e();
    assert(XL <= x1 && x2 <= XR && YL <= y1 && y2 <= YR);
    return prod_rec(root, XL, XR, YL, YR, x1, y1, x2, y2, false, id());
  }

  // version root の全矩形領域の総積を取得 (O(1))
  S all_prod(int root) const {
    if (XL >= XR || YL >= YR)
      return e();
    if (root == -1)
      return default_val(XL, XR, YL, YR);
    return pool[root].val;
  }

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

  int make_leaf(S val) {
    pool.emplace_back(val, id(), -1, -1, -1, -1, false);
    return (int)pool.size() - 1;
  }

  int make_node(Index xl, Index xr, Index yl, Index yr, const int c[4]) {
    Index xs[2], ys[2];
    int nx, ny;
    child_bounds(xl, xr, yl, yr, xs, nx, ys, ny);

    S res = e();
    bool first = true;
    for (int ix = 0; ix < nx; ++ix) {
      Index cxl = xs[ix], cxr = (ix + 1 < nx ? xs[ix + 1] : xr);
      for (int iy = 0; iy < ny; ++iy) {
        Index cyl = ys[iy], cyr = (iy + 1 < ny ? ys[iy + 1] : yr);
        int cu = c[ix * 2 + iy];
        S cv = (cu == -1 ? default_val(cxl, cxr, cyl, cyr) : pool[cu].val);
        if (first) {
          res = cv;
          first = false;
        } else {
          res = op(res, cv);
        }
      }
    }
    pool.emplace_back(res, id(), c[0], c[1], c[2], c[3], false);
    return (int)pool.size() - 1;
  }

  int clone_apply(int u, Index xl, Index xr, Index yl, Index yr, F f) {
    Node nd = (u == -1) ? Node(default_val(xl, xr, yl, yr), id(), -1, -1, -1,
                               -1, false)
                        : pool[u];
    nd.val = mapping(f, nd.val, xr - xl, yr - yl);
    if (!(is_unit(xl, xr) && is_unit(yl, yr))) {
      nd.lazy = nd.has_lazy ? composition(f, nd.lazy) : f;
      nd.has_lazy = true;
    }
    pool.push_back(nd);
    return (int)pool.size() - 1;
  }

  void clone_push(int u, Index xl, Index xr, Index yl, Index yr, int out_c[4]) {
    if (u == -1) {
      out_c[0] = out_c[1] = out_c[2] = out_c[3] = -1;
      return;
    }
    int c[4] = {pool[u].ch[0], pool[u].ch[1], pool[u].ch[2], pool[u].ch[3]};
    bool hl = pool[u].has_lazy;
    if (!hl) {
      for (int k = 0; k < 4; ++k)
        out_c[k] = c[k];
      return;
    }
    F lz = pool[u].lazy;
    Index xs[2], ys[2];
    int nx, ny;
    child_bounds(xl, xr, yl, yr, xs, nx, ys, ny);
    for (int k = 0; k < 4; ++k)
      out_c[k] = -1;
    for (int ix = 0; ix < nx; ++ix) {
      Index cxl = xs[ix], cxr = (ix + 1 < nx ? xs[ix + 1] : xr);
      for (int iy = 0; iy < ny; ++iy) {
        Index cyl = ys[iy], cyr = (iy + 1 < ny ? ys[iy + 1] : yr);
        int cid = ix * 2 + iy;
        out_c[cid] = clone_apply(c[cid], cxl, cxr, cyl, cyr, lz);
      }
    }
  }

  int set_rec(int u, Index xl, Index xr, Index yl, Index yr, Index x, Index y,
              S val) {
    if (is_unit(xl, xr) && is_unit(yl, yr))
      return make_leaf(val);
    int c[4];
    clone_push(u, xl, xr, yl, yr, c);
    Index xs[2], ys[2];
    int nx, ny;
    child_bounds(xl, xr, yl, yr, xs, nx, ys, ny);

    int ix = (nx == 2 && x >= xs[1]) ? 1 : 0;
    int iy = (ny == 2 && y >= ys[1]) ? 1 : 0;
    Index cxl = xs[ix], cxr = (ix + 1 < nx ? xs[ix + 1] : xr);
    Index cyl = ys[iy], cyr = (iy + 1 < ny ? ys[iy + 1] : yr);
    int cid = ix * 2 + iy;
    c[cid] = set_rec(c[cid], cxl, cxr, cyl, cyr, x, y, val);
    return make_node(xl, xr, yl, yr, c);
  }

  int apply_rec(int u, Index xl, Index xr, Index yl, Index yr, Index qx1,
                Index qy1, Index qx2, Index qy2, F f) {
    if (qx2 <= xl || xr <= qx1 || qy2 <= yl || yr <= qy1)
      return u;
    if (qx1 <= xl && xr <= qx2 && qy1 <= yl && yr <= qy2)
      return clone_apply(u, xl, xr, yl, yr, f);

    int c[4];
    clone_push(u, xl, xr, yl, yr, c);
    Index xs[2], ys[2];
    int nx, ny;
    child_bounds(xl, xr, yl, yr, xs, nx, ys, ny);

    for (int ix = 0; ix < nx; ++ix) {
      Index cxl = xs[ix], cxr = (ix + 1 < nx ? xs[ix + 1] : xr);
      for (int iy = 0; iy < ny; ++iy) {
        Index cyl = ys[iy], cyr = (iy + 1 < ny ? ys[iy + 1] : yr);
        int cid = ix * 2 + iy;
        c[cid] =
            apply_rec(c[cid], cxl, cxr, cyl, cyr, qx1, qy1, qx2, qy2, f);
      }
    }
    return make_node(xl, xr, yl, yr, c);
  }

  int copy_rec(int du, int su, Index xl, Index xr, Index yl, Index yr,
               Index qx1, Index qy1, Index qx2, Index qy2) {
    if (qx2 <= xl || xr <= qx1 || qy2 <= yl || yr <= qy1)
      return du;
    if (qx1 <= xl && xr <= qx2 && qy1 <= yl && yr <= qy2)
      return su;

    int dc[4], sc[4];
    clone_push(du, xl, xr, yl, yr, dc);
    clone_push(su, xl, xr, yl, yr, sc);
    Index xs[2], ys[2];
    int nx, ny;
    child_bounds(xl, xr, yl, yr, xs, nx, ys, ny);

    for (int ix = 0; ix < nx; ++ix) {
      Index cxl = xs[ix], cxr = (ix + 1 < nx ? xs[ix + 1] : xr);
      for (int iy = 0; iy < ny; ++iy) {
        Index cyl = ys[iy], cyr = (iy + 1 < ny ? ys[iy + 1] : yr);
        int cid = ix * 2 + iy;
        dc[cid] = copy_rec(dc[cid], sc[cid], cxl, cxr, cyl, cyr, qx1, qy1, qx2,
                           qy2);
      }
    }
    return make_node(xl, xr, yl, yr, dc);
  }

  S prod_rec(int u, Index xl, Index xr, Index yl, Index yr, Index qx1,
             Index qy1, Index qx2, Index qy2, bool has_acc, F acc) const {
    if (qx2 <= xl || xr <= qx1 || qy2 <= yl || yr <= qy1)
      return e();
    if (u == -1) {
      Index cxl = max(xl, qx1), cxr = min(xr, qx2);
      Index cyl = max(yl, qy1), cyr = min(yr, qy2);
      S base = default_val(cxl, cxr, cyl, cyr);
      return has_acc ? mapping(acc, base, cxr - cxl, cyr - cyl) : base;
    }
    if (qx1 <= xl && xr <= qx2 && qy1 <= yl && yr <= qy2) {
      return has_acc ? mapping(acc, pool[u].val, xr - xl, yr - yl)
                     : pool[u].val;
    }
    bool nhas = has_acc;
    F nacc = acc;
    if (pool[u].has_lazy) {
      nacc = has_acc ? composition(acc, pool[u].lazy) : pool[u].lazy;
      nhas = true;
    }

    Index xs[2], ys[2];
    int nx, ny;
    child_bounds(xl, xr, yl, yr, xs, nx, ys, ny);

    S res = e();
    bool first = true;
    for (int ix = 0; ix < nx; ++ix) {
      Index cxl = xs[ix], cxr = (ix + 1 < nx ? xs[ix + 1] : xr);
      for (int iy = 0; iy < ny; ++iy) {
        Index cyl = ys[iy], cyr = (iy + 1 < ny ? ys[iy + 1] : yr);
        S cv = prod_rec(pool[u].ch[ix * 2 + iy], cxl, cxr, cyl, cyr, qx1, qy1,
                        qx2, qy2, nhas, nacc);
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

// 2. 矩形加算・矩形和特化 完全永続タグ永続型 2 次元セグメント木 (LazyPersistentAddSum2D)
// 巨大座標・細長い矩形を含む過去の全バージョンに対して、矩形加算 (add -> 新しい根ID) と
// 矩形和 (sum) をどちらも 1 クエリ必ず O(log X * log Y) で処理する。参照はノードを生成しない。
template <typename T = long long> struct LazyPersistentAddSum2D {
  using Index = long long;

private:
  struct YNode {
    T add_tag;
    T sub_sum;
    int left, right;
    YNode(T tag, T sub, int l, int r)
        : add_tag(tag), sub_sum(sub), left(l), right(r) {}
  };

  struct XNode {
    int left, right;
    int y_tag_root;
    int y_sub_root;
    XNode(int l, int r, int yt, int ys)
        : left(l), right(r), y_tag_root(yt), y_sub_root(ys) {}
  };

  Index XL, XR, YL, YR;
  vector<XNode> x_pool;
  vector<YNode> y_pool;

public:
  LazyPersistentAddSum2D(Index max_x = (1LL << 30), Index max_y = (1LL << 30))
      : LazyPersistentAddSum2D(0, max_x, 0, max_y) {}

  LazyPersistentAddSum2D(Index xl, Index xr, Index yl, Index yr)
      : XL(xl), XR(xr), YL(yl), YR(yr) {
    assert(xl <= xr && yl <= yr);
  }

  int empty_root() const { return -1; }

  void clear() {
    x_pool.clear();
    y_pool.clear();
  }

  void reserve(size_t x_cap, size_t y_cap) {
    x_pool.reserve(x_cap);
    y_pool.reserve(y_cap);
  }

  // version root の矩形 [x1, x2) × [y1, y2) に val を加算した新しい根IDを返す (O(log X * log Y))
  int add(int root, Index x1, Index y1, Index x2, Index y2, T val) {
    if (x1 >= x2 || y1 >= y2 || val == T(0))
      return root;
    assert(XL <= x1 && x2 <= XR && YL <= y1 && y2 <= YR);
    return add_x(root, XL, XR, x1, x2, y1, y2, val);
  }

  // version root における矩形 [x1, x2) × [y1, y2) の総和を取得 (ノード生成なし, O(log X * log Y))
  T sum(int root, Index x1, Index y1, Index x2, Index y2) const {
    if (x1 >= x2 || y1 >= y2)
      return T(0);
    assert(XL <= x1 && x2 <= XR && YL <= y1 && y2 <= YR);
    return sum_x(root, XL, XR, x1, x2, y1, y2);
  }

  // version root における 1 点 (x, y) を取得 (O(log X * log Y))
  T get(int root, Index x, Index y) const {
    assert(XL <= x && x < XR && YL <= y && y < YR);
    return sum(root, x, y, x + 1, y + 1);
  }

  T all_sum(int root) const {
    if (XL >= XR || YL >= YR)
      return T(0);
    return sum_x(root, XL, XR, XL, XR, YL, YR);
  }

  int x_node_count() const { return (int)x_pool.size(); }
  int y_node_count() const { return (int)y_pool.size(); }
  int node_count() const { return x_node_count() + y_node_count(); }

private:
  static inline Index midpoint(Index l, Index r) {
    uint64_t diff = static_cast<uint64_t>(r) - static_cast<uint64_t>(l);
    return static_cast<Index>(static_cast<uint64_t>(l) + (diff >> 1));
  }

  int add_y(int yu, Index l, Index r, Index qy1, Index qy2, T val) {
    if (qy2 <= l || r <= qy1)
      return yu;
    T tag = (yu == -1 ? T(0) : y_pool[yu].add_tag);
    T sub = (yu == -1 ? T(0) : y_pool[yu].sub_sum);
    int lc = (yu == -1 ? -1 : y_pool[yu].left);
    int rc = (yu == -1 ? -1 : y_pool[yu].right);
    if (qy1 <= l && r <= qy2) {
      y_pool.emplace_back(tag + val, sub, lc, rc);
      return (int)y_pool.size() - 1;
    }
    Index ov = min(r, qy2) - max(l, qy1);
    sub += val * static_cast<T>(ov);
    Index m = midpoint(l, r);
    lc = add_y(lc, l, m, qy1, qy2, val);
    rc = add_y(rc, m, r, qy1, qy2, val);
    y_pool.emplace_back(tag, sub, lc, rc);
    return (int)y_pool.size() - 1;
  }

  T sum_y(int yu, Index l, Index r, Index qy1, Index qy2) const {
    if (yu == -1 || qy2 <= l || r <= qy1)
      return T(0);
    Index ov = min(r, qy2) - max(l, qy1);
    T res = y_pool[yu].add_tag * static_cast<T>(ov);
    if (qy1 <= l && r <= qy2)
      return res + y_pool[yu].sub_sum;
    Index m = midpoint(l, r);
    res += sum_y(y_pool[yu].left, l, m, qy1, qy2);
    res += sum_y(y_pool[yu].right, m, r, qy1, qy2);
    return res;
  }

  int add_x(int xu, Index l, Index r, Index qx1, Index qx2, Index qy1,
            Index qy2, T val) {
    if (qx2 <= l || r <= qx1)
      return xu;
    int lc = (xu == -1 ? -1 : x_pool[xu].left);
    int rc = (xu == -1 ? -1 : x_pool[xu].right);
    int yt = (xu == -1 ? -1 : x_pool[xu].y_tag_root);
    int ys = (xu == -1 ? -1 : x_pool[xu].y_sub_root);
    if (qx1 <= l && r <= qx2) {
      yt = add_y(yt, YL, YR, qy1, qy2, val);
      x_pool.emplace_back(lc, rc, yt, ys);
      return (int)x_pool.size() - 1;
    }
    Index ov = min(r, qx2) - max(l, qx1);
    ys = add_y(ys, YL, YR, qy1, qy2, val * static_cast<T>(ov));
    Index m = midpoint(l, r);
    lc = add_x(lc, l, m, qx1, qx2, qy1, qy2, val);
    rc = add_x(rc, m, r, qx1, qx2, qy1, qy2, val);
    x_pool.emplace_back(lc, rc, yt, ys);
    return (int)x_pool.size() - 1;
  }

  T sum_x(int xu, Index l, Index r, Index qx1, Index qx2, Index qy1,
          Index qy2) const {
    if (xu == -1 || qx2 <= l || r <= qx1)
      return T(0);
    Index ov = min(r, qx2) - max(l, qx1);
    T res =
        static_cast<T>(ov) * sum_y(x_pool[xu].y_tag_root, YL, YR, qy1, qy2);
    if (qx1 <= l && r <= qx2)
      return res + sum_y(x_pool[xu].y_sub_root, YL, YR, qy1, qy2);
    Index m = midpoint(l, r);
    res += sum_x(x_pool[xu].left, l, m, qx1, qx2, qy1, qy2);
    res += sum_x(x_pool[xu].right, m, r, qx1, qx2, qy1, qy2);
    return res;
  }
};
