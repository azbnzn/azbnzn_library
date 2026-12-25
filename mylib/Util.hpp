#pragma once
#include <algorithm>
#include <cassert>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <numeric>
#include <string>
#include <tuple>
#include <type_traits>
#include <utility>
#include <vector>

// ============================================================================
// 小粒ユーティリティ集 (Util.hpp)
// ============================================================================
// 1. Cartesian Tree (非再帰・単調スタック O(N))
//    - CartesianTree / cartesian_tree(a, is_min = true) / cartesian_tree_max(a)
// 2. ハッシュ・上位 2 つ管理
//    - SplitMix64 / PairHash / Top2<T, IS_MAX> / Top2WithId<T, Id, IS_MAX>
// 3. グリッド操作 (vector<string> / vector<vector<T>>・長方形・空対応)
//    - rotate90 / rotate90_ccw / rotate180 / flip_h / flip_v / transpose
//    - trim_grid / in_grid
// 4. 整数・オーバーフロー安全演算
//    - floor_div / ceil_div / safe_mod / isqrt / icbrt
//    - sat_add / sat_mul / sat_pow
// 5. 配列・文字列の定番加工
//    - rle / argsort / inv_perm / unique_sorted / count_in_range
// 6. ビット・DP 補助
//    - make_vec / for_submasks / next_combination / to_base / from_base
// ============================================================================

// ----------------------------------------------------------------------------
// 1. Cartesian Tree (タイブレーク: 小さい添字が上 / 非再帰 O(N))
// ----------------------------------------------------------------------------
struct CartesianTree {
  int root = -1;
  std::vector<int> parent;                 // 親 (根は -1)
  std::vector<int> left;                   // 左の子 (なければ -1)
  std::vector<int> right;                  // 右の子 (なければ -1)
  std::vector<std::pair<int, int>> range;  // 部分木が覆う半開区間 [l, r)

  int size() const { return static_cast<int>(parent.size()); }
};

template <class T>
CartesianTree cartesian_tree(const std::vector<T> &a, bool is_min = true) {
  const int n = static_cast<int>(a.size());
  CartesianTree res;
  res.parent.assign(n, -1);
  res.left.assign(n, -1);
  res.right.assign(n, -1);
  res.range.assign(n, {0, n});
  if (n == 0) return res;

  std::vector<int> st;
  st.reserve(static_cast<std::size_t>(n));
  for (int i = 0; i < n; ++i) {
    int last = -1;
    while (!st.empty() &&
           (is_min ? (a[i] < a[st.back()]) : (a[i] > a[st.back()]))) {
      int x = st.back();
      st.pop_back();
      res.range[x].second = i;
      last = x;
    }
    res.range[i].first = st.empty() ? 0 : st.back() + 1;
    if (last != -1) {
      res.left[i] = last;
      res.parent[last] = i;
    }
    if (!st.empty()) {
      res.right[st.back()] = i;
      res.parent[i] = st.back();
    }
    st.push_back(i);
  }
  while (!st.empty()) {
    res.range[st.back()].second = n;
    st.pop_back();
  }
  for (int i = 0; i < n; ++i) {
    if (res.parent[i] == -1) {
      res.root = i;
      break;
    }
  }
  return res;
}

template <class T>
CartesianTree cartesian_tree_max(const std::vector<T> &a) {
  return cartesian_tree(a, false);
}

// ----------------------------------------------------------------------------
// 2. ハッシュ・上位 2 つ管理
// ----------------------------------------------------------------------------
struct SplitMix64 {
private:
  static std::uint64_t fixed_random() {
    static const std::uint64_t r = static_cast<std::uint64_t>(
        std::chrono::steady_clock::now().time_since_epoch().count());
    return r;
  }

  static std::uint64_t splitmix64(std::uint64_t x) {
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
  }

public:
  std::size_t operator()(std::uint64_t x) const {
    return static_cast<std::size_t>(splitmix64(x + fixed_random()));
  }
};

struct PairHash {
private:
  static std::uint64_t mix(std::uint64_t seed, std::uint64_t v) {
    SplitMix64 h;
    std::uint64_t hv = static_cast<std::uint64_t>(h(v));
    return seed ^ (hv + 0x9e3779b97f4a7c15ULL + (seed << 6) + (seed >> 2));
  }

