#pragma once
#include <cassert>
#include <cstdint>
#include <deque>
#include <functional>
#include <limits>
#include <set>
#include <type_traits>

using namespace std;

// ============================================================================
// 単調 Convex Hull Trick (MonotoneCHT / Deque ベース)
// ============================================================================
// 追加する直線の傾きが広義単調（昇順・降順のどちらにも対応）である場合に、
// 直線追加 y = ax + b および任意 x クエリ O(log N) / 単調 x クエリ償却 O(1) を処理する。
//
// テンプレート引数:
//   T     : 座標・傾き・切片の型 (デフォルト: long long)
//   isMin : true で最小値クエリ、false で最大値クエリ
//
// 構築・追加: add(a, b) 償却 O(1) (同一傾き重複は有利な方のみ残す。単調性違反は assert)
// クエリ    : query(x) O(log N) 非破壊 / query_monotone_inc(x), query_monotone_dec(x) 償却 O(1)
template <typename T = long long, bool isMin = true> struct MonotoneCHT {
private:
  struct Line {
    T a, b;
  };

  using Wide = conditional_t<is_integral_v<T>, __int128_t, long double>;

  deque<Line> dq;
  bool has_last_a = false;
  T last_a = 0;
  int slope_dir = 0; // 0: 未定(同傾きのみ), +1: 広義単調増加, -1: 広義単調減少

public:
  int size() const { return (int)dq.size(); }
  bool empty() const { return dq.empty(); }

  void clear() {
    dq.clear();
    has_last_a = false;
    last_a = 0;
    slope_dir = 0;
  }

  // 直線 y = ax + b を追加 (償却 O(1))
  void add(T a, T b) {
    if (has_last_a) {
      if (a > last_a) {
        assert(slope_dir != -1 && "MonotoneCHT: slope monotonicity violated (expected non-increasing)");
        slope_dir = 1;
      } else if (a < last_a) {
        assert(slope_dir != 1 && "MonotoneCHT: slope monotonicity violated (expected non-decreasing)");
        slope_dir = -1;
      }
    }
    has_last_a = true;
    last_a = a;

    Line nl{a, b};
    if (dq.empty()) {
      dq.push_back(nl);
      return;
    }

    if (slope_dir == 0) {
      // これまでの全直線が同じ傾きなので dq.size() == 1
      if (is_better_intercept(b, dq.back().b)) {
        dq.back().b = b;
      }
      return;
    }

    // 正規順序 (x -> -∞ が front、x -> +∞ が back):
    //   isMin == true  なら傾きは左から右へ狭義単調減少 (a1 > a2 > a3)
    //   isMin == false なら傾きは左から右へ狭義単調増加 (a1 < a2 < a3)
    bool push_back_side = (slope_dir == -1) ? isMin : !isMin;

    if (push_back_side) {
      if (a == dq.back().a) {
        if (!is_better_intercept(b, dq.back().b))
          return;
        dq.pop_back();
      }
      while (dq.size() >= 2 &&
             is_bad(dq[dq.size() - 2], dq[dq.size() - 1], nl)) {
        dq.pop_back();
      }
      dq.push_back(nl);
    } else {
      if (a == dq.front().a) {
        if (!is_better_intercept(b, dq.front().b))
          return;
        dq.pop_front();
      }
      while (dq.size() >= 2 && is_bad(nl, dq[0], dq[1])) {
        dq.pop_front();
      }
      dq.push_front(nl);
    }
  }

  // 任意の x に対する最適値を二分探索で返す (非破壊, O(log N))
  T query(T x) const {
    assert(!dq.empty());
    int lo = 0, hi = (int)dq.size() - 1;
    while (lo < hi) {
      int mid = lo + (hi - lo) / 2;
      if (is_better_or_eq(eval_wide(dq[mid + 1], x), eval_wide(dq[mid], x))) {
        lo = mid + 1;
      } else {
        hi = mid;
      }
    }
    return static_cast<T>(eval_wide(dq[lo], x));
  }

  // 広義単調増加するクエリ x に対する最適値を返す (破壊的, 償却 O(1))
  T query_monotone_inc(T x) {
    assert(!dq.empty());
    while (dq.size() >= 2 &&
           is_better_or_eq(eval_wide(dq[1], x), eval_wide(dq[0], x))) {
      dq.pop_front();
    }
    return static_cast<T>(eval_wide(dq.front(), x));
  }

  // 広義単調減少するクエリ x に対する最適値を返す (破壊的, 償却 O(1))
  T query_monotone_dec(T x) {
    assert(!dq.empty());
    while (dq.size() >= 2 &&
           is_better_or_eq(eval_wide(dq[dq.size() - 2], x),
                           eval_wide(dq.back(), x))) {
      dq.pop_back();
    }
    return static_cast<T>(eval_wide(dq.back(), x));
  }

private:
  static Wide eval_wide(const Line &l, T x) {
    return static_cast<Wide>(l.a) * static_cast<Wide>(x) +
           static_cast<Wide>(l.b);
  }

  static bool is_better_intercept(T b_new, T b_old) {
    if constexpr (isMin) {
      return b_new < b_old;
    } else {
      return b_new > b_old;
    }
  }

  static bool is_better_or_eq(Wide v1, Wide v2) {
    if constexpr (isMin) {
      return v1 <= v2;
    } else {
      return v1 >= v2;
    }
  }

  // 正規順序の連続3直線 l1, l2, l3 において l2 が不要か判定
  // isMin == true (a1 > a2 > a3) でも isMin == false (a1 < a2 < a3) でも
  // (a1 - a2) * (a2 - a3) > 0 が成立するため、共通の不等式で交点 x12 >= x23 を判定できる
  static bool is_bad(const Line &l1, const Line &l2, const Line &l3) {
    Wide lhs = (static_cast<Wide>(l2.b) - static_cast<Wide>(l1.b)) *
               (static_cast<Wide>(l2.a) - static_cast<Wide>(l3.a));
    Wide rhs = (static_cast<Wide>(l3.b) - static_cast<Wide>(l2.b)) *
               (static_cast<Wide>(l1.a) - static_cast<Wide>(l2.a));
    return lhs >= rhs;
  }
};

