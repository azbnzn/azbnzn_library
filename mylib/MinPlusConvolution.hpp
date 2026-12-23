#pragma once
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <functional>
#include <queue>
#include <type_traits>
#include <utility>
#include <vector>

// ============================================================================
// Convex (min, +) Convolution (MinPlusConvolution)
// ============================================================================
// - convex_convex(a, b)      : 凸 × 凸 -> O(N + M) (Minkowski sum)
// - convex_arbitrary(a, b)   : 凸 × 任意 -> O(N + M) (SMAWK)
// - arbitrary_convex(a, b)   : 任意 × 凸 -> O(N + M) (SMAWK)
// - convolve_all(seqs)       : 複数の凸数列を一括畳み込み -> O((sum |a_i|) log K)
//
// ※「凸」は下に凸、すなわち隣接差分が広義単調増加:
//     a[i + 1] - a[i] <= a[i + 2] - a[i + 1]
// ※ 整数型 (<= 64bit) の差分・比較演算は __int128_t でオーバーフローを防止。
// ============================================================================

struct MinPlusConvolution {
private:
  template <class T>
  using CalcT = std::conditional_t<std::is_integral_v<T> && sizeof(T) <= 8, __int128_t, T>;

  template <class T> static bool diff_leq(T a0, T a1, T b0, T b1) {
    return static_cast<CalcT<T>>(a1) - static_cast<CalcT<T>>(a0) <=
           static_cast<CalcT<T>>(b1) - static_cast<CalcT<T>>(b0);
  }

  // Returns winning column value in cols for each row in rows.
  // Precondition: rows and cols are strictly increasing, and the implicit matrix is totally monotone.
  template <class Select>
  static std::vector<int> smawk_rec(const std::vector<int> &rows,
                                    const std::vector<int> &cols,
                                    const Select &select) {
    const int m = static_cast<int>(rows.size());
    if (m == 0) return {};

    // Reduce columns so that |st| <= |rows|.
    std::vector<int> st;
    st.reserve(static_cast<std::size_t>(m));
    for (int c : cols) {
      while (!st.empty() && select(rows[st.size() - 1], st.back(), c)) {
        st.pop_back();
      }
      if (static_cast<int>(st.size()) < m) {
        st.push_back(c);
      }
    }

    // Recurse on odd-indexed rows.
    std::vector<int> odd_rows;
    odd_rows.reserve(static_cast<std::size_t>(m / 2));
    for (int i = 1; i < m; i += 2) {
      odd_rows.push_back(rows[i]);
    }
    std::vector<int> odd_ans = smawk_rec(odd_rows, st, select);

    std::vector<int> ans(static_cast<std::size_t>(m));
    for (int i = 1; i < m; i += 2) {
      ans[i] = odd_ans[i / 2];
    }

    // Interpolate even-indexed rows via monotone sweep over st.
    int l = 0;
    const int st_sz = static_cast<int>(st.size());
    for (int i = 0; i < m; i += 2) {
      const int r_val = (i + 1 < m) ? odd_ans[i / 2] : st.back();
      int best = st[l];
      while (l + 1 < st_sz && st[l] < r_val) {
        ++l;
        if (select(rows[i], best, st[l])) {
          best = st[l];
        }
      }
      ans[i] = best;
    }

    return ans;
  }

public:
  // Convex (min, +) convolution of two convex sequences a and b in O(|a| + |b|).
  // c[k] = min_{i + j = k} (a[i] + b[j]), length = |a| + |b| - 1.
  template <class T>
  static std::vector<T> convex_convex(const std::vector<T> &a,
                                      const std::vector<T> &b) {
    if (a.empty() || b.empty()) return {};
    const std::size_t n = a.size();
    const std::size_t m = b.size();
    std::vector<T> c(n + m - 1);
    std::size_t i = 0, j = 0;
    c[0] = a[0] + b[0];
    while (i + 1 < n || j + 1 < m) {
      if (j + 1 == m ||
          (i + 1 < n && diff_leq(a[i], a[i + 1], b[j], b[j + 1]))) {
        ++i;
      } else {
        ++j;
      }
      c[i + j] = a[i] + b[j];
    }
    return c;
  }

