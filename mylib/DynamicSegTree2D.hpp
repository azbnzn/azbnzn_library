#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <vector>

using namespace std;

// 動的 2 次元セグメント木 (2D Dynamic Segment Tree / Sparse 2D Segment Tree)
// 座標範囲 [XL, XR) × [YL, YR) (例: 10^9 × 10^9 や負座標) に対して、
// オンデマンドにノードを生成しながら点更新・矩形領域クエリを O(log X * log Y) で処理する。
// 注意: 演算 op は可換 (op(a, b) == op(b, a)) である必要があります。
//
// S: 要素の型
// op: 2つの S を結合する可換演算
// e: 単位元を返す関数
template <class S, S (*op)(S, S), S (*e)()> struct DynamicSegTree2D {
  using Index = long long;

private:
  struct YNode {
    S val;
    int left, right;
    YNode(S v) : val(v), left(-1), right(-1) {}
  };

  struct XNode {
    int left, right;
    int y_root;
    XNode() : left(-1), right(-1), y_root(-1) {}
  };

  Index XL, XR, YL, YR;
  vector<XNode> x_pool;
  vector<YNode> y_pool;
  int x_root;

public:
  DynamicSegTree2D(Index max_x = (1LL << 30), Index max_y = (1LL << 30))
      : DynamicSegTree2D(0, max_x, 0, max_y) {}

  DynamicSegTree2D(Index xl, Index xr, Index yl, Index yr)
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

  // (x, y) の値を val に置き換える (任意の可換モノイド対応, O(log X * log Y))
  void set(Index x, Index y, S val) {
    assert(XL <= x && x < XR && YL <= y && y < YR);
    set_x(x_root, XL, XR, x, y, val);
  }

  // (x, y) の値に val を作用: A[x][y] = op(A[x][y], val) (O(log X * log Y))
  void apply(Index x, Index y, S val) {
    assert(XL <= x && x < XR && YL <= y && y < YR);
    apply_x(x_root, XL, XR, x, y, val);
  }

  // (x, y) の値を取得 (O(log X * log Y))
  S get(Index x, Index y) const {
    assert(XL <= x && x < XR && YL <= y && y < YR);
    int xu = x_root;
    Index l = XL, r = XR;
    while (xu != -1 && !is_unit(l, r)) {
      Index m = midpoint(l, r);
      if (x < m) {
        xu = x_pool[xu].left;
        r = m;
      } else {
        xu = x_pool[xu].right;
        l = m;
      }
    }
    if (xu == -1)
      return e();
    return get_y(x_pool[xu].y_root, y);
  }

  // 矩形区間 [x1, x2) × [y1, y2) の総積を取得 (O(log X * log Y))
  S prod(Index x1, Index y1, Index x2, Index y2) const {
    if (x1 >= x2 || y1 >= y2)
      return e();
    assert(XL <= x1 && x2 <= XR && YL <= y1 && y2 <= YR);
    return prod_x(x_root, XL, XR, x1, x2, y1, y2);
  }

  // 全矩形領域 [XL, XR) × [YL, YR) の総積を取得 (O(1))
  S all_prod() const {
    if (x_root == -1 || x_pool[x_root].y_root == -1)
      return e();
    return y_pool[x_pool[x_root].y_root].val;
  }

  int x_node_count() const { return (int)x_pool.size(); }
  int y_node_count() const { return (int)y_pool.size(); }
  int size() const { return x_node_count() + y_node_count(); }

private:
  static inline bool is_unit(Index l, Index r) {
    return static_cast<uint64_t>(r) - static_cast<uint64_t>(l) == 1ULL;
  }

  static inline Index midpoint(Index l, Index r) {
    uint64_t diff = static_cast<uint64_t>(r) - static_cast<uint64_t>(l);
    return static_cast<Index>(static_cast<uint64_t>(l) + (diff >> 1));
  }

  int new_x_node() {
    x_pool.emplace_back();
    return (int)x_pool.size() - 1;
  }

  int new_y_node() {
    y_pool.emplace_back(e());
    return (int)y_pool.size() - 1;
  }

  S get_y(int yu, Index y) const {
    Index l = YL, r = YR;
    while (yu != -1 && !is_unit(l, r)) {
      Index m = midpoint(l, r);
      if (y < m) {
        yu = y_pool[yu].left;
        r = m;
      } else {
        yu = y_pool[yu].right;
        l = m;
      }
    }
    return (yu == -1 ? e() : y_pool[yu].val);
  }

  void update_y(int yu) {
    S lv = (y_pool[yu].left == -1 ? e() : y_pool[y_pool[yu].left].val);
    S rv = (y_pool[yu].right == -1 ? e() : y_pool[y_pool[yu].right].val);
    y_pool[yu].val = op(lv, rv);
  }

  int set_y(int yu, Index l, Index r, Index y, S val) {
    if (yu == -1)
      yu = new_y_node();
    if (is_unit(l, r)) {
      y_pool[yu].val = val;
      return yu;
    }
    Index m = midpoint(l, r);
    if (y < m) {
      int nxt = set_y(y_pool[yu].left, l, m, y, val);
      y_pool[yu].left = nxt;
    } else {
      int nxt = set_y(y_pool[yu].right, m, r, y, val);
      y_pool[yu].right = nxt;
    }
    update_y(yu);
    return yu;
  }

  int apply_y(int yu, Index l, Index r, Index y, S val) {
    if (yu == -1)
      yu = new_y_node();
    if (is_unit(l, r)) {
      y_pool[yu].val = op(y_pool[yu].val, val);
      return yu;
    }
    Index m = midpoint(l, r);
    if (y < m) {
      int nxt = apply_y(y_pool[yu].left, l, m, y, val);
      y_pool[yu].left = nxt;
    } else {
      int nxt = apply_y(y_pool[yu].right, m, r, y, val);
      y_pool[yu].right = nxt;
    }
    update_y(yu);
    return yu;
  }

  S prod_y(int yu, Index l, Index r, Index qy1, Index qy2) const {
    if (yu == -1 || qy2 <= l || r <= qy1)
      return e();
    if (qy1 <= l && r <= qy2)
      return y_pool[yu].val;
    Index m = midpoint(l, r);
    return op(prod_y(y_pool[yu].left, l, m, qy1, qy2),
              prod_y(y_pool[yu].right, m, r, qy1, qy2));
  }

  void set_x(int xu, Index l, Index r, Index x, Index y, S val) {
    if (is_unit(l, r)) {
      int ny = set_y(x_pool[xu].y_root, YL, YR, y, val);
      x_pool[xu].y_root = ny;
      return;
    }
    Index m = midpoint(l, r);
    if (x < m) {
      if (x_pool[xu].left == -1) {
        int nxt = new_x_node();
        x_pool[xu].left = nxt;
      }
      set_x(x_pool[xu].left, l, m, x, y, val);
    } else {
      if (x_pool[xu].right == -1) {
        int nxt = new_x_node();
        x_pool[xu].right = nxt;
      }
      set_x(x_pool[xu].right, m, r, x, y, val);
    }
    int lx = x_pool[xu].left, rx = x_pool[xu].right;
    S lv = (lx == -1 ? e() : get_y(x_pool[lx].y_root, y));
    S rv = (rx == -1 ? e() : get_y(x_pool[rx].y_root, y));
    int ny = set_y(x_pool[xu].y_root, YL, YR, y, op(lv, rv));
    x_pool[xu].y_root = ny;
  }

  void apply_x(int xu, Index l, Index r, Index x, Index y, S val) {
    int ny = apply_y(x_pool[xu].y_root, YL, YR, y, val);
    x_pool[xu].y_root = ny;
    if (is_unit(l, r))
      return;
    Index m = midpoint(l, r);
    if (x < m) {
      if (x_pool[xu].left == -1) {
        int nxt = new_x_node();
        x_pool[xu].left = nxt;
      }
      apply_x(x_pool[xu].left, l, m, x, y, val);
    } else {
      if (x_pool[xu].right == -1) {
        int nxt = new_x_node();
        x_pool[xu].right = nxt;
      }
      apply_x(x_pool[xu].right, m, r, x, y, val);
    }
  }

  S prod_x(int xu, Index l, Index r, Index qx1, Index qx2, Index qy1,
           Index qy2) const {
    if (xu == -1 || qx2 <= l || r <= qx1)
      return e();
    if (qx1 <= l && r <= qx2)
      return prod_y(x_pool[xu].y_root, YL, YR, qy1, qy2);
    Index m = midpoint(l, r);
    return op(prod_x(x_pool[xu].left, l, m, qx1, qx2, qy1, qy2),
              prod_x(x_pool[xu].right, m, r, qx1, qx2, qy1, qy2));
  }
};