// ============================================================================
// 動的 Convex Hull Trick (DynamicCHT / LineContainer 方式)
// ============================================================================
// 追加する直線の傾き・クエリ x がともに任意順であっても動作する。
// multiset 上で上側包絡線（isMin == true 時は符号反転）を動的に管理する。
//
// テンプレート引数:
//   T     : 座標・傾き・切片の型 (デフォルト: long long)
//   isMin : true で最小値クエリ、false で最大値クエリ
//
// add(a, b) : 直線 y = ax + b を追加 O(log N)
// query(x)  : 任意の x に対する最適値を取得 O(log N)
template <typename T = long long, bool isMin = true> struct DynamicCHT {
private:
  using ValT = conditional_t<is_integral_v<T>, __int128_t, long double>;

  static constexpr ValT inf_p() {
    if constexpr (is_integral_v<T>) {
      return static_cast<ValT>(1) << 120;
    } else {
      return numeric_limits<long double>::infinity();
    }
  }
  static constexpr ValT INF_P = inf_p();

  struct Line {
    ValT a;
    mutable ValT b, p;
    bool operator<(const Line &o) const { return a < o.a; }
    bool operator<(ValT x) const { return p < x; }
  };

  multiset<Line, less<>> lines;

public:
  int size() const { return (int)lines.size(); }
  bool empty() const { return lines.empty(); }
  void clear() { lines.clear(); }

  // 直線 y = ax + b を追加 (O(log N))
  void add(T a, T b) {
    ValT ka = static_cast<ValT>(a);
    ValT kb = static_cast<ValT>(b);
    if constexpr (isMin) {
      ka = -ka;
      kb = -kb;
    }
    auto z = lines.insert({ka, kb, 0});
    auto y = z++;
    auto x = y;
    while (isect(y, z)) {
      z = lines.erase(z);
    }
    if (x != lines.begin() && isect(--x, y)) {
      isect(x, y = lines.erase(y));
    }
    while ((y = x) != lines.begin() && (--x)->p >= y->p) {
      isect(x, lines.erase(y));
    }
    if (lines.size() >= 2 && lines.begin()->p == -INF_P) {
      lines.erase(lines.begin());
    }
  }

  // 任意の x に対する最適値を取得 (O(log N))
  T query(T x) const {
    assert(!lines.empty());
    auto l = *lines.lower_bound(static_cast<ValT>(x));
    ValT res = l.a * static_cast<ValT>(x) + l.b;
    return static_cast<T>(isMin ? -res : res);
  }

private:
  // 負数でも正しく切り捨てる整数除算 floor(num / den)
  static ValT div_floor(ValT num, ValT den) {
    assert(den != 0);
    if constexpr (is_integral_v<T>) {
      return num / den - (((num < 0) != (den < 0)) && (num % den != 0));
    } else {
      return num / den;
    }
  }

  bool isect(typename multiset<Line, less<>>::iterator x,
             typename multiset<Line, less<>>::iterator y) {
    if (y == lines.end()) {
      x->p = INF_P;
      return false;
    }
    if (x->a == y->a) {
      x->p = (x->b > y->b) ? INF_P : -INF_P;
    } else {
      x->p = div_floor(y->b - x->b, x->a - y->a);
    }
    return x->p >= y->p;
  }
};
