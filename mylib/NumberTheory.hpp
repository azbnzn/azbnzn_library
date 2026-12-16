#pragma once
#include <algorithm>
#include <cassert>
#include <chrono>
#include <cstdint>
#include <iostream>
#include <limits>
#include <numeric>
#include <random>
#include <utility>
#include <vector>

using namespace std;

// 高速数論ライブラリ (Number Theory Library)
// - Miller-Rabin 素数判定法 (2^64 未満で決定論的に O(log N))
// - Pollard's rho 素因数分解法 (N <= 10^18 を O(N^{1/4}))
// - LinearSieve (osa_k法 / 線形篩による O(log x) 素因数分解テーブル)
// - 中国剰余定理 (Extended CRT)
// - 拡張ユークリッド互除法 (extgcd) / mod逆元 (mod_inv)
// - LinearDiophantine (一次不定方程式 ax + by = c の特解・一般解・範囲解個数)
namespace NumberTheory {

// 2^64 未満の安全な剰余乗算 (a * b) % mod
inline uint64_t mul_mod(uint64_t a, uint64_t b, uint64_t mod) {
  return (uint64_t)((__uint128_t)a * b % mod);
}

// べき乗剰余 (a^b) % mod
inline uint64_t pow_mod(uint64_t a, uint64_t b, uint64_t mod) {
  uint64_t res = 1 % mod;
  a %= mod;
  while (b > 0) {
    if (b & 1)
      res = mul_mod(res, a, mod);
    a = mul_mod(a, a, mod);
    b >>= 1;
  }
  return res;
}

// 拡張ユークリッドの互除法: a*x + b*y = gcd(a, b) を満たす (x, y) を求め gcd(a, b) を返す
inline long long extgcd(long long a, long long b, long long &x, long long &y) {
  if (b == 0) {
    x = 1;
    y = 0;
    return a;
  }
  long long d = extgcd(b, a % b, y, x);
  y -= a / b * x;
  return d;
}

// モジュラ逆元 (gcd(a, mod) == 1 を前提とする)
inline long long mod_inv(long long a, long long mod) {
  assert(mod >= 1);
  a = (a % mod + mod) % mod;
  long long x, y;
  long long g = extgcd(a, mod, x, y);
  assert(g == 1);
  return (x % mod + mod) % mod;
}

// --- Miller-Rabin 素数判定法 (2^64 未満で決定論的に動作) ---
inline bool is_prime(uint64_t n) {
  if (n <= 1)
    return false;
  if (n == 2 || n == 3 || n == 5 || n == 7)
    return true;
  if (n % 2 == 0 || n % 3 == 0 || n % 5 == 0 || n % 7 == 0)
    return false;
  if (n < 121)
    return true; // 11^2

  uint64_t d = n - 1;
  int s = 0;
  while ((d & 1) == 0) {
    d >>= 1;
    s++;
  }

  // 2^64 未満で誤判定のない基数集合
  static const uint64_t bases[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
  for (uint64_t a : bases) {
    if (n <= a)
      break;
    uint64_t x = pow_mod(a, d, n);
    if (x == 1 || x == n - 1)
      continue;
    bool composite = true;
    for (int r = 1; r < s; r++) {
      x = mul_mod(x, x, n);
      if (x == n - 1) {
        composite = false;
        break;
      }
    }
    if (composite)
      return false;
  }
  return true;
}

// --- Pollard's rho 法による高速素因数分解 (O(N^{1/4})) ---
// 巨大整数 n (n <= 10^18) の素因数を昇順ソートして返す (O(n^{1/4}))
inline vector<uint64_t> factorize(uint64_t n) {
  struct Rho {
    static uint64_t gcd_u64(uint64_t a, uint64_t b) {
      while (b) {
        a %= b;
        swap(a, b);
      }
      return a;
    }

    static uint64_t find_factor(uint64_t n) {
      if (n % 2 == 0)
        return 2;
      if (is_prime(n))
        return n;

      static mt19937_64 rng(
          chrono::steady_clock::now().time_since_epoch().count());
      uniform_int_distribution<uint64_t> dist_c(1, n - 1);
      uniform_int_distribution<uint64_t> dist_x(2, n - 1);

      while (true) {
        uint64_t c = dist_c(rng);
        uint64_t x = dist_x(rng);
        uint64_t y = x;
        uint64_t d = 1;

        auto f = [&](uint64_t v) {
          return (uint64_t)(((__uint128_t)mul_mod(v, v, n) + c) % n);
        };

        while (d == 1) {
          x = f(x);
          y = f(f(y));
          d = gcd_u64((x > y ? x - y : y - x), n);
        }
        if (d != n)
          return d;
      }
    }

    static void factorize_rec(uint64_t n, vector<uint64_t> &res) {
      if (n <= 1)
        return;
      if (is_prime(n)) {
        res.push_back(n);
        return;
      }
      uint64_t factor = find_factor(n);
      factorize_rec(factor, res);
      factorize_rec(n / factor, res);
    }
  };

  vector<uint64_t> res;
  Rho::factorize_rec(n, res);
  sort(res.begin(), res.end());
  return res;
}

// 素因数分解を {素数, 指数} のペアで返す
inline vector<pair<uint64_t, int>> factorize_pairs(uint64_t n) {
  auto factors = factorize(n);
  vector<pair<uint64_t, int>> res;
  for (uint64_t p : factors) {
    if (res.empty() || res.back().first != p) {
      res.emplace_back(p, 1);
    } else {
      res.back().second++;
    }
  }
  return res;
}

// 整数 n (n <= 10^18) の全約数を昇順ソートして返す
inline vector<uint64_t> divisors(uint64_t n) {
  if (n == 0)
    return {};
  auto pairs = factorize_pairs(n);
  vector<uint64_t> res = {1};
  for (const auto &[p, exp] : pairs) {
    int sz = res.size();
    uint64_t mult = 1;
    for (int i = 0; i < exp; i++) {
      mult *= p;
      for (int j = 0; j < sz; j++) {
        res.push_back(res[j] * mult);
      }
    }
  }
  sort(res.begin(), res.end());
  return res;
}

// --- LinearSieve (osa_k法 / エラトステネスの線形篩) ---
// N <= 10^7 程度の前計算を行い、クエリ O(log x) で素因数分解するクラス
struct LinearSieve {
private:
  int n;
  vector<int> min_factor;

public:
  vector<int> primes;

  LinearSieve() : n(0) {}
  explicit LinearSieve(int n) : n(n), min_factor(n + 1, 0) {
    for (int i = 2; i <= n; i++) {
      if (min_factor[i] == 0) {
        min_factor[i] = i;
        primes.push_back(i);
      }
      for (int p : primes) {
        if (p > min_factor[i] || (long long)i * p > n)
          break;
        min_factor[i * p] = p;
      }
    }
  }

  bool is_prime(int x) const {
    assert(1 <= x && x <= n);
    return min_factor[x] == x;
  }

  // x の素因数列を昇順で返す (O(log x))
  vector<int> factorize(int x) const {
    assert(1 <= x && x <= n);
    vector<int> res;
    while (x > 1) {
      res.push_back(min_factor[x]);
      x /= min_factor[x];
    }
    return res;
  }

  // {素数, 指数} のペアで返す (O(log x))
  vector<pair<int, int>> factorize_pairs(int x) const {
    auto f = factorize(x);
    vector<pair<int, int>> res;
    for (int p : f) {
      if (res.empty() || res.back().first != p) {
        res.emplace_back(p, 1);
      } else {
        res.back().second++;
      }
    }
    return res;
  }

  // 約数列挙 (昇順ソート済み)
  vector<int> divisors(int x) const {
    assert(1 <= x && x <= n);
    auto pairs = factorize_pairs(x);
    vector<int> res = {1};
    for (const auto &[p, exp] : pairs) {
      int sz = res.size();
      int mult = 1;
      for (int i = 0; i < exp; i++) {
        mult *= p;
        for (int j = 0; j < sz; j++) {
          res.push_back(res[j] * mult);
        }
      }
    }
    sort(res.begin(), res.end());
    return res;
  }
};

// --- 中国剰余定理 (Extended Chinese Remainder Theorem) ---
// 連立合同式 x ≡ r_i (mod m_i) を解く
// 戻り値: {x, lcm(m_i)} (0 <= x < lcm, 解なしの場合は {0, 0})
inline pair<long long, long long> crt(const vector<long long> &r,
                                     const vector<long long> &m) {
  assert(r.size() == m.size());
  int n = r.size();
  long long r0 = 0, m0 = 1;
  for (int i = 0; i < n; i++) {
    assert(m[i] >= 1);
    long long r1 = (r[i] % m[i] + m[i]) % m[i];
    long long m1 = m[i];
    if (m0 < m1) {
      swap(r0, r1);
      swap(m0, m1);
    }
    if (m0 % m1 == 0) {
      if (r0 % m1 != r1)
        return {0, 0};
      continue;
    }
    long long im, ym;
    long long g = extgcd(m0, m1, im, ym);
    long long u1 = m1 / g;
    if ((r1 - r0) % g != 0)
      return {0, 0};
    __int128 diff = ((__int128)r1 - (__int128)r0) / g % u1;
    if (diff < 0)
      diff += u1;
    __int128 im_pos = ((__int128)im % u1 + u1) % u1;
    __int128 x = diff * im_pos % u1;
    __int128 next_m0 = (__int128)m0 * u1;
    assert(next_m0 <= (__int128)numeric_limits<long long>::max());
    __int128 next_r0 = (__int128)r0 + x * (__int128)m0;
    r0 = (long long)(next_r0 % next_m0);
    if (r0 < 0)
      r0 += (long long)next_m0;
    m0 = (long long)next_m0;
  }
  return {r0, m0};
}

// 一次不定方程式 a*x + b*y = c の整数解を扱う構造体
struct LinearDiophantine {
  long long a, b, c;
  long long g;
  long long x0, y0; // 特解
  long long dx, dy; // 一般解のステップ： x = x0 + k*dx, y = y0 - k*dy
  bool has_sol;

  static constexpr long long INF = 2e18; // 後方互換用定数

  LinearDiophantine(long long a, long long b, long long c) : a(a), b(b), c(c) {
    solve();
  }

  // 負の数も正しく扱う切り捨て除算 (floor(n / d))
  long long floor_div(long long n, long long d) const {
    return (long long)floor_div128((__int128)n, (__int128)d);
  }

  // 負の数も正しく扱う切り上げ除算 (ceil(n / d))
  long long ceil_div(long long n, long long d) const {
    return (long long)ceil_div128((__int128)n, (__int128)d);
  }

  // 解を k ステップ平行移動させる
  void shift(long long k) {
    x0 = (long long)((__int128)x0 + (__int128)k * (__int128)dx);
    y0 = (long long)((__int128)y0 - (__int128)k * (__int128)dy);
  }

  // x >= 0 を満たす最小の x に現在の解 (x0, y0) を調整する
  // 解が存在しない、または dx == 0 で不可能な場合は false / x0 >= 0 を返す
  bool minimize_x_non_negative() {
    if (!has_sol)
      return false;
    if (dx == 0)
      return x0 >= 0;
    __int128 dx128 = dx;
    __int128 x128 = x0;
    __int128 y128 = y0;
    __int128 dy128 = dy;
    __int128 step = dx128 < 0 ? -dx128 : dx128;
    __int128 rem = (x128 % step + step) % step;
    __int128 k = (rem - x128) / dx128;
    x0 = (long long)(x128 + k * dx128);
    y0 = (long long)(y128 - k * dy128);
    return true;
  }

  // 指定範囲 x in [minx, maxx], y in [miny, maxy] に存在する解の個数を O(1) で数える
  long long count_solutions(long long minx, long long maxx, long long miny,
                            long long maxy) const {
    if (!has_sol || minx > maxx || miny > maxy)
      return 0;

    if (dx == 0 && dy == 0) {
      // a == 0 && b == 0 の場合
      if (a == 0 && b == 0 && c == 0) {
        __int128 cnt = ((__int128)maxx - (__int128)minx + 1) *
                       ((__int128)maxy - (__int128)miny + 1);
        return (long long)cnt;
      }
      if (x0 >= minx && x0 <= maxx && y0 >= miny && y0 <= maxy)
        return 1;
      return 0;
    }

    bool has_min = false, has_max = false;
    __int128 k_min = 0, k_max = 0;
    auto tighten_min = [&](__int128 v) {
      if (!has_min || v > k_min) {
        k_min = v;
        has_min = true;
      }
    };
    auto tighten_max = [&](__int128 v) {
      if (!has_max || v < k_max) {
        k_max = v;
        has_max = true;
      }
    };

    // x = x0 + k * dx からの制約
    if (dx > 0) {
      tighten_min(ceil_div128((__int128)minx - (__int128)x0, (__int128)dx));
      tighten_max(floor_div128((__int128)maxx - (__int128)x0, (__int128)dx));
    } else if (dx < 0) {
      tighten_min(ceil_div128((__int128)maxx - (__int128)x0, (__int128)dx));
      tighten_max(floor_div128((__int128)minx - (__int128)x0, (__int128)dx));
    } else { // dx == 0 (b == 0)
      if (x0 < minx || x0 > maxx)
        return 0;
    }

    // y = y0 - k * dy からの制約
    if (dy > 0) {
      tighten_min(ceil_div128((__int128)y0 - (__int128)maxy, (__int128)dy));
      tighten_max(floor_div128((__int128)y0 - (__int128)miny, (__int128)dy));
    } else if (dy < 0) {
      tighten_min(ceil_div128((__int128)y0 - (__int128)miny, (__int128)dy));
      tighten_max(floor_div128((__int128)y0 - (__int128)maxy, (__int128)dy));
    } else { // dy == 0 (a == 0)
      if (y0 < miny || y0 > maxy)
        return 0;
    }

    if (k_min > k_max)
      return 0;
    return (long long)(k_max - k_min + 1);
  }

private:
  __int128 floor_div128(__int128 n, __int128 d) const {
    assert(d != 0);
    __int128 res = n / d;
    __int128 rem = n % d;
    if (rem != 0 && ((n < 0) ^ (d < 0))) {
      res--;
    }
    return res;
  }

  __int128 ceil_div128(__int128 n, __int128 d) const {
    assert(d != 0);
    __int128 res = n / d;
    __int128 rem = n % d;
    if (rem != 0 && !((n < 0) ^ (d < 0))) {
      res++;
    }
    return res;
  }

  __int128 extGCD128(__int128 a, __int128 b, __int128 &x, __int128 &y) {
    if (b == 0) {
      x = 1;
      y = 0;
      return a;
    }
    __int128 x1, y1;
    __int128 d = extGCD128(b, a % b, x1, y1);
    x = y1;
    y = x1 - y1 * (a / b);
    return d;
  }

  void solve() {
    if (a == 0 && b == 0) {
      if (c == 0) {
        has_sol = true;
        x0 = 0;
        y0 = 0;
        g = 0;
        dx = 0;
        dy = 0;
      } else {
        has_sol = false;
        x0 = 0;
        y0 = 0;
        g = 0;
        dx = 0;
        dy = 0;
      }
      return;
    }
    __int128 ua = a < 0 ? -(__int128)a : (__int128)a;
    __int128 ub = b < 0 ? -(__int128)b : (__int128)b;
    __int128 x, y;
    __int128 g128 = extGCD128(ua, ub, x, y);
    g = (long long)g128;
    if ((__int128)c % g128 != 0) {
      has_sol = false;
      x0 = 0;
      y0 = 0;
      dx = 0;
      dy = 0;
      return;
    }
    has_sol = true;
    if (a < 0)
      x = -x;
    if (b < 0)
      y = -y;

    __int128 dx128 = (__int128)b / g128;
    __int128 dy128 = (__int128)a / g128;
    __int128 mult = (__int128)c / g128;

    __int128 x_sol = 0, y_sol = 0;
    if (dx128 != 0) {
      __int128 step = dx128 < 0 ? -dx128 : dx128;
      x_sol = ((x % step) * (mult % step)) % step;
      if (x_sol < 0)
        x_sol += step;
      y_sol = ((__int128)c - (__int128)a * x_sol) / (__int128)b;
      constexpr __int128 ll_max = numeric_limits<long long>::max();
      constexpr __int128 ll_min = numeric_limits<long long>::min();
      auto fits_ll = [&](__int128 xv, __int128 yv) {
        return xv >= ll_min && xv <= ll_max && yv >= ll_min && yv <= ll_max;
      };
      if (!fits_ll(x_sol, y_sol)) {
        __int128 x_alt = x_sol - step;
        __int128 y_alt = ((__int128)c - (__int128)a * x_alt) / (__int128)b;
        if (fits_ll(x_alt, y_alt)) {
          x_sol = x_alt;
          y_sol = y_alt;
        } else {
          x_alt = x_sol + step;
          y_alt = ((__int128)c - (__int128)a * x_alt) / (__int128)b;
          if (fits_ll(x_alt, y_alt)) {
            x_sol = x_alt;
            y_sol = y_alt;
          }
        }
      }
    } else {
      x_sol = (__int128)c / (__int128)a;
      y_sol = 0;
    }

    x0 = (long long)x_sol;
    y0 = (long long)y_sol;
    dx = (long long)dx128;
    dy = (long long)dy128;
  }
};

} // namespace NumberTheory
