#pragma once
#include <algorithm>
#include <cassert>
#include <vector>

using namespace std;

// 完全永続遅延セグメント木 (Fully Persistent Lazy Segment Tree - ACL lazy_segtree 互換)
// Copy-on-Push 方式により、任意の過去バージョンに対して区間作用・1点更新・区間コピーを行い
// 新しい根ノードのインデックス (version) を O(log N) で返す。
// get / prod / max_right / min_left の参照系クエリは一切ノードを生成しない (const, 空間 O(1))。
//
// テンプレート引数:
//   S          : 要素の型
//   op         : 2つの S を結合する演算
//   e          : 単位元を返す関数
//   F          : 作用素の型
//   mapping    : mapping(F f, S s)
//   composition: composition(F f, F g) (先に g を適用し、その後に f を適用)
//   id         : 恒等写像を返す関数
template <class S, S (*op)(S, S), S (*e)(), class F, S (*mapping)(F, S),
          F (*composition)(F, F), F (*id)()>
struct LazyPersistentSegTree {
private:
  struct Node {
    S val;
    F lazy;
    int left, right;
    bool has_lazy;
    Node(S v, F lz, int l, int r, bool hl)
        : val(v), lazy(lz), left(l), right(r), has_lazy(hl) {}
  };

  int n;
  vector<Node> pool;

public:
  LazyPersistentSegTree() : n(0) {}
  explicit LazyPersistentSegTree(int n) : n(n) { assert(n >= 0); }

  void reserve(size_t cap) { pool.reserve(cap); }
  void clear() {
    n = 0;
    pool.clear();
  }

  int size() const { return n; }
  int node_count() const { return (int)pool.size(); }

  // 初期配列 v から初期バージョン (根ノードID) を O(N) で構築
  int build(const vector<S> &v) {
    n = (int)v.size();
    if (n == 0)
      return -1;
    return build_rec(0, n, v);
  }

  // 空 (すべて e()) の初期バージョン (根ノードID) を作成 (O(N))
  int build_empty(int size) {
    assert(size >= 0);
    n = size;
    if (n == 0)
      return -1;
    return build_empty_rec(0, n);
  }

  // version root をベースに A[p] = x とした新しい根IDを返す (O(log N))
  int set(int root, int p, S x) {
    assert(0 <= p && p < n);
    assert(root != -1);
    return set_rec(root, 0, n, p, x);
  }

  // version root をベースに A[p] = mapping(f, A[p]) とした新しい根IDを返す (O(log N))
  int apply(int root, int p, F f) {
    assert(0 <= p && p < n);
    return apply(root, p, p + 1, f);
  }

  // version root をベースに区間 [l, r) に作用素 f を適用した新しい根IDを返す (O(log N))
  int apply(int root, int l, int r, F f) {
    assert(0 <= l && l <= r && r <= n);
    if (l == r)
      return root;
    assert(root != -1);
    return apply_rec(root, 0, n, l, r, f);
  }

  // version dst_root の区間 [l, r) を src_root の同じ区間で上書きした新しい根IDを返す (O(log N))
  int copy_range(int dst_root, int src_root, int l, int r) {
    assert(0 <= l && l <= r && r <= n);
    if (l == r)
      return dst_root;
    assert(dst_root != -1 && src_root != -1);
    return copy_rec(dst_root, src_root, 0, n, l, r);
  }

  // version root における A[p] を取得 (ノード生成なし, O(log N))
  S get(int root, int p) const {
    assert(0 <= p && p < n);
    assert(root != -1);
    int u = root;
    int l = 0, r = n;
    bool has_acc = false;
    F acc = id();
    while (r - l > 1) {
      if (pool[u].has_lazy) {
        acc = has_acc ? composition(acc, pool[u].lazy) : pool[u].lazy;
        has_acc = true;
      }
      int m = l + (r - l) / 2;
      if (p < m) {
        u = pool[u].left;
        r = m;
      } else {
        u = pool[u].right;
        l = m;
      }
    }
    return has_acc ? mapping(acc, pool[u].val) : pool[u].val;
  }

  // version root における半開区間 [l, r) の総積を取得 (ノード生成なし, O(log N))
  S prod(int root, int l, int r) const {
    assert(0 <= l && l <= r && r <= n);
    if (l == r)
      return e();
    assert(root != -1);
    return prod_rec(root, 0, n, l, r, false, id());
  }

  // version root の全区間の総積を取得 (O(1))
  S all_prod(int root) const {
    if (n == 0 || root == -1)
      return e();
    return pool[root].val;
  }

  // version root 上での二分探索: f(prod(root, l, r)) = true となる最大の r (O(log N))
  template <class Pred> int max_right(int root, int l, Pred f) const {
    assert(0 <= l && l <= n);
    assert(f(e()));
    if (l == n)
      return n;
    assert(root != -1);
    S current = e();
    return max_right_rec(root, 0, n, l, f, current, false, id());
  }

  // version root 上での二分探索: f(prod(root, l, r)) = true となる最小の l (O(log N))
  template <class Pred> int min_left(int root, int r, Pred f) const {
    assert(0 <= r && r <= n);
    assert(f(e()));
    if (r == 0)
      return 0;
    assert(root != -1);
    S current = e();
    return min_left_rec(root, 0, n, r, f, current, false, id());
  }

private:
  int make_leaf(S val) {
    pool.emplace_back(val, id(), -1, -1, false);
    return (int)pool.size() - 1;
  }

