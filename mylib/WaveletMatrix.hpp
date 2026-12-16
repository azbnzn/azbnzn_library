#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <optional>
#include <queue>
#include <tuple>
#include <type_traits>
#include <utility>
#include <vector>

using namespace std;

namespace wm_internal {

// 簡潔ビットベクトル (Succinct Bit Vector)
// 長さ N に対して [0, r) の 0 / 1 の個数 (rank) を O(1) で計算する。
struct BitVector {
private:
  int n;
  vector<uint64_t> bits;
  vector<int> sum;

public:
  BitVector() : n(0) {}
  explicit BitVector(int n)
      : n(n), bits((n >> 6) + 1, 0ULL), sum((n >> 6) + 1, 0) {}

  void set(int i) { bits[i >> 6] |= (1ULL << (i & 63)); }

  void build() {
    for (size_t i = 1; i < bits.size(); ++i) {
      sum[i] = sum[i - 1] + __builtin_popcountll(bits[i - 1]);
    }
  }

  bool access(int i) const { return (bits[i >> 6] >> (i & 63)) & 1ULL; }

  // [0, r) に含まれる 1 の個数 (O(1))
  int rank1(int r) const {
    uint64_t mask = (1ULL << (r & 63)) - 1ULL;
    return sum[r >> 6] + __builtin_popcountll(bits[r >> 6] & mask);
  }

  // [0, r) に含まれる 0 の個数 (O(1))
  int rank0(int r) const { return r - rank1(r); }

  // [0, r) に含まれる bit の個数 (O(1))
  int rank(bool bit, int r) const { return bit ? rank1(r) : rank0(r); }
};

} // namespace wm_internal

// ウェーブレット行列 (Wavelet Matrix / 座標圧縮版)
// 負の数や 10^18 級・浮動小数・文字列などの任意の比較可能型 T に対応し、
// 区間 [l, r) の k番目・頻度・範囲カウント・前後値・範囲総和・上位k頻度・下位/上位k個和を
// すべて O(log M) (M = 値の種類数 <= N) で処理する。
//
// 構築: O(N log M)
// クエリ: O(log M) (top_k_freq は O(k log M))
template <typename T = long long, typename SumT = long long,
          bool EnableSum = is_arithmetic_v<T>>
struct WaveletMatrix {
private:
  int n, log;
  vector<T> vals;
  vector<wm_internal::BitVector> bv;
  vector<int> mid;
  vector<vector<SumT>> sum_mat;

public:
  WaveletMatrix() : n(0), log(0) {}
  explicit WaveletMatrix(const vector<T> &v) { build(v); }

  void build(const vector<T> &v) {
    n = (int)v.size();
    vals.clear();
    bv.clear();
    mid.clear();
    sum_mat.clear();
    log = 0;
    if (n == 0)
      return;

    vals = v;
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());

    int m = (int)vals.size();
    while ((1ULL << log) < (unsigned long long)m) {
      log++;
    }

    vector<int> cur(n), nxt(n);
    for (int i = 0; i < n; ++i) {
      cur[i] = (int)(lower_bound(vals.begin(), vals.end(), v[i]) - vals.begin());
    }

    bv.resize(log);
    mid.resize(log);
    if constexpr (EnableSum) {
      sum_mat.assign(log + 1, vector<SumT>(n + 1, SumT(0)));
    }

    for (int d = 0; d < log; ++d) {
      if constexpr (EnableSum) {
        for (int i = 0; i < n; ++i) {
          sum_mat[d][i + 1] = sum_mat[d][i] + static_cast<SumT>(vals[cur[i]]);
        }
      }

      bv[d] = wm_internal::BitVector(n);
      int shift = log - 1 - d;
      int zero_cnt = 0;
      for (int i = 0; i < n; ++i) {
        if ((cur[i] >> shift) & 1) {
          bv[d].set(i);
        } else {
          zero_cnt++;
        }
      }
      bv[d].build();
      mid[d] = zero_cnt;

      int z = 0, o = zero_cnt;
      for (int i = 0; i < n; ++i) {
        if ((cur[i] >> shift) & 1) {
          nxt[o++] = cur[i];
        } else {
          nxt[z++] = cur[i];
        }
      }
      cur.swap(nxt);
    }