  template <class A, class B>
  static std::uint64_t hash_one(const std::pair<A, B> &p);

  template <class... Ts>
  static std::uint64_t hash_one(const std::tuple<Ts...> &t);

  template <class T>
  static std::uint64_t hash_one(const T &x) {
    SplitMix64 h;
    return static_cast<std::uint64_t>(
        h(static_cast<std::uint64_t>(std::hash<T>{}(x))));
  }

  template <class Tuple, std::size_t... Is>
  static std::uint64_t hash_tuple_impl(const Tuple &t,
                                       std::index_sequence<Is...>) {
    std::uint64_t seed = 0;
    ((seed = mix(seed, hash_one(std::get<Is>(t)))), ...);
    return seed;
  }

public:
  template <class T>
  std::size_t operator()(const T &x) const {
    return static_cast<std::size_t>(hash_one(x));
  }
};

template <class A, class B>
inline std::uint64_t PairHash::hash_one(const std::pair<A, B> &p) {
  std::uint64_t seed = mix(0, hash_one(p.first));
  return mix(seed, hash_one(p.second));
}

template <class... Ts>
inline std::uint64_t PairHash::hash_one(const std::tuple<Ts...> &t) {
  return hash_tuple_impl(t, std::index_sequence_for<Ts...>{});
}

template <class T, bool IS_MAX = true>
struct Top2 {
private:
  static bool better(const T &a, const T &b) {
    return IS_MAX ? (a > b) : (a < b);
  }

public:
  T first{};
  T second{};
  bool has_first = false;
  bool has_second = false;

  void clear() {
    has_first = false;
    has_second = false;
  }

  void push(const T &v) {
    if (!has_first || better(v, first)) {
      if (has_first) {
        second = first;
        has_second = true;
      }
      first = v;
      has_first = true;
    } else if (!has_second || better(v, second)) {
      second = v;
      has_second = true;
    }
  }
};

template <class T, class Id = int, bool IS_MAX = true>
struct Top2WithId {
private:
  static bool better(const T &a, const T &b) {
    return IS_MAX ? (a > b) : (a < b);
  }

public:
  T val1{};
  T val2{};
  Id id1{};
  Id id2{};
  bool has1 = false;
  bool has2 = false;

  void clear() {
    has1 = false;
    has2 = false;
  }

  void push(const T &v, const Id &id) {
    if (has1 && id1 == id) {
      if (better(v, val1)) val1 = v;
      return;
    }
    if (has2 && id2 == id) {
      if (!better(v, val2)) return;
      if (better(v, val1)) {
        val2 = val1;
        id2 = id1;
        val1 = v;
        id1 = id;
      } else {
        val2 = v;
      }
      return;
    }
    if (!has1 || better(v, val1)) {
      if (has1) {
        val2 = val1;
        id2 = id1;
        has2 = true;
      }
      val1 = v;
      id1 = id;
      has1 = true;
    } else if (!has2 || better(v, val2)) {
      val2 = v;
      id2 = id;
      has2 = true;
    }
  }

  bool has_except(const Id &ex) const {
    if (has1 && id1 != ex) return true;
    if (has2 && id2 != ex) return true;
    return false;
  }

  T best_except(const Id &ex) const {
    assert(has_except(ex));
    return (has1 && id1 != ex) ? val1 : val2;
  }
};

// ----------------------------------------------------------------------------
// 3. グリッド操作 (vector<string> / vector<vector<T>>・長方形・空グリッド対応)
// ----------------------------------------------------------------------------
template <class Grid>
Grid rotate90(const Grid &g) {
  if (g.empty() || g[0].empty()) return {};
  const std::size_t h = g.size();
  const std::size_t w = g[0].size();
  using Row = typename Grid::value_type;
  using Elem = typename Row::value_type;
  Grid res(w, Row(h, Elem{}));
  for (std::size_t r = 0; r < h; ++r) {
    for (std::size_t c = 0; c < w; ++c) {
      res[c][h - 1 - r] = g[r][c];
    }
  }
  return res;
}

template <class Grid>
Grid rotate90_ccw(const Grid &g) {
  if (g.empty() || g[0].empty()) return {};
  const std::size_t h = g.size();
  const std::size_t w = g[0].size();
  using Row = typename Grid::value_type;
  using Elem = typename Row::value_type;
  Grid res(w, Row(h, Elem{}));
  for (std::size_t r = 0; r < h; ++r) {
    for (std::size_t c = 0; c < w; ++c) {
      res[w - 1 - c][r] = g[r][c];
    }
  }
  return res;
}