  // (min, +) convolution of a convex sequence convex_a and an arbitrary sequence arbitrary_b
  // in O(|convex_a| + |arbitrary_b|) using the SMAWK algorithm.
  // c[k] = min_{i + j = k} (convex_a[i] + arbitrary_b[j]), length = |convex_a| + |arbitrary_b| - 1.
  template <class T>
  static std::vector<T> convex_arbitrary(const std::vector<T> &convex_a,
                                         const std::vector<T> &arbitrary_b) {
    if (convex_a.empty() || arbitrary_b.empty()) return {};
    const int n = static_cast<int>(convex_a.size());
    const int m = static_cast<int>(arbitrary_b.size());
    const int len = n + m - 1;

    if (n == 1) {
      std::vector<T> res(static_cast<std::size_t>(m));
      for (int j = 0; j < m; ++j) res[j] = convex_a[0] + arbitrary_b[j];
      return res;
    }
    if (m == 1) {
      std::vector<T> res(static_cast<std::size_t>(n));
      for (int i = 0; i < n; ++i) res[i] = convex_a[i] + arbitrary_b[0];
      return res;
    }

    std::vector<int> rows(static_cast<std::size_t>(len));
    std::vector<int> cols(static_cast<std::size_t>(m));
    for (int i = 0; i < len; ++i) rows[i] = i;
    for (int j = 0; j < m; ++j) cols[j] = j;

    // For c1 < c2, return true iff column c2 beats column c1 at row i.
    auto select = [&](int i, int c1, int c2) -> bool {
      if (i < c2) return false;
      if (i - c1 >= n) return true;
      return static_cast<CalcT<T>>(arbitrary_b[c1]) +
                 static_cast<CalcT<T>>(convex_a[i - c1]) >=
             static_cast<CalcT<T>>(arbitrary_b[c2]) +
                 static_cast<CalcT<T>>(convex_a[i - c2]);
    };

    std::vector<int> argmin = smawk_rec(rows, cols, select);
    std::vector<T> res(static_cast<std::size_t>(len));
    for (int i = 0; i < len; ++i) {
      const int c = argmin[i];
      res[i] = arbitrary_b[c] + convex_a[i - c];
    }
    return res;
  }

  // Convenience wrapper: arbitrary_a (min, +) convex_b in O(|arbitrary_a| + |convex_b|).
  template <class T>
  static std::vector<T> arbitrary_convex(const std::vector<T> &arbitrary_a,
                                         const std::vector<T> &convex_b) {
    return convex_arbitrary(convex_b, arbitrary_a);
  }

  // Convolves multiple convex sequences in O((sum |a_i|) log K) by merging smallest first.
  // Returns {0} if seqs is empty, or {} if any sequence in seqs is empty.
  template <class T>
  static std::vector<T> convolve_all(std::vector<std::vector<T>> seqs) {
    if (seqs.empty()) return {T(0)};
    using P = std::pair<std::size_t, int>;
    std::priority_queue<P, std::vector<P>, std::greater<P>> pq;
    for (int i = 0; i < static_cast<int>(seqs.size()); ++i) {
      if (seqs[i].empty()) return {};
      pq.push({seqs[i].size(), i});
    }
    while (pq.size() > 1) {
      auto [sx, x] = pq.top();
      pq.pop();
      auto [sy, y] = pq.top();
      pq.pop();
      (void)sx;
      (void)sy;
      seqs[x] = convex_convex(seqs[x], seqs[y]);
      std::vector<T>().swap(seqs[y]);
      pq.push({seqs[x].size(), x});
    }
    return std::move(seqs[pq.top().second]);
  }
};

using MPC = MinPlusConvolution;
