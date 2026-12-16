#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <vector>

using namespace std;

// 遅延評価動的セグメント木 (Lazy Dynamic Segment Tree)
// 座標が 0 <= p < 10^9 や負値を含む巨大な範囲で、
// オンデマンドにノードを生成しながら区間作用 (Range Update) と区間取得 (Range Query)、
// およびセグ木上の二分探索 (max_right / min_left) を O(log(MAX_COORD)) で処理する。
//
// テンプレート引数:
//   S          : 要素の型
//   op         : S の結合演算
//   e          : S の単位元
//   F          : 作用素の型
//   mapping    : mapping(F f, S s, long long len) -> 区間長 len のノード値 s への作用
//   composition: composition(F f, F g) -> 先に g を適用し、その後に f を適用する合成作用素
//   id         : F の恒等写像
//   init_node  : (省略可) 未生成ノード [l, r) の初期値を返す関数 (Range Add + Range Min 等で 0 初期化したい場合に指定)
template <class S, S (*op)(S, S), S (*e)(), class F,
          S (*mapping)(F, S, long long), F (*composition)(F, F), F (*id)(),
          S (*init_node)(long long, long long) = nullptr>
struct LazyDynamicSegTree {
  using Index = long long;

private:
  struct Node {
    S val;
    F lazy;
    int left, right;
    bool has_lazy;
    Node(S v, F lz)
        : val(v), lazy(lz), left(-1), right(-1), has_lazy(false) {}
  };

  Index L, R;
  vector<Node> pool;
  int root;

public:
  LazyDynamicSegTree(Index max_range = (1LL << 30))
      : LazyDynamicSegTree(0, max_range) {}

  LazyDynamicSegTree(Index l, Index r) : L(l), R(r), root(-1) {
    assert(l <= r);
    clear();
  }

  void clear() {
    pool.clear();
    if (L < R) {
      root = new_node(L, R);
    } else {
      root = -1;
    }
  }

  void reserve(size_t cap) { pool.reserve(cap); }

  // p 番目の要素を x に更新 (O(log(MAX)))
  void set(Index p, S x) {
    assert(L <= p && p < R);
    set(root, L, R, p, x);
  }

  // p 番目の要素を取得 (O(log(MAX)))
  S get(Index p) {
    assert(L <= p && p < R);
    return get(root, L, R, p);
  }

  // p 番目の要素に作用素 f を適用 (O(log(MAX)))
  void apply(Index p, F f) {
    assert(L <= p && p < R);
    apply(root, L, R, p, p + 1, f);
  }

  // 半開区間 [l, r) に作用素 f を適用 (O(log(MAX)))
  void apply(Index l, Index r, F f) {
    if (l >= r)
      return;
    assert(L <= l && r <= R);
    apply(root, L, R, l, r, f);
  }

  // 半開区間 [l, r) の総積を取得 (O(log(MAX)))
  S prod(Index l, Index r) {
    if (l >= r)
      return e();
    assert(L <= l && r <= R);
    return prod(root, L, R, l, r);
  }

  // 全区間 [L, R) の総積を取得 (O(1))
  S all_prod() const { return root == -1 ? e() : pool[root].val; }

  // 二分探索: f(prod(l, r)) = true となる最大の r を求める (O(log(MAX)))
  template <class Pred> Index max_right(Index l, Pred f) {
    assert(L <= l && l <= R);
    assert(f(e()));
    if (l == R)
      return R;
    S current = e();
    return max_right(root, L, R, l, f, current);
  }

  // 二分探索: f(prod(l, r)) = true となる最小の l を求める (O(log(MAX)))
  template <class Pred> Index min_left(Index r, Pred f) {
    assert(L <= r && r <= R);
    assert(f(e()));
    if (r == L)
      return L;
    S current = e();
    return min_left(root, L, R, r, f, current);
  }

  int size() const { return (int)pool.size(); }

private:
  static inline bool is_unit(Index l, Index r) {
    return static_cast<uint64_t>(r) - static_cast<uint64_t>(l) == 1ULL;
  }

  static inline Index midpoint(Index l, Index r) {
    uint64_t diff = static_cast<uint64_t>(r) - static_cast<uint64_t>(l);
    return static_cast<Index>(static_cast<uint64_t>(l) + (diff >> 1));
  }

  static S default_val(Index l, Index r) {
    if constexpr (init_node != nullptr) {
      return init_node(l, r);
    } else {
      (void)l;
      (void)r;
      return e();
    }
  }

  int new_node(Index l, Index r) {
    pool.emplace_back(default_val(l, r), id());
    return (int)pool.size() - 1;
  }

  void all_apply(int u, Index l, Index r, F f) {
    pool[u].val = mapping(f, pool[u].val, r - l);
    if (!is_unit(l, r)) {
      if (pool[u].has_lazy) {
        pool[u].lazy = composition(f, pool[u].lazy);
      } else {
        pool[u].lazy = f;
        pool[u].has_lazy = true;
      }
    }
  }