template <class Grid>
Grid rotate180(const Grid &g) {
  if (g.empty() || g[0].empty()) return {};
  Grid res = g;
  std::reverse(res.begin(), res.end());
  for (auto &row : res) std::reverse(row.begin(), row.end());
  return res;
}

template <class Grid>
Grid flip_h(const Grid &g) {
  Grid res = g;
  for (auto &row : res) std::reverse(row.begin(), row.end());
  return res;
}

template <class Grid>
Grid flip_v(const Grid &g) {
  Grid res = g;
  std::reverse(res.begin(), res.end());
  return res;
}

template <class Grid>
Grid transpose(const Grid &g) {
  if (g.empty() || g[0].empty()) return {};
  const std::size_t h = g.size();
  const std::size_t w = g[0].size();
  using Row = typename Grid::value_type;
  using Elem = typename Row::value_type;
  Grid res(w, Row(h, Elem{}));
  for (std::size_t r = 0; r < h; ++r) {
    for (std::size_t c = 0; c < w; ++c) {
      res[c][r] = g[r][c];
    }
  }
  return res;
}

template <class Grid, class Elem>
Grid trim_grid(const Grid &g, const Elem &empty_val) {
  if (g.empty() || g[0].empty()) return {};
  const std::size_t h = g.size();
  const std::size_t w = g[0].size();
  std::size_t rmin = h, rmax = 0, cmin = w, cmax = 0;
  bool found = false;
  for (std::size_t r = 0; r < h; ++r) {
    for (std::size_t c = 0; c < w; ++c) {
      if (g[r][c] != empty_val) {
        if (!found) {
          rmin = rmax = r;
          cmin = cmax = c;
          found = true;
        } else {
          rmin = std::min(rmin, r);
          rmax = std::max(rmax, r);
          cmin = std::min(cmin, c);
          cmax = std::max(cmax, c);
        }
      }
    }
  }
  if (!found) return {};
  Grid res;
  res.reserve(rmax - rmin + 1);
  for (std::size_t r = rmin; r <= rmax; ++r) {
    res.emplace_back(g[r].begin() + static_cast<std::ptrdiff_t>(cmin),
                     g[r].begin() + static_cast<std::ptrdiff_t>(cmax + 1));
  }
  return res;
}

inline bool in_grid(long long r, long long c, long long h, long long w) {
  return 0 <= r && r < h && 0 <= c && c < w;
}

// ----------------------------------------------------------------------------
// 4. 整数・オーバーフロー安全演算
// ----------------------------------------------------------------------------
inline long long floor_div(long long a, long long b) {
  assert(b != 0);
  long long q = a / b;
  long long r = a % b;
  if (r != 0 && ((a < 0) != (b < 0))) --q;
  return q;
}

inline long long ceil_div(long long a, long long b) {
  assert(b != 0);
  long long q = a / b;
  long long r = a % b;
  if (r != 0 && ((a < 0) == (b < 0))) ++q;
  return q;
}

inline long long safe_mod(long long a, long long m) {
  assert(m > 0);
  long long r = a % m;
  if (r < 0) r += m;
  return r;
}

inline long long isqrt(long long n) {
  assert(n >= 0);
  long long x = static_cast<long long>(std::sqrt(static_cast<long double>(n)));
  while (x > 0 && static_cast<__int128_t>(x) * x > n) --x;
  while (static_cast<__int128_t>(x + 1) * (x + 1) <= n) ++x;
  return x;
}

inline long long icbrt(long long n) {
  assert(n >= 0);
  long long x = static_cast<long long>(std::cbrt(static_cast<long double>(n)));
  while (x > 0 && static_cast<__int128_t>(x) * x * x > n) --x;
  while (static_cast<__int128_t>(x + 1) * (x + 1) * (x + 1) <= n) ++x;
  return x;
}

inline long long sat_add(long long a, long long b, long long lim) {
  assert(a >= 0 && b >= 0 && lim >= 0);
  if (a >= lim || b >= lim - a) return lim;
  return a + b;
}