    if constexpr (EnableSum) {
      for (int i = 0; i < n; ++i) {
        sum_mat[log][i + 1] = sum_mat[log][i] + static_cast<SumT>(vals[cur[i]]);
      }
    }
  }

  int size() const { return n; }

  // 元の配列の A[i] を取得 (O(log M))
  T access(int i) const {
    assert(0 <= i && i < n);
    int id = 0;
    for (int d = 0; d < log; ++d) {
      bool bit = bv[d].access(i);
      if (bit) {
        id |= 1 << (log - 1 - d);
        i = mid[d] + bv[d].rank1(i);
      } else {
        i = bv[d].rank0(i);
      }
    }
    return vals[id];
  }

  T operator[](int i) const { return access(i); }

  // [0, r) に含まれる x の個数 (O(log M))
  int rank(int r, const T &x) const { return rank(0, r, x); }

  // [l, r) に含まれる x の個数 (O(log M))
  int rank(int l, int r, const T &x) const {
    assert(0 <= l && l <= r && r <= n);
    if (l == r)
      return 0;
    auto it = lower_bound(vals.begin(), vals.end(), x);
    if (it == vals.end() || x < *it)
      return 0;
    int id = (int)(it - vals.begin());
    for (int d = 0; d < log; ++d) {
      bool bit = (id >> (log - 1 - d)) & 1;
      if (bit) {
        l = mid[d] + bv[d].rank1(l);
        r = mid[d] + bv[d].rank1(r);
      } else {
        l = bv[d].rank0(l);
        r = bv[d].rank0(r);
      }
      if (l == r)
        return 0;
    }
    return r - l;
  }

  int count_equal(int l, int r, const T &x) const { return rank(l, r, x); }

  // [l, r) で k 番目に小さい値 (0-indexed, O(log M))
  T kth_smallest(int l, int r, int k) const {
    assert(0 <= l && l < r && r <= n);
    assert(0 <= k && k < r - l);
    int id = 0;
    for (int d = 0; d < log; ++d) {
      int l0 = bv[d].rank0(l);
      int r0 = bv[d].rank0(r);
      int cnt0 = r0 - l0;
      if (k < cnt0) {
        l = l0;
        r = r0;
      } else {
        k -= cnt0;
        id |= 1 << (log - 1 - d);
        l = mid[d] + (l - l0);
        r = mid[d] + (r - r0);
      }
    }
    return vals[id];
  }

  // [l, r) で k 番目に大きい値 (0-indexed, O(log M))
  T kth_largest(int l, int r, int k) const {
    assert(0 <= l && l < r && r <= n);
    assert(0 <= k && k < r - l);
    return kth_smallest(l, r, (r - l - 1) - k);
  }

  T min_value(int l, int r) const { return kth_smallest(l, r, 0); }

  T max_value(int l, int r) const {
    assert(0 <= l && l < r && r <= n);
    return kth_smallest(l, r, (r - l) - 1);
  }

  // [l, r) で x 未満 (< x) の要素数 (O(log M))
  int count_less(int l, int r, const T &x) const {
    assert(0 <= l && l <= r && r <= n);
    if (l == r)
      return 0;
    int upper_id = (int)(lower_bound(vals.begin(), vals.end(), x) - vals.begin());
    return count_lt_id(l, r, upper_id);
  }

  // [l, r) で x 以下 (<= x) の要素数 (O(log M))
  int count_less_equal(int l, int r, const T &x) const {
    assert(0 <= l && l <= r && r <= n);
    if (l == r)
      return 0;
    int upper_id = (int)(upper_bound(vals.begin(), vals.end(), x) - vals.begin());
    return count_lt_id(l, r, upper_id);
  }

  // [l, r) で x より大きい (> x) の要素数 (O(log M))
  int count_greater(int l, int r, const T &x) const {
    return (r - l) - count_less_equal(l, r, x);
  }

  // [l, r) で x 以上 (>= x) の要素数 (O(log M))
  int count_greater_equal(int l, int r, const T &x) const {
    return (r - l) - count_less(l, r, x);
  }

  // [l, r) で low <= a_i < high を満たす要素数 (O(log M))
  int range_freq(int l, int r, const T &low, const T &high) const {
    assert(0 <= l && l <= r && r <= n);
    if (l == r || !(low < high))
      return 0;
    int id_l = (int)(lower_bound(vals.begin(), vals.end(), low) - vals.begin());
    int id_r = (int)(lower_bound(vals.begin(), vals.end(), high) - vals.begin());
    if (id_l >= id_r)
      return 0;
    return count_lt_id(l, r, id_r) - count_lt_id(l, r, id_l);
  }

  int count_range(int l, int r, const T &low, const T &high) const {
    return range_freq(l, r, low, high);
  }

  // [l, r) で low <= a_i <= high を満たす要素数 (O(log M))
  int count_range_closed(int l, int r, const T &low, const T &high) const {
    assert(0 <= l && l <= r && r <= n);
    if (l == r || high < low)
      return 0;
    int id_l = (int)(lower_bound(vals.begin(), vals.end(), low) - vals.begin());
    int id_r = (int)(upper_bound(vals.begin(), vals.end(), high) - vals.begin());
    if (id_l >= id_r)
      return 0;
    return count_lt_id(l, r, id_r) - count_lt_id(l, r, id_l);
  }

  // [l, r) で x 未満 (< x) の最大値 (O(log M))
  optional<T> prev_value(int l, int r, const T &x) const {
    int c = count_less(l, r, x);
    if (c == 0)
      return nullopt;
    return kth_smallest(l, r, c - 1);
  }

  // [l, r) で x 以下 (<= x) の最大値 (O(log M))
  optional<T> prev_or_equal(int l, int r, const T &x) const {
    int c = count_less_equal(l, r, x);
    if (c == 0)
      return nullopt;
    return kth_smallest(l, r, c - 1);
  }

  // [l, r) で x より大きい (> x) の最小値 (O(log M))
  optional<T> next_value(int l, int r, const T &x) const {
    int c = count_less_equal(l, r, x);
    if (c >= r - l)
      return nullopt;
    return kth_smallest(l, r, c);
  }

  // [l, r) で x 以上 (>= x) の最小値 (O(log M))
  optional<T> next_or_equal(int l, int r, const T &x) const {
    int c = count_less(l, r, x);
    if (c >= r - l)
      return nullopt;
    return kth_smallest(l, r, c);
  }

  // [l, r) 内で出現回数が多い上位 k 個の {値, 出現回数} を返す (O(k log M))
  // 出現回数が同じ場合は値が小さい方を優先する。
  vector<pair<T, int>> top_k_freq(int l, int r, int k) const {
    assert(0 <= l && l <= r && r <= n);
    assert(k >= 0);
    vector<pair<T, int>> res;
    if (l == r || k == 0)
      return res;

    struct State {
      int cnt, d, id, l, r, min_final_id;
    };
    struct Cmp {
      bool operator()(const State &a, const State &b) const {
        if (a.cnt != b.cnt)
          return a.cnt < b.cnt; // 出現回数が多い方を優先
        if (a.min_final_id != b.min_final_id)
          return a.min_final_id > b.min_final_id; // 値が小さい方を優先
        return a.d < b.d;
      }
    };

    priority_queue<State, vector<State>, Cmp> pq;
    pq.push({r - l, 0, 0, l, r, 0});

    while (!pq.empty() && (int)res.size() < k) {
      auto cur = pq.top();
      pq.pop();
      if (cur.d == log) {
        res.emplace_back(vals[cur.id], cur.cnt);
        continue;
      }
      int l0 = bv[cur.d].rank0(cur.l);
      int r0 = bv[cur.d].rank0(cur.r);
      int cnt0 = r0 - l0;
      int cnt1 = cur.cnt - cnt0;
      int nd = cur.d + 1;
      int shift = log - nd;
      if (cnt0 > 0) {
        int nid = cur.id << 1;
        pq.push({cnt0, nd, nid, l0, r0, nid << shift});
      }
      if (cnt1 > 0) {
        int nid = (cur.id << 1) | 1;
        int nl = mid[cur.d] + (cur.l - l0);
        int nr = mid[cur.d] + (cur.r - r0);
        pq.push({cnt1, nd, nid, nl, nr, nid << shift});
      }
    }
    return res;
  }

  // --- 総和クエリ (EnableSum == true のとき利用可能) ---

  // [l, r) の全要素の総和 (O(1))
  SumT sum_all(int l, int r) const {
    static_assert(EnableSum, "sum_all requires EnableSum == true.");
    assert(0 <= l && l <= r && r <= n);
    if (l == r)
      return SumT(0);
    return sum_mat[0][r] - sum_mat[0][l];
  }

  // [l, r) で x 未満 (< x) の要素の {個数, 総和} (O(log M))
  pair<int, SumT> count_and_sum_less(int l, int r, const T &x) const {
    static_assert(EnableSum, "count_and_sum_less requires EnableSum == true.");
    assert(0 <= l && l <= r && r <= n);
    if (l == r)
      return {0, SumT(0)};
    int upper_id = (int)(lower_bound(vals.begin(), vals.end(), x) - vals.begin());
    return count_and_sum_lt_id(l, r, upper_id);
  }

  // [l, r) で x 以下 (<= x) の要素の {個数, 総和} (O(log M))
  pair<int, SumT> count_and_sum_less_equal(int l, int r, const T &x) const {
    static_assert(EnableSum,
                  "count_and_sum_less_equal requires EnableSum == true.");
    assert(0 <= l && l <= r && r <= n);
    if (l == r)
      return {0, SumT(0)};
    int upper_id = (int)(upper_bound(vals.begin(), vals.end(), x) - vals.begin());
    return count_and_sum_lt_id(l, r, upper_id);
  }

  // [l, r) で low <= a_i < high の要素の {個数, 総和} (O(log M))
  pair<int, SumT> count_and_sum_range(int l, int r, const T &low,
                                      const T &high) const {
    static_assert(EnableSum, "count_and_sum_range requires EnableSum == true.");
    assert(0 <= l && l <= r && r <= n);
    if (l == r || !(low < high))
      return {0, SumT(0)};
    int id_l = (int)(lower_bound(vals.begin(), vals.end(), low) - vals.begin());
    int id_r = (int)(lower_bound(vals.begin(), vals.end(), high) - vals.begin());
    if (id_l >= id_r)
      return {0, SumT(0)};
    auto p_r = count_and_sum_lt_id(l, r, id_r);
    auto p_l = count_and_sum_lt_id(l, r, id_l);
    return {p_r.first - p_l.first, p_r.second - p_l.second};
  }

  SumT sum_less(int l, int r, const T &x) const {
    return count_and_sum_less(l, r, x).second;
  }

  SumT sum_less_equal(int l, int r, const T &x) const {
    return count_and_sum_less_equal(l, r, x).second;
  }

  SumT sum_greater(int l, int r, const T &x) const {
    return sum_all(l, r) - sum_less_equal(l, r, x);
  }

  SumT sum_greater_equal(int l, int r, const T &x) const {
    return sum_all(l, r) - sum_less(l, r, x);
  }

  SumT sum_range(int l, int r, const T &low, const T &high) const {
    return count_and_sum_range(l, r, low, high).second;
  }

  SumT sum_range_closed(int l, int r, const T &low, const T &high) const {
    static_assert(EnableSum, "sum_range_closed requires EnableSum == true.");
    assert(0 <= l && l <= r && r <= n);
    if (l == r || high < low)
      return SumT(0);
    int id_l = (int)(lower_bound(vals.begin(), vals.end(), low) - vals.begin());
    int id_r = (int)(upper_bound(vals.begin(), vals.end(), high) - vals.begin());
    if (id_l >= id_r)
      return SumT(0);
    return count_and_sum_lt_id(l, r, id_r).second -
           count_and_sum_lt_id(l, r, id_l).second;
  }

  // [l, r) の小さい方から k 個の総和 (0 <= k <= r - l, O(log M))
  SumT kth_smallest_sum(int l, int r, int k) const {
    static_assert(EnableSum, "kth_smallest_sum requires EnableSum == true.");
    assert(0 <= l && l <= r && r <= n);
    assert(0 <= k && k <= r - l);
    if (k == 0)
      return SumT(0);
    if (k == r - l)
      return sum_all(l, r);

    SumT ans(0);
    int rem = k;
    for (int d = 0; d < log; ++d) {
      if (rem == 0)
        break;
      int l0 = bv[d].rank0(l);
      int r0 = bv[d].rank0(r);
      int cnt0 = r0 - l0;
      if (rem <= cnt0) {
        l = l0;
        r = r0;
      } else {
        ans += sum_mat[d + 1][r0] - sum_mat[d + 1][l0];
        rem -= cnt0;
        l = mid[d] + (l - l0);
        r = mid[d] + (r - r0);
      }
    }
    if (rem > 0) {
      ans += sum_mat[log][l + rem] - sum_mat[log][l];
    }
    return ans;
  }

  // [l, r) の大きい方から k 個の総和 (0 <= k <= r - l, O(log M))
  SumT kth_largest_sum(int l, int r, int k) const {
    static_assert(EnableSum, "kth_largest_sum requires EnableSum == true.");
    assert(0 <= l && l <= r && r <= n);
    assert(0 <= k && k <= r - l);
    return sum_all(l, r) - kth_smallest_sum(l, r, (r - l) - k);
  }