  void push(int u, Index l, Index r) {
    if (is_unit(l, r))
      return;
    Index m = midpoint(l, r);
    if (pool[u].left == -1) {
      int nxt = new_node(l, m);
      pool[u].left = nxt;
    }
    if (pool[u].right == -1) {
      int nxt = new_node(m, r);
      pool[u].right = nxt;
    }
    if (pool[u].has_lazy) {
      all_apply(pool[u].left, l, m, pool[u].lazy);
      all_apply(pool[u].right, m, r, pool[u].lazy);
      pool[u].lazy = id();
      pool[u].has_lazy = false;
    }
  }

  void update(int u, Index l, Index m, Index r) {
    S lv = (pool[u].left == -1 ? default_val(l, m) : pool[pool[u].left].val);
    S rv = (pool[u].right == -1 ? default_val(m, r) : pool[pool[u].right].val);
    pool[u].val = op(lv, rv);
  }

  void set(int u, Index l, Index r, Index p, S x) {
    if (is_unit(l, r)) {
      pool[u].val = x;
      return;
    }
    push(u, l, r);
    Index m = midpoint(l, r);
    if (p < m) {
      set(pool[u].left, l, m, p, x);
    } else {
      set(pool[u].right, m, r, p, x);
    }
    update(u, l, m, r);
  }

  S get(int u, Index l, Index r, Index p) {
    if (u == -1)
      return default_val(p, p + 1);
    if (is_unit(l, r))
      return pool[u].val;
    if (pool[u].has_lazy)
      push(u, l, r);
    Index m = midpoint(l, r);
    if (p < m)
      return get(pool[u].left, l, m, p);
    else
      return get(pool[u].right, m, r, p);
  }

  void apply(int u, Index l, Index r, Index ql, Index qr, F f) {
    if (qr <= l || r <= ql)
      return;
    if (ql <= l && r <= qr) {
      all_apply(u, l, r, f);
      return;
    }
    push(u, l, r);
    Index m = midpoint(l, r);
    apply(pool[u].left, l, m, ql, qr, f);
    apply(pool[u].right, m, r, ql, qr, f);
    update(u, l, m, r);
  }

  S prod(int u, Index l, Index r, Index ql, Index qr) {
    if (qr <= l || r <= ql)
      return e();
    if (u == -1) {
      return default_val(max(l, ql), min(r, qr));
    }
    if (ql <= l && r <= qr)
      return pool[u].val;
    if (pool[u].has_lazy)
      push(u, l, r);
    Index m = midpoint(l, r);
    return op(prod(pool[u].left, l, m, ql, qr),
              prod(pool[u].right, m, r, ql, qr));
  }

  template <class Pred>
  Index max_right(int u, Index l, Index r, Index ql, Pred f, S &current) {
    if (r <= ql)
      return r;
    if (u == -1) {
      if constexpr (init_node == nullptr) {
        return r;
      } else {
        if (ql <= l) {
          S nxt = op(current, init_node(l, r));
          if (f(nxt)) {
            current = nxt;
            return r;
          }
          if (is_unit(l, r))
            return l;
        }
        Index m = midpoint(l, r);
        Index res = max_right(-1, l, m, ql, f, current);
        if (res < m)
          return res;
        return max_right(-1, m, r, ql, f, current);
      }
    }
    if (ql <= l) {
      S nxt = op(current, pool[u].val);
      if (f(nxt)) {
        current = nxt;
        return r;
      }
      if (is_unit(l, r))
        return l;
    }
    if (pool[u].has_lazy)
      push(u, l, r);
    Index m = midpoint(l, r);
    Index res = max_right(pool[u].left, l, m, ql, f, current);
    if (res < m)
      return res;
    return max_right(pool[u].right, m, r, ql, f, current);
  }

  template <class Pred>
  Index min_left(int u, Index l, Index r, Index qr, Pred f, S &current) {
    if (qr <= l)
      return l;
    if (u == -1) {
      if constexpr (init_node == nullptr) {
        return l;
      } else {
        if (r <= qr) {
          S nxt = op(init_node(l, r), current);
          if (f(nxt)) {
            current = nxt;
            return l;
          }
          if (is_unit(l, r))
            return r;
        }
        Index m = midpoint(l, r);
        Index res = min_left(-1, m, r, qr, f, current);
        if (res > m)
          return res;
        return min_left(-1, l, m, qr, f, current);
      }
    }
    if (r <= qr) {
      S nxt = op(pool[u].val, current);
      if (f(nxt)) {
        current = nxt;
        return l;
      }
      if (is_unit(l, r))
        return r;
    }
    if (pool[u].has_lazy)
      push(u, l, r);
    Index m = midpoint(l, r);
    Index res = min_left(pool[u].right, m, r, qr, f, current);
    if (res > m)
      return res;
    return min_left(pool[u].left, l, m, qr, f, current);
  }
};