inline long long sat_mul(long long a, long long b, long long lim) {
  assert(a >= 0 && b >= 0 && lim >= 0);
  __int128_t p = static_cast<__int128_t>(a) * static_cast<__int128_t>(b);
  return (p >= lim) ? lim : static_cast<long long>(p);
}

inline long long sat_pow(long long a, long long e, long long lim) {
  assert(a >= 0 && e >= 0 && lim >= 0);
  if (lim == 0) return 0;
  long long res = 1;
  long long base = (a >= lim) ? lim : a;
  while (e > 0) {
    if (e & 1) res = sat_mul(res, base, lim);
    e >>= 1;
    if (e > 0) base = sat_mul(base, base, lim);
  }
  return res;
}

// ----------------------------------------------------------------------------
// 5. 配列・文字列の定番加工
// ----------------------------------------------------------------------------
inline std::vector<std::pair<char, int>> rle(const std::string &s) {
  std::vector<std::pair<char, int>> res;
  for (char c : s) {
    if (res.empty() || res.back().first != c) {
      res.emplace_back(c, 1);
    } else {
      ++res.back().second;
    }
  }
  return res;
}

template <class T>
std::vector<std::pair<T, int>> rle(const std::vector<T> &v) {
  std::vector<std::pair<T, int>> res;
  for (const T &x : v) {
    if (res.empty() || !(res.back().first == x)) {
      res.emplace_back(x, 1);
    } else {
      ++res.back().second;
    }
  }
  return res;
}

template <class T>
std::vector<int> argsort(const std::vector<T> &v, bool descending = false) {
  std::vector<int> ord(v.size());
  std::iota(ord.begin(), ord.end(), 0);
  if (descending) {
    std::stable_sort(ord.begin(), ord.end(),
                     [&](int i, int j) { return v[i] > v[j]; });
  } else {
    std::stable_sort(ord.begin(), ord.end(),
                     [&](int i, int j) { return v[i] < v[j]; });
  }
  return ord;
}

inline std::vector<int> inv_perm(const std::vector<int> &p) {
  const int n = static_cast<int>(p.size());
  std::vector<int> inv(n, -1);
  for (int i = 0; i < n; ++i) {
    assert(0 <= p[i] && p[i] < n);
    assert(inv[p[i]] == -1);
    inv[p[i]] = i;
  }
  return inv;
}

template <class T>
std::vector<T> unique_sorted(std::vector<T> v) {
  std::sort(v.begin(), v.end());
  v.erase(std::unique(v.begin(), v.end()), v.end());
  return v;
}

template <class T>
std::size_t count_in_range(const std::vector<T> &sorted_v, const T &l,
                           const T &r) {
  if (!(l < r)) return 0;
  return static_cast<std::size_t>(
      std::lower_bound(sorted_v.begin(), sorted_v.end(), r) -
      std::lower_bound(sorted_v.begin(), sorted_v.end(), l));
}

// ----------------------------------------------------------------------------
// 6. ビット・DP 補助
// ----------------------------------------------------------------------------
template <class T, class Head, class... Tail>
auto make_vec(const T &init, Head d, Tail... dims) {
  if constexpr (sizeof...(Tail) == 0) {
    return std::vector<T>(static_cast<std::size_t>(d), init);
  } else {
    return std::vector(static_cast<std::size_t>(d), make_vec(init, dims...));
  }
}

template <class F>
void for_submasks(int mask, F &&f, bool include_empty = true) {
  assert(mask >= 0);
  for (int s = mask;; s = (s - 1) & mask) {
    if (s == 0 && !include_empty) break;
    f(s);
    if (s == 0) break;
  }
}

inline unsigned long long next_combination(unsigned long long mask) {
  assert(mask > 0);
  unsigned long long c = mask & (~mask + 1ULL);
  unsigned long long r = mask + c;
  return (((r ^ mask) >> 2) / c) | r;
}

inline std::vector<int> to_base(long long n, int base) {
  assert(n >= 0 && base >= 2);
  if (n == 0) return {0};
  std::vector<int> digits;
  while (n > 0) {
    digits.push_back(static_cast<int>(n % base));
    n /= base;
  }
  std::reverse(digits.begin(), digits.end());
  return digits;
}

inline long long from_base(const std::vector<int> &digits, int base) {
  assert(base >= 2);
  long long res = 0;
  for (int d : digits) {
    res = res * base + d;
  }
  return res;
}