  int make_node(int lc, int rc) {
    S val = op(pool[lc].val, pool[rc].val);
    pool.emplace_back(val, id(), lc, rc, false);
    return (int)pool.size() - 1;
  }

  int build_rec(int l, int r, const vector<S> &v) {
    if (r - l == 1)
      return make_leaf(v[l]);
    int m = l + (r - l) / 2;
    int lc = build_rec(l, m, v);
    int rc = build_rec(m, r, v);
    return make_node(lc, rc);
  }

  int build_empty_rec(int l, int r) {
    if (r - l == 1)
      return make_leaf(e());
    int m = l + (r - l) / 2;
    int lc = build_empty_rec(l, m);
    int rc = build_empty_rec(m, r);
    return make_node(lc, rc);
  }

  int clone_apply(int u, F f) {
    Node nd = pool[u]; // pool 拡張前に値コピー
    nd.val = mapping(f, nd.val);
    if (nd.left != -1) {
      nd.lazy = nd.has_lazy ? composition(f, nd.lazy) : f;
      nd.has_lazy = true;
    }
    pool.push_back(nd);
    return (int)pool.size() - 1;
  }

  pair<int, int> clone_push(int u) {
    int lc = pool[u].left;
    int rc = pool[u].right;
    bool hl = pool[u].has_lazy;
    if (!hl)
      return {lc, rc};
    F lz = pool[u].lazy;
    int nlc = clone_apply(lc, lz);
    int nrc = clone_apply(rc, lz);
    return {nlc, nrc};
  }

  int set_rec(int u, int l, int r, int p, S x) {
    if (r - l == 1)
      return make_leaf(x);
    auto [lc, rc] = clone_push(u);
    int m = l + (r - l) / 2;
    if (p < m) {
      lc = set_rec(lc, l, m, p, x);
    } else {
      rc = set_rec(rc, m, r, p, x);
    }
    return make_node(lc, rc);
  }

  int apply_rec(int u, int l, int r, int ql, int qr, F f) {
    if (qr <= l || r <= ql)
      return u;
    if (ql <= l && r <= qr)
      return clone_apply(u, f);
    auto [lc, rc] = clone_push(u);
    int m = l + (r - l) / 2;
    int nlc = apply_rec(lc, l, m, ql, qr, f);
    int nrc = apply_rec(rc, m, r, ql, qr, f);
    return make_node(nlc, nrc);
  }

  int copy_rec(int du, int su, int l, int r, int ql, int qr) {
    if (qr <= l || r <= ql)
      return du;
    if (ql <= l && r <= qr)
      return su;
    auto [dlc, drc] = clone_push(du);
    auto [slc, src] = clone_push(su);
    int m = l + (r - l) / 2;
    int nlc = copy_rec(dlc, slc, l, m, ql, qr);
    int nrc = copy_rec(drc, src, m, r, ql, qr);
    return make_node(nlc, nrc);
  }

  void combine_acc(int u, bool has_acc, const F &acc, bool &out_has,
                   F &out_acc) const {
    if (!pool[u].has_lazy) {
      out_has = has_acc;
      out_acc = acc;
    } else if (!has_acc) {
      out_has = true;
      out_acc = pool[u].lazy;
    } else {
      out_has = true;
      out_acc = composition(acc, pool[u].lazy);
    }
  }

  S prod_rec(int u, int l, int r, int ql, int qr, bool has_acc, F acc) const {
    if (qr <= l || r <= ql)
      return e();
    if (ql <= l && r <= qr)
      return has_acc ? mapping(acc, pool[u].val) : pool[u].val;
    bool nhas = false;
    F nacc = id();
    combine_acc(u, has_acc, acc, nhas, nacc);
    int m = l + (r - l) / 2;
    return op(prod_rec(pool[u].left, l, m, ql, qr, nhas, nacc),
              prod_rec(pool[u].right, m, r, ql, qr, nhas, nacc));
  }

  template <class Pred>
  int max_right_rec(int u, int l, int r, int ql, Pred f, S &current,
                    bool has_acc, F acc) const {
    if (r <= ql)
      return r;
    if (ql <= l) {
      S v = has_acc ? mapping(acc, pool[u].val) : pool[u].val;
      S nxt = op(current, v);
      if (f(nxt)) {
        current = nxt;
        return r;
      }
      if (r - l == 1)
        return l;
    }
    bool nhas = false;
    F nacc = id();
    combine_acc(u, has_acc, acc, nhas, nacc);
    int m = l + (r - l) / 2;
    int res = max_right_rec(pool[u].left, l, m, ql, f, current, nhas, nacc);
    if (res < m)
      return res;
    return max_right_rec(pool[u].right, m, r, ql, f, current, nhas, nacc);
  }

  template <class Pred>
  int min_left_rec(int u, int l, int r, int qr, Pred f, S &current,
                   bool has_acc, F acc) const {
    if (qr <= l)
      return l;
    if (r <= qr) {
      S v = has_acc ? mapping(acc, pool[u].val) : pool[u].val;
      S nxt = op(v, current);
      if (f(nxt)) {
        current = nxt;
        return l;
      }
      if (r - l == 1)
        return r;
    }
    bool nhas = false;
    F nacc = id();
    combine_acc(u, has_acc, acc, nhas, nacc);
    int m = l + (r - l) / 2;
    int res = min_left_rec(pool[u].right, m, r, qr, f, current, nhas, nacc);
    if (res > m)
      return res;
    return min_left_rec(pool[u].left, l, m, qr, f, current, nhas, nacc);
  }
};