private:
  int count_lt_id(int l, int r, int upper_id) const {
    if (upper_id <= 0)
      return 0;
    if (upper_id >= (int)vals.size())
      return r - l;
    int res = 0;
    for (int d = 0; d < log; ++d) {
      bool bit = (upper_id >> (log - 1 - d)) & 1;
      int l0 = bv[d].rank0(l);
      int r0 = bv[d].rank0(r);
      if (bit) {
        res += r0 - l0;
        l = mid[d] + (l - l0);
        r = mid[d] + (r - r0);
      } else {
        l = l0;
        r = r0;
      }
      if (l == r)
        break;
    }
    return res;
  }

  pair<int, SumT> count_and_sum_lt_id(int l, int r, int upper_id) const {
    if (upper_id <= 0)
      return {0, SumT(0)};
    if (upper_id >= (int)vals.size())
      return {r - l, sum_all(l, r)};
    int cnt = 0;
    SumT sum(0);
    for (int d = 0; d < log; ++d) {
      bool bit = (upper_id >> (log - 1 - d)) & 1;
      int l0 = bv[d].rank0(l);
      int r0 = bv[d].rank0(r);
      if (bit) {
        cnt += r0 - l0;
        sum += sum_mat[d + 1][r0] - sum_mat[d + 1][l0];
        l = mid[d] + (l - l0);
        r = mid[d] + (r - r0);
      } else {
        l = l0;
        r = r0;
      }
      if (l == r)
        break;
    }
    return {cnt, sum};
  }
};

