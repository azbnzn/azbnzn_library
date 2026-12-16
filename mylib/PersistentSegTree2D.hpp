#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <vector>

using namespace std;

// 完全永続 2 次元セグメント木 (Fully Persistent 2D Segment Tree)
// 座標範囲 [XL, XR) × [YL, YR) (例: 10^9 × 10^9 や負座標) に対して、
// 過去のあらゆるバージョン (root ID) を保持したまま 1 点更新 (set / apply) と
// 矩形領域クエリ (prod) を O(log X * log Y) で処理する。参照クエリはノードを生成しない。
// 注意: 演算 op は可換 (op(a, b) == op(b, a)) である必要があります。
//
// S: 要素の型
// op: 2つの S を結合する可換演算
// e: 単位元を返す関数
template <class S, S (*op)(S, S), S (*e)()> struct PersistentSegTree2D {
  using Index = long long;

private:
  struct YNode {
    S val;
    int left, right;
    YNode(S v, int l, int r) : val(v), left(l), right(r) {}
  };

  struct XNode {
    int left, right;
    int y_root;
    XNode(int l, int r, int yr) : left(l), right(r), y_root(yr) {}
  };

  Index XL, XR, YL, YR;
  vector<XNode> x_pool;
  vector<YNode> y_pool;

public:
  PersistentSegTree2D(Index max_x = (1LL << 30), Index max_y = (1LL << 30))
      : PersistentSegTree2D(0, max_x, 0, max_y) {}

  PersistentSegTree2D(Index xl, Index xr, Index yl, Index yr)
      : XL(xl), XR(xr), YL(yl), YR(yr) {
    assert(xl <= xr && yl <= yr);
  }

  // 空 (すべて e()) の初期バージョン (根ノードID = -1) を返す
  int empty_root() const { return -1; }

  void clear() {
    x_pool.clear();
    y_pool.clear();
  }

  void reserve(size_t x_cap, size_t y_cap) {
    x_pool.reserve(x_cap);
    y_pool.reserve(y_cap);
  }

  // 2次元配列 v から初期バージョンを O(HW log H) で構築 (座標範囲も [0, H) × [0, W) に設定)
  int build(const vector<vector<S>> &v) {
    XL = 0;
    XR = (Index)v.size();
    YL = 0;
    YR = (XR == 0 ? 0 : (Index)v[0].size());
    if (XL == XR || YL == YR)
      return -1;
    for (Index i = 1; i < XR; ++i) {
      assert((Index)v[i].size() == YR);
    }
    return build_x(0, XR, v);
  }

  // version root の (x, y) を val に置き換えた新しい根IDを返す (O(log X * log Y))
  int set(int root, Index x, Index y, S val) {
    assert(XL <= x && x < XR && YL <= y && y < YR);
    return set_x(root, XL, XR, x, y, val);
  }

  // version root の (x, y) に val を作用 (A[x][y] = op(A[x][y], val)) した新しい根IDを返す (O(log X * log Y))
  int apply(int root, Index x, Index y, S val) {
    assert(XL <= x && x < XR && YL <= y && y < YR);
    return apply_x(root, XL, XR, x, y, val);
  }

  // version root における (x, y) を取得 (ノード生成なし, O(log X * log Y))
  S get(int root, Index x, Index y) const {
    assert(XL <= x && x < XR && YL <= y && y < YR);
    int xu = root;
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

  // version root における矩形区間 [x1, x2) × [y1, y2) の総積を取得 (ノード生成なし, O(log X * log Y))
  S prod(int root, Index x1, Index y1, Index x2, Index y2) const {
    if (x1 >= x2 || y1 >= y2)
      return e();
    assert(XL <= x1 && x2 <= XR && YL <= y1 && y2 <= YR);
    return prod_x(root, XL, XR, x1, x2, y1, y2);
  }

  // version root の全矩形領域の総積を取得 (O(1))
  S all_prod(int root) const {
    if (root == -1 || x_pool[root].y_root == -1)
      return e();
    return y_pool[x_pool[root].y_root].val;
  }

  int x_node_count() const { return (int)x_pool.size(); }
  int y_node_count() const { return (int)y_pool.size(); }
  int node_count() const { return x_node_count() + y_node_count(); }

private:
  static inline bool is_unit(Index l, Index r) {
    return static_cast<uint64_t>(r) - static_cast<uint64_t>(l) == 1ULL;
  }

  static inline Index midpoint(Index l, Index r) {
    uint64_t diff = static_cast<uint64_t>(r) - static_cast<uint64_t>(l);
    return static_cast<Index>(static_cast<uint64_t>(l) + (diff >> 1));
  }

  int make_x_node(int l, int r, int yr) {
    x_pool.emplace_back(l, r, yr);
    return (int)x_pool.size() - 1;
  }

  int make_y_node(S val, int l, int r) {
    y_pool.emplace_back(val, l, r);
    return (int)y_pool.size() - 1;
  }

  int merge_y_build(int lu, int ru) {
    if (lu == -1)
      return ru;
    if (ru == -1)
      return lu;
    S val = op(y_pool[lu].val, y_pool[ru].val);
    int ll = y_pool[lu].left, lr = y_pool[lu].right;
    int rl = y_pool[ru].left, rr = y_pool[ru].right;
    if (ll == -1 && lr == -1 && rl == -1 && rr == -1) {
      return make_y_node(val, -1, -1);
    }
    int nl = merge_y_build(ll, rl);
    int nr = merge_y_build(lr, rr);
    return make_y_node(val, nl, nr);
  }

  int build_y(Index l, Index r, const vector<S> &row) {
    if (is_unit(l, r))
      return make_y_node(row[l], -1, -1);
    Index m = midpoint(l, r);
    int lc = build_y(l, m, row);
    int rc = build_y(m, r, row);
    S val = op(y_pool[lc].val, y_pool[rc].val);
    return make_y_node(val, lc, rc);
  }

  int build_x(Index l, Index r, const vector<vector<S>> &v) {
    if (is_unit(l, r)) {
      int yr = build_y(YL, YR, v[l]);
      return make_x_node(-1, -1, yr);
    }
    Index m = midpoint(l, r);
    int lc = build_x(l, m, v);
    int rc = build_x(m, r, v);
    int yr = merge_y_build(x_pool[lc].y_root, x_pool[rc].y_root);
    return make_x_node(lc, rc, yr);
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

  int set_y(int yu, Index l, Index r, Index y, S val) {
    if (is_unit(l, r))
      return make_y_node(val, -1, -1);
    int lc = (yu == -1 ? -1 : y_pool[yu].left);
    int rc = (yu == -1 ? -1 : y_pool[yu].right);
    Index m = midpoint(l, r);
    if (y < m) {
      lc = set_y(lc, l, m, y, val);
    } else {
      rc = set_y(rc, m, r, y, val);
    }
    S lv = (lc == -1 ? e() : y_pool[lc].val);
    S rv = (rc == -1 ? e() : y_pool[rc].val);
    return make_y_node(op(lv, rv), lc, rc);
  }

  int apply_y(int yu, Index l, Index r, Index y, S val) {
    if (is_unit(l, r)) {
      S cur = (yu == -1 ? e() : y_pool[yu].val);
      return make_y_node(op(cur, val), -1, -1);
    }
    int lc = (yu == -1 ? -1 : y_pool[yu].left);
    int rc = (yu == -1 ? -1 : y_pool[yu].right);
    Index m = midpoint(l, r);
    if (y < m) {
      lc = apply_y(lc, l, m, y, val);
    } else {
      rc = apply_y(rc, m, r, y, val);
    }
    S lv = (lc == -1 ? e() : y_pool[lc].val);
    S rv = (rc == -1 ? e() : y_pool[rc].val);
    return make_y_node(op(lv, rv), lc, rc);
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

  int set_x(int xu, Index l, Index r, Index x, Index y, S val) {
    int lc = (xu == -1 ? -1 : x_pool[xu].left);
    int rc = (xu == -1 ? -1 : x_pool[xu].right);
    int yr = (xu == -1 ? -1 : x_pool[xu].y_root);
    if (is_unit(l, r)) {
      int nyr = set_y(yr, YL, YR, y, val);
      return make_x_node(-1, -1, nyr);
    }
    Index m = midpoint(l, r);
    if (x < m) {
      lc = set_x(lc, l, m, x, y, val);
    } else {
      rc = set_x(rc, m, r, x, y, val);
    }
    S lv = (lc == -1 ? e() : get_y(x_pool[lc].y_root, y));
    S rv = (rc == -1 ? e() : get_y(x_pool[rc].y_root, y));
    int nyr = set_y(yr, YL, YR, y, op(lv, rv));
    return make_x_node(lc, rc, nyr);
  }

  int apply_x(int xu, Index l, Index r, Index x, Index y, S val) {
    int lc = (xu == -1 ? -1 : x_pool[xu].left);
    int rc = (xu == -1 ? -1 : x_pool[xu].right);
    int yr = (xu == -1 ? -1 : x_pool[xu].y_root);
    int nyr = apply_y(yr, YL, YR, y, val);
    if (is_unit(l, r))
      return make_x_node(-1, -1, nyr);
    Index m = midpoint(l, r);
    if (x < m) {
      lc = apply_x(lc, l, m, x, y, val);
    } else {
      rc = apply_x(rc, m, r, x, y, val);
    }
    return make_x_node(lc, rc, nyr);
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
