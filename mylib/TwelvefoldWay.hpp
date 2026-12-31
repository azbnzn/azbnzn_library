#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <vector>

#include "FPS.hpp"

// ============================================================================
// 写像12相・数え上げ高速計算ライブラリ (TwelvefoldWay / 別名 TW)
// ============================================================================
// atcoder::modint998244353 (Radix-4 NTT) / modint1000000007 / 動的 modint
// (3-mod NTT + Garner) のいずれでもそのまま高速動作します。
//
// 【収録内容】
// ・基礎       : fact / inv_fact / inv / P / C / H / surjection (全射)
// ・第二種 S   : stirling2 (1点 O(k)) / stirling2_row / stirling2_col / table
// ・第一種 s   : taylor_shift / stirling1_row / stirling1_col / table
//                (デフォルト符号なし、signed_stirling = true で符号付き)
// ・ベル数 B   : bell(n, k) (1点 O(min(n,k))) / bell(n) / bell_all / bell_row
// ・分割数 P   : partition_all (O(N log N)) / partition_all_sqrt (O(N√N))
//                partition_col (O(N log N)) / partition_table / bounded_table
// ============================================================================
template <class mint> struct TwelvefoldWay {
private:
  mutable std::vector<mint> fact_{mint(1)};
  mutable std::vector<mint> inv_fact_{mint(1)};

  static std::vector<mint> power_table(int m, long long exp) {
    assert(exp >= 0);
    if (m < 0) return {};
    if (exp == 0) return std::vector<mint>(static_cast<std::size_t>(m + 1), mint(1));
    std::vector<mint> pw(static_cast<std::size_t>(m + 1), mint(0));
    std::vector<int> lp(static_cast<std::size_t>(m + 1), 0);
    std::vector<int> primes;
    primes.reserve(static_cast<std::size_t>(m / 10 + 4));
    if (m >= 1) pw[1] = mint(1);
    const uint64_t uexp = static_cast<uint64_t>(exp);
    for (int i = 2; i <= m; ++i) {
      if (lp[i] == 0) {
        lp[i] = i;
        primes.push_back(i);
        pw[i] = mint(i).pow(uexp);
      }
      for (int p : primes) {
        if (p > lp[i] || 1LL * i * p > m) break;
        lp[i * p] = p;
        pw[i * p] = pw[i] * pw[p];
      }
    }
    return pw;
  }

  FPS<mint> stirling1_doubling(int n) const {
    if (n == 0) return {mint(1)};
    if (n & 1) {
      FPS<mint> f = stirling1_doubling(n - 1);
      FPS<mint> res(static_cast<std::size_t>(n + 1), mint(0));
      mint c(n - 1);
      for (int i = 0; i < n; ++i) {
        res[i] += f[i] * c;
        res[i + 1] += f[i];
      }
      return res;
    }
    int m = n >> 1;
    FPS<mint> f = stirling1_doubling(m);
    FPS<mint> g = taylor_shift(f, mint(m));
    return (f * g).pre(n + 1);
  }

public:
  explicit TwelvefoldWay(int n = 0) {
    if (n > 0) ensure(n);
  }

  // 階乗・階乗逆元テーブルを n まで拡張 (償却 O(1) / 要素)
  void ensure(int n) const {
    if (n < 0) return;
    int old_sz = static_cast<int>(fact_.size());
    if (n < old_sz) return;
    int new_n = (old_sz < (1 << 29)) ? std::max(n, old_sz * 2 - 1) : n;
    fact_.resize(static_cast<std::size_t>(new_n + 1));
    for (int i = old_sz; i <= new_n; ++i) {
      fact_[i] = fact_[i - 1] * mint(i);
    }
    int max_inv = new_n;
    while (max_inv > 0 && fact_[max_inv] == 0) --max_inv;
    inv_fact_.resize(static_cast<std::size_t>(new_n + 1), mint(0));
    if (max_inv >= old_sz) {
      inv_fact_[max_inv] = fact_[max_inv].inv();
      for (int i = max_inv; i > old_sz; --i) {
        inv_fact_[i - 1] = inv_fact_[i] * mint(i);
      }
    }
  }

  mint fact(int n) const {
    if (n < 0) return 0;
    ensure(n);
    return fact_[n];
  }

  mint inv_fact(int n) const {
    if (n < 0) return 0;
    ensure(n);
    return inv_fact_[n];
  }

  mint inv(int n) const {
    assert(n > 0);
    ensure(n);
    return inv_fact_[n] * fact_[n - 1];
  }

  // 順列 nPr
  mint P(int n, int r) const {
    if (n < 0 || r < 0 || n < r) return 0;
    ensure(n);
    return fact_[n] * inv_fact_[n - r];
  }

  // 組合せ nCr
  mint C(int n, int r) const {
    if (n < 0 || r < 0 || n < r) return 0;
    ensure(n);
    return fact_[n] * inv_fact_[r] * inv_fact_[n - r];
  }

  // 重複組合せ nHr = C(n + r - 1, r)
  mint H(int n, int r) const {
    if (n < 0 || r < 0) return 0;
    if (n == 0 && r == 0) return 1;
    if (n == 0) return 0;
    long long s = static_cast<long long>(n) + r - 1;
    return C(static_cast<int>(s), r);
  }

  // 全射数 (玉区別・箱区別・各箱1個以上) = k! * S(n, k)  [O(k)]
  mint surjection(long long n, int k) const {
    if (n < 0 || k < 0 || k > n) return 0;
    if (k == 0) return (n == 0) ? mint(1) : mint(0);
    ensure(k);
    auto pw = power_table(k, n);
    mint ans = 0;
    for (int i = 0; i <= k; ++i) {
      mint term = C(k, i) * pw[i];
      if ((k - i) & 1) ans -= term;
      else ans += term;
    }
    return ans;
  }

  // --------------------------------------------------------------------------
  // 第二種スターリング数 S(n, k)
  // --------------------------------------------------------------------------
  // 1点計算 (線形篩 O(k), n <= 10^18 対応)
  mint stirling2(long long n, int k) const {
    if (n < 0 || k < 0 || k > n) return 0;
    if (k == 0) return (n == 0) ? mint(1) : mint(0);
    ensure(k);
    return surjection(n, k) * inv_fact_[k];
  }

  // 行列挙: S(n, 0..n)  [O(n log n)]
  std::vector<mint> stirling2_row(int n) const {
    if (n < 0) return {};
    if (n == 0) return {mint(1)};
    ensure(n);
    auto pw = power_table(n, n);
    FPS<mint> f(static_cast<std::size_t>(n + 1));
    FPS<mint> g(static_cast<std::size_t>(n + 1));
    for (int i = 0; i <= n; ++i) {
      f[i] = pw[i] * inv_fact_[i];
      g[i] = (i & 1) ? -inv_fact_[i] : inv_fact_[i];
    }
    FPS<mint> h = (f * g).pre(n + 1);
    return std::vector<mint>(h.begin(), h.end());
  }

  // 列列挙: S(0..max_n, k)  [O(max_n log max_n)]
  std::vector<mint> stirling2_col(int k, int max_n) const {
    if (max_n < 0) return {};
    std::vector<mint> res(static_cast<std::size_t>(max_n + 1), mint(0));
    if (k < 0 || k > max_n) return res;
    if (k == 0) {
      res[0] = 1;
      return res;
    }
    ensure(max_n);
    int m = max_n - k + 1;
    FPS<mint> a(static_cast<std::size_t>(m));
    for (int i = 0; i < m; ++i) a[i] = inv_fact_[i + 1];
    FPS<mint> b = a.pow(k, m);
    for (int i = 0; i < m; ++i) {
      res[i + k] = b[i] * fact_[i + k] * inv_fact_[k];
    }
    return res;
  }

  // 漸化式テーブル: S(0..max_n, 0..max_k)  [O(max_n * max_k)]
  std::vector<std::vector<mint>> stirling2_table(int max_n, int max_k) const {
    if (max_n < 0 || max_k < 0) return {};
    std::vector<std::vector<mint>> dp(
        static_cast<std::size_t>(max_n + 1),
        std::vector<mint>(static_cast<std::size_t>(max_k + 1), mint(0)));
    dp[0][0] = 1;
    for (int n = 1; n <= max_n; ++n) {
      int lim = std::min(n, max_k);
      for (int k = 1; k <= lim; ++k) {
        dp[n][k] = dp[n - 1][k - 1] + dp[n - 1][k] * mint(k);
      }
    }
    return dp;
  }

  // --------------------------------------------------------------------------
  // 第一種スターリング数 s(n, k)  (既定: 符号なし, signed_stirling=true で符号付き)
  // --------------------------------------------------------------------------
  // 平行移動 f(x + c)  [O(N log N)]
  FPS<mint> taylor_shift(const FPS<mint> &f, mint c) const {
    int n = static_cast<int>(f.size());
    if (n == 0) return {};
    if (c == 0) return f;
    ensure(n);
    FPS<mint> a(static_cast<std::size_t>(n));
    FPS<mint> b(static_cast<std::size_t>(n));
    mint cp = 1;
    for (int i = 0; i < n; ++i) {
      a[i] = f[i] * fact_[i];
      b[n - 1 - i] = cp * inv_fact_[i];
      cp *= c;
    }
    FPS<mint> prod = a * b;
    FPS<mint> res(static_cast<std::size_t>(n));
    for (int k = 0; k < n; ++k) {
      res[k] = prod[n - 1 + k] * inv_fact_[k];
    }
    return res;
  }

  // 行列挙: s(n, 0..n)  [O(n log n)]
  std::vector<mint> stirling1_row(int n, bool signed_stirling = false) const {
    if (n < 0) return {};
    FPS<mint> f = stirling1_doubling(n);
    std::vector<mint> res(f.begin(), f.end());
    if (signed_stirling) {
      for (int k = 0; k <= n; ++k) {
        if ((n - k) & 1) res[k] = -res[k];
      }
    }
    return res;
  }

  // 列列挙: s(0..max_n, k)  [O(max_n log max_n)]
  std::vector<mint> stirling1_col(int k, int max_n,
                                  bool signed_stirling = false) const {
    if (max_n < 0) return {};
    std::vector<mint> res(static_cast<std::size_t>(max_n + 1), mint(0));
    if (k < 0 || k > max_n) return res;
    if (k == 0) {
      res[0] = 1;
      return res;
    }
    ensure(max_n);
    int m = max_n - k + 1;
    FPS<mint> a(static_cast<std::size_t>(m));
    for (int i = 0; i < m; ++i) a[i] = inv(i + 1);
    FPS<mint> b = a.pow(k, m);
    for (int i = 0; i < m; ++i) {
      int n = i + k;
      mint val = b[i] * fact_[n] * inv_fact_[k];
      if (signed_stirling && ((n - k) & 1)) val = -val;
      res[n] = val;
    }
    return res;
  }

  // 漸化式テーブル: s(0..max_n, 0..max_k)  [O(max_n * max_k)]
  std::vector<std::vector<mint>> stirling1_table(
      int max_n, int max_k, bool signed_stirling = false) const {
    if (max_n < 0 || max_k < 0) return {};
    std::vector<std::vector<mint>> dp(
        static_cast<std::size_t>(max_n + 1),
        std::vector<mint>(static_cast<std::size_t>(max_k + 1), mint(0)));
    dp[0][0] = 1;
    for (int n = 1; n <= max_n; ++n) {
      int lim = std::min(n, max_k);
      for (int k = 1; k <= lim; ++k) {
        dp[n][k] = dp[n - 1][k - 1] + dp[n - 1][k] * mint(n - 1);
      }
    }
    if (signed_stirling) {
      for (int n = 0; n <= max_n; ++n) {
        for (int k = 0; k <= std::min(n, max_k); ++k) {
          if ((n - k) & 1) dp[n][k] = -dp[n][k];
        }
      }
    }
    return dp;
  }

  // --------------------------------------------------------------------------
  // ベル数 B(n, k) / B(n) = B(n, n)
  // --------------------------------------------------------------------------
  // 1点計算 (線形篩 O(min(n, k)), n <= 10^18 対応)
  mint bell(long long n, int k) const {
    if (n < 0 || k < 0) return 0;
    if (n == 0) return 1;
    if (k == 0) return 0;
    int m = (k > n) ? static_cast<int>(n) : k;
    ensure(m);
    auto pw = power_table(m, n);
    std::vector<mint> pref(static_cast<std::size_t>(m + 1), mint(0));
    pref[0] = inv_fact_[0];
    for (int j = 1; j <= m; ++j) {
      pref[j] = pref[j - 1] + ((j & 1) ? -inv_fact_[j] : inv_fact_[j]);
    }
    mint ans = 0;
    for (int i = 0; i <= m; ++i) {
      ans += pw[i] * inv_fact_[i] * pref[m - i];
    }
    return ans;
  }

  // B(n) = B(n, n) 1点計算  [O(n)]
  mint bell(int n) const { return bell(static_cast<long long>(n), n); }

  // 列挙: B(0..max_n)  [O(max_n log max_n), EGF exp(e^x - 1)]
  std::vector<mint> bell_all(int max_n) const {
    if (max_n < 0) return {};
    if (max_n == 0) return {mint(1)};
    ensure(max_n);
    FPS<mint> f(static_cast<std::size_t>(max_n + 1), mint(0));
    for (int i = 1; i <= max_n; ++i) f[i] = inv_fact_[i];
    FPS<mint> g = f.exp(max_n + 1);
    std::vector<mint> res(static_cast<std::size_t>(max_n + 1));
    for (int i = 0; i <= max_n; ++i) res[i] = g[i] * fact_[i];
    return res;
  }

  // 行列挙: B(n, 0..n)  [O(n log n)]
  std::vector<mint> bell_row(int n) const {
    if (n < 0) return {};
    auto res = stirling2_row(n);
    for (int i = 1; i <= n; ++i) res[i] += res[i - 1];
    return res;
  }

  // --------------------------------------------------------------------------
  // 分割数 P(n) / P(n, k)
  // --------------------------------------------------------------------------
  // 列挙: P(0..max_n)  [O(max_n log max_n), オイラー五角数定理 + FPS::inv]
  std::vector<mint> partition_all(int max_n) const {
    if (max_n < 0) return {};
    if (max_n == 0) return {mint(1)};
    FPS<mint> denom(static_cast<std::size_t>(max_n + 1), mint(0));
    denom[0] = 1;
    for (long long j = 1;; ++j) {
      long long p1 = j * (3 * j - 1) / 2;
      long long p2 = j * (3 * j + 1) / 2;
      if (p1 > max_n) break;
      mint s = (j & 1) ? mint(-1) : mint(1);
      denom[p1] += s;
      if (p2 <= max_n) denom[p2] += s;
    }
    FPS<mint> p = denom.inv(max_n + 1);
    return std::vector<mint>(p.begin(), p.end());
  }

  // 列挙: P(0..max_n)  [O(max_n sqrt(max_n)), 任意環・合成数 mod 対応]
  std::vector<mint> partition_all_sqrt(int max_n) const {
    if (max_n < 0) return {};
    std::vector<mint> p(static_cast<std::size_t>(max_n + 1), mint(0));
    p[0] = 1;
    for (int i = 1; i <= max_n; ++i) {
      for (long long j = 1;; ++j) {
        long long p1 = j * (3 * j - 1) / 2;
        long long p2 = j * (3 * j + 1) / 2;
        if (p1 > i) break;
        if (j & 1) {
          p[i] += p[i - p1];
          if (p2 <= i) p[i] += p[i - p2];
        } else {
          p[i] -= p[i - p1];
          if (p2 <= i) p[i] -= p[i - p2];
        }
      }
    }
    return p;
  }

  // 列列挙: P(0..max_n, k)  [O(max_n log max_n), log + exp]
  std::vector<mint> partition_col(int k, int max_n) const {
    if (max_n < 0) return {};
    std::vector<mint> res(static_cast<std::size_t>(max_n + 1), mint(0));
    if (k < 0) return res;
    if (k == 0) {
      res[0] = 1;
      return res;
    }
    int kk = std::min(k, max_n);
    ensure(max_n);
    FPS<mint> f(static_cast<std::size_t>(max_n + 1), mint(0));
    for (int j = 1; j <= kk; ++j) {
      for (int t = 1; 1LL * j * t <= max_n; ++t) {
        f[j * t] += inv(t);
      }
    }
    FPS<mint> g = f.exp(max_n + 1);
    return std::vector<mint>(g.begin(), g.end());
  }

  // 漸化式テーブル: P(0..max_n, 0..max_k)  [O(max_n * max_k)]
  std::vector<std::vector<mint>> partition_table(int max_n, int max_k) const {
    if (max_n < 0 || max_k < 0) return {};
    std::vector<std::vector<mint>> dp(
        static_cast<std::size_t>(max_n + 1),
        std::vector<mint>(static_cast<std::size_t>(max_k + 1), mint(0)));
    for (int k = 0; k <= max_k; ++k) dp[0][k] = 1;
    for (int n = 1; n <= max_n; ++n) {
      for (int k = 1; k <= max_k; ++k) {
        dp[n][k] = dp[n][k - 1] + (n >= k ? dp[n - k][k] : mint(0));
      }
    }
    return dp;
  }

  // 上限付き分割数テーブル: n を k 個の 0 以上 max_val 以下の整数和に分ける方法
  // P'(n, k) = P'(n, k-1) + P'(n-k, k) - P'(n-k-max_val, k-1)  [O(max_n * max_k)]
  std::vector<std::vector<mint>> partition_bounded_table(int max_n, int max_k,
                                                         int max_val) const {
    if (max_n < 0 || max_k < 0 || max_val < 0) return {};
    std::vector<std::vector<mint>> dp(
        static_cast<std::size_t>(max_n + 1),
        std::vector<mint>(static_cast<std::size_t>(max_k + 1), mint(0)));
    for (int k = 0; k <= max_k; ++k) dp[0][k] = 1;
    for (int n = 1; n <= max_n; ++n) {
      for (int k = 1; k <= max_k; ++k) {
        dp[n][k] = dp[n][k - 1];
        if (n >= k) dp[n][k] += dp[n - k][k];
        long long sub = static_cast<long long>(n) - k - max_val;
        if (sub >= 0) dp[n][k] -= dp[static_cast<int>(sub)][k - 1];
      }
    }
    return dp;
  }
};

template <class mint> using TW = TwelvefoldWay<mint>;