// 生ビット版ウェーブレット行列 (Bit-Level Wavelet Matrix)
// 非負整数配列 (long long >= 0 や uint64_t) のビット表現をそのまま保持するため、
// 通常の k番目・頻度・範囲カウントに加えて、区間 XOR 最小値/最大値/k番目 (min_xor / max_xor / kth_xor) を O(log MAX_V) で計算できる。
template <typename Int = uint64_t> struct BitWaveletMatrix {
  static_assert(is_integral_v<Int>, "BitWaveletMatrix requires integral type.");
private:
  using U = make_unsigned_t<Int>;
  static constexpr int MAX_BITS = (int)(sizeof(U) * 8);

  int n, log;
  vector<wm_internal::BitVector> bv;
  vector<int> mid;

public:
  BitWaveletMatrix() : n(0), log(0) {}
  explicit BitWaveletMatrix(const vector<Int> &v) { build(v); }

  void build(const vector<Int> &v) {
    n = (int)v.size();
    bv.clear();
    mid.clear();
    log = 0;
    if (n == 0)
      return;

    U max_val = 0;
    vector<U> cur(n), nxt(n);
    for (int i = 0; i < n; ++i) {
      if constexpr (is_signed_v<Int>) {
        assert(v[i] >= 0);
      }
      cur[i] = static_cast<U>(v[i]);
      if (cur[i] > max_val)
        max_val = cur[i];
    }

    U tmp = max_val;
    while (tmp > 0) {
      log++;
      tmp >>= 1;
    }

    bv.resize(log);
    mid.resize(log);

    for (int d = 0; d < log; ++d) {
      bv[d] = wm_internal::BitVector(n);
      int shift = log - 1 - d;
      int zero_cnt = 0;
      for (int i = 0; i < n; ++i) {
        if ((cur[i] >> shift) & U(1)) {
          bv[d].set(i);
        } else {
          zero_cnt++;
        }
      }
      bv[d].build();
      mid[d] = zero_cnt;

      int z = 0, o = zero_cnt;
      for (int i = 0; i < n; ++i) {
        if ((cur[i] >> shift) & U(1)) {
          nxt[o++] = cur[i];
        } else {
          nxt[z++] = cur[i];
        }
      }
      cur.swap(nxt);
    }
  }

  int size() const { return n; }

  Int access(int i) const {
    assert(0 <= i && i < n);
    U res = 0;
    for (int d = 0; d < log; ++d) {
      bool bit = bv[d].access(i);
      if (bit) {
        res |= U(1) << (log - 1 - d);
        i = mid[d] + bv[d].rank1(i);
      } else {
        i = bv[d].rank0(i);
      }
    }
    return static_cast<Int>(res);
  }

  Int operator[](int i) const { return access(i); }

  // [l, r) で k 番目に小さい値 (0-indexed, O(log MAX_V))
  Int kth_smallest(int l, int r, int k) const {
    return kth_xor(l, r, k, Int(0));
  }

  // [l, r) で k 番目に大きい値 (0-indexed, O(log MAX_V))
  Int kth_largest(int l, int r, int k) const {
    assert(0 <= l && l < r && r <= n);
    assert(0 <= k && k < r - l);
    return kth_xor(l, r, (r - l - 1) - k, Int(0));
  }

  // [l, r) の各要素に xor_val を XOR した値のうち、k 番目に小さい値 (0-indexed, O(log MAX_V))
  Int kth_xor(int l, int r, int k, Int xor_val) const {
    assert(0 <= l && l < r && r <= n);
    assert(0 <= k && k < r - l);
    if constexpr (is_signed_v<Int>) {
      assert(xor_val >= 0);
    }
    U uxor = static_cast<U>(xor_val);
    U res = 0;
    if (log == 0) {
      res = uxor;
    } else if (log < MAX_BITS) {
      U low_mask = (U(1) << log) - 1;
      res = uxor & ~low_mask;
    }

    for (int d = 0; d < log; ++d) {
      int shift = log - 1 - d;
      bool xbit = (uxor >> shift) & U(1);
      int l0 = bv[d].rank0(l);
      int r0 = bv[d].rank0(r);
      int cnt0 = r0 - l0;
      int cnt1 = (r - l) - cnt0;

      if (!xbit) {
        if (k < cnt0) {
          l = l0;
          r = r0;
        } else {
          k -= cnt0;
          res |= U(1) << shift;
          l = mid[d] + (l - l0);
          r = mid[d] + (r - r0);
        }
      } else {
        if (k < cnt1) {
          l = mid[d] + (l - l0);
          r = mid[d] + (r - r0);
        } else {
          k -= cnt1;
          res |= U(1) << shift;
          l = l0;
          r = r0;
        }
      }
    }
    return static_cast<Int>(res);
  }

  // [l, r) における min_{l <= i < r} (A[i] ^ xor_val) (O(log MAX_V))
  Int min_xor(int l, int r, Int xor_val) const { return kth_xor(l, r, 0, xor_val); }

  // [l, r) における max_{l <= i < r} (A[i] ^ xor_val) (O(log MAX_V))
  Int max_xor(int l, int r, Int xor_val) const {
    assert(0 <= l && l < r && r <= n);
    return kth_xor(l, r, (r - l) - 1, xor_val);
  }

  // [l, r) で x に等しい (== x) の要素数 (O(log MAX_V))
  int count_equal(int l, int r, Int x) const {
    assert(0 <= l && l <= r && r <= n);
    if (l == r)
      return 0;
    if constexpr (is_signed_v<Int>) {
      if (x < 0)
        return 0;
    }
    U ux = static_cast<U>(x);
    if (log < MAX_BITS && (ux >> log) > 0)
      return 0;
    for (int d = 0; d < log; ++d) {
      bool bit = (ux >> (log - 1 - d)) & U(1);
      if (bit) {
        l = mid[d] + bv[d].rank1(l);
        r = mid[d] + bv[d].rank1(r);
      } else {
        l = bv[d].rank0(l);
        r = bv[d].rank0(r);
      }
      if (l == r)
        return 0;
    }
    return r - l;
  }

  // [l, r) で x 未満 (< x) の要素数 (O(log MAX_V))
  int count_less(int l, int r, Int x) const {
    assert(0 <= l && l <= r && r <= n);
    if (l == r)
      return 0;
    if constexpr (is_signed_v<Int>) {
      if (x <= 0)
        return 0;
    }
    U ux = static_cast<U>(x);
    if (log < MAX_BITS && (ux >> log) > 0)
      return r - l;
    if (log == 0)
      return 0;

    int res = 0;
    for (int d = 0; d < log; ++d) {
      bool bit = (ux >> (log - 1 - d)) & U(1);
      int l0 = bv[d].rank0(l);
      int r0 = bv[d].rank0(r);
      if (bit) {
        res += r0 - l0;
        l = mid[d] + (l - l0);
        r = mid[d] + (r - r0);
      } else {
        l = l0;
        r = r0;
      }
      if (l == r)
        break;
    }
    return res;
  }

  // [l, r) で low <= a_i < high の要素数 (O(log MAX_V))
  int range_freq(int l, int r, Int low, Int high) const {
    assert(0 <= l && l <= r && r <= n);
    if (l == r || low >= high)
      return 0;
    return count_less(l, r, high) - count_less(l, r, low);
  }
};
