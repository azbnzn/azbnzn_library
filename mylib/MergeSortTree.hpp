#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <optional>
#include <type_traits>
#include <utility>
#include <vector>

using namespace std;

// マージソート木 (Merge Sort Tree)
// 静的配列 A に対し、各ノードで区間をソート済み配列として保持するボトムアップ型セグメント木。
// 任意区間 [l, r) に対する値の範囲カウント・範囲総和・最小/最大・前後値・k番目取得を処理する。
//
// 構築: O(N log N) (空間: O(N log N))
// クエリ: 個数・和・前後値 O(log^2 N) / 区間全体最小・最大・総和 O(log N) / k番目 O(log^3 N)
// ※ 値の種類数や N が大きく k番目クエリを多用する場合は O(log N) で処理できる WaveletMatrix.hpp を推奨。
template <typename T = long long, typename SumT = long long>
struct MergeSortTree {
private:
  static constexpr bool HAS_SUM = is_arithmetic_v<T>;

  int n;
  vector<vector<T>> tree;
  vector<vector<SumT>> pref;

public:
  MergeSortTree() : n(0) {}
  explicit MergeSortTree(const vector<T> &v) { build(v); }

  void build(const vector<T> &v) {
    n = (int)v.size();
    tree.assign(2 * n, {});
    pref.clear();
    if (n == 0)
      return;

    for (int i = 0; i < n; ++i) {
      tree[n + i] = {v[i]};
    }
    for (int i = n - 1; i >= 1; --i) {
      tree[i].resize(tree[i << 1].size() + tree[i << 1 | 1].size());
      merge(tree[i << 1].begin(), tree[i << 1].end(),
            tree[i << 1 | 1].begin(), tree[i << 1 | 1].end(),
            tree[i].begin());
    }

    if constexpr (HAS_SUM) {
      pref.resize(2 * n);
      for (int i = 1; i < 2 * n; ++i) {
        pref[i].resize(tree[i].size() + 1, SumT(0));
        for (size_t j = 0; j < tree[i].size(); ++j) {
          pref[i][j + 1] = pref[i][j] + static_cast<SumT>(tree[i][j]);
        }
      }
    }
  }

  int size() const { return n; }

  const T &get(int i) const {
    assert(0 <= i && i < n);
    return tree[n + i][0];
  }

  const T &operator[](int i) const { return get(i); }

  // --- 個数カウントクエリ (すべて半開区間 [l, r), O(log^2 N)) ---

  // [l, r) で x 未満 (< x) の要素数
  int count_less(int l, int r, const T &x) const {
    assert(0 <= l && l <= r && r <= n);
    int res = 0;
    for_each_node(l, r, [&](int idx) {
      res += (int)(lower_bound(tree[idx].begin(), tree[idx].end(), x) -
                   tree[idx].begin());
    });
    return res;
  }

  // [l, r) で x 以下 (<= x) の要素数
  int count_less_equal(int l, int r, const T &x) const {
    assert(0 <= l && l <= r && r <= n);
    int res = 0;
    for_each_node(l, r, [&](int idx) {
      res += (int)(upper_bound(tree[idx].begin(), tree[idx].end(), x) -
                   tree[idx].begin());
    });
    return res;
  }

  // [l, r) で x より大きい (> x) の要素数
  int count_greater(int l, int r, const T &x) const {
    return (r - l) - count_less_equal(l, r, x);
  }

  // [l, r) で x 以上 (>= x) の要素数
  int count_greater_equal(int l, int r, const T &x) const {
    return (r - l) - count_less(l, r, x);
  }

  // [l, r) で x に等しい (== x) の要素数
  int count_equal(int l, int r, const T &x) const {
    assert(0 <= l && l <= r && r <= n);
    int res = 0;
    for_each_node(l, r, [&](int idx) {
      auto [it1, it2] = equal_range(tree[idx].begin(), tree[idx].end(), x);
      res += (int)(it2 - it1);
    });
    return res;
  }

  // [l, r) で low <= a_i < high の要素数
  int count_range(int l, int r, const T &low, const T &high) const {
    assert(0 <= l && l <= r && r <= n);
    if (l == r || !(low < high))
      return 0;
    int res = 0;
    for_each_node(l, r, [&](int idx) {
      auto it1 = lower_bound(tree[idx].begin(), tree[idx].end(), low);
      auto it2 = lower_bound(it1, tree[idx].end(), high);
      res += (int)(it2 - it1);
    });
    return res;
  }

  // [l, r) で low <= a_i <= high の要素数
  int count_range_closed(int l, int r, const T &low, const T &high) const {
    assert(0 <= l && l <= r && r <= n);
    if (l == r || high < low)
      return 0;
    int res = 0;
    for_each_node(l, r, [&](int idx) {
      auto it1 = lower_bound(tree[idx].begin(), tree[idx].end(), low);
      auto it2 = upper_bound(it1, tree[idx].end(), high);
      res += (int)(it2 - it1);
    });
    return res;
  }

  // --- 総和クエリ (算術型 T のみ利用可能, 半開区間 [l, r)) ---

  // [l, r) の全要素の総和 (O(log N))
  SumT sum_all(int l, int r) const {
    static_assert(HAS_SUM, "sum_all requires arithmetic element type T.");
    assert(0 <= l && l <= r && r <= n);
    SumT res(0);
    for_each_node(l, r, [&](int idx) { res += pref[idx].back(); });
    return res;
  }

  // [l, r) で x 未満 (< x) の要素の {個数, 総和} (O(log^2 N))
  pair<int, SumT> count_and_sum_less(int l, int r, const T &x) const {
    static_assert(HAS_SUM, "count_and_sum_less requires arithmetic type T.");
    assert(0 <= l && l <= r && r <= n);
    int cnt = 0;
    SumT sum(0);
    for_each_node(l, r, [&](int idx) {
      int pos = (int)(lower_bound(tree[idx].begin(), tree[idx].end(), x) -
                      tree[idx].begin());
      cnt += pos;
      sum += pref[idx][pos];
    });
    return {cnt, sum};
  }

  // [l, r) で x 以下 (<= x) の要素の {個数, 総和} (O(log^2 N))
  pair<int, SumT> count_and_sum_less_equal(int l, int r, const T &x) const {
    static_assert(HAS_SUM, "count_and_sum_less_equal requires arithmetic type T.");
    assert(0 <= l && l <= r && r <= n);
    int cnt = 0;
    SumT sum(0);
    for_each_node(l, r, [&](int idx) {
      int pos = (int)(upper_bound(tree[idx].begin(), tree[idx].end(), x) -
                      tree[idx].begin());
      cnt += pos;
      sum += pref[idx][pos];
    });
    return {cnt, sum};
  }

  // [l, r) で low <= a_i < high の要素の {個数, 総和} (O(log^2 N))
  pair<int, SumT> count_and_sum_range(int l, int r, const T &low,
                                      const T &high) const {
    static_assert(HAS_SUM, "count_and_sum_range requires arithmetic type T.");
    assert(0 <= l && l <= r && r <= n);
    if (l == r || !(low < high))
      return {0, SumT(0)};
    int cnt = 0;
    SumT sum(0);
    for_each_node(l, r, [&](int idx) {
      auto it1 = lower_bound(tree[idx].begin(), tree[idx].end(), low);
      auto it2 = lower_bound(it1, tree[idx].end(), high);
      int p1 = (int)(it1 - tree[idx].begin());
      int p2 = (int)(it2 - tree[idx].begin());
      cnt += p2 - p1;
      sum += pref[idx][p2] - pref[idx][p1];
    });
    return {cnt, sum};
  }

  SumT sum_less(int l, int r, const T &x) const {
    return count_and_sum_less(l, r, x).second;
  }

  SumT sum_less_equal(int l, int r, const T &x) const {
    return count_and_sum_less_equal(l, r, x).second;
  }

  SumT sum_greater(int l, int r, const T &x) const {
    static_assert(HAS_SUM, "sum_greater requires arithmetic element type T.");
    assert(0 <= l && l <= r && r <= n);
    SumT sum(0);
    for_each_node(l, r, [&](int idx) {
      int pos = (int)(upper_bound(tree[idx].begin(), tree[idx].end(), x) -
                      tree[idx].begin());
      sum += pref[idx].back() - pref[idx][pos];
    });
    return sum;
  }

  SumT sum_greater_equal(int l, int r, const T &x) const {
    static_assert(HAS_SUM, "sum_greater_equal requires arithmetic type T.");
    assert(0 <= l && l <= r && r <= n);
    SumT sum(0);
    for_each_node(l, r, [&](int idx) {
      int pos = (int)(lower_bound(tree[idx].begin(), tree[idx].end(), x) -
                      tree[idx].begin());
      sum += pref[idx].back() - pref[idx][pos];
    });
    return sum;
  }

  SumT sum_range(int l, int r, const T &low, const T &high) const {
    return count_and_sum_range(l, r, low, high).second;
  }

  SumT sum_range_closed(int l, int r, const T &low, const T &high) const {
    static_assert(HAS_SUM, "sum_range_closed requires arithmetic type T.");
    assert(0 <= l && l <= r && r <= n);
    if (l == r || high < low)
      return SumT(0);
    SumT sum(0);
    for_each_node(l, r, [&](int idx) {
      auto it1 = lower_bound(tree[idx].begin(), tree[idx].end(), low);
      auto it2 = upper_bound(it1, tree[idx].end(), high);
      int p1 = (int)(it1 - tree[idx].begin());
      int p2 = (int)(it2 - tree[idx].begin());
      sum += pref[idx][p2] - pref[idx][p1];
    });
    return sum;
  }

  // --- 値取得・順序クエリ ---

  // [l, r) の最小値 (O(log N))
  T min_value(int l, int r) const {
    assert(0 <= l && l < r && r <= n);
    optional<T> res;
    for_each_node(l, r, [&](int idx) {
      if (!res || tree[idx].front() < *res)
        res = tree[idx].front();
    });
    return *res;
  }

  // [l, r) の最大値 (O(log N))
  T max_value(int l, int r) const {
    assert(0 <= l && l < r && r <= n);
    optional<T> res;
    for_each_node(l, r, [&](int idx) {
      if (!res || *res < tree[idx].back())
        res = tree[idx].back();
    });
    return *res;
  }

  // [l, r) で x 未満 (< x) の最大値 (O(log^2 N))
  optional<T> prev_value(int l, int r, const T &x) const {
    assert(0 <= l && l <= r && r <= n);
    optional<T> res;
    for_each_node(l, r, [&](int idx) {
      auto it = lower_bound(tree[idx].begin(), tree[idx].end(), x);
      if (it != tree[idx].begin()) {
        --it;
        if (!res || *res < *it)
          res = *it;
      }
    });
    return res;
  }

  // [l, r) で x 以下 (<= x) の最大値 (O(log^2 N))
  optional<T> prev_or_equal(int l, int r, const T &x) const {
    assert(0 <= l && l <= r && r <= n);
    optional<T> res;
    for_each_node(l, r, [&](int idx) {
      auto it = upper_bound(tree[idx].begin(), tree[idx].end(), x);
      if (it != tree[idx].begin()) {
        --it;
        if (!res || *res < *it)
          res = *it;
      }
    });
    return res;
  }

  // [l, r) で x より大きい (> x) の最小値 (O(log^2 N))
  optional<T> next_value(int l, int r, const T &x) const {
    assert(0 <= l && l <= r && r <= n);
    optional<T> res;
    for_each_node(l, r, [&](int idx) {
      auto it = upper_bound(tree[idx].begin(), tree[idx].end(), x);
      if (it != tree[idx].end()) {
        if (!res || *it < *res)
          res = *it;
      }
    });
    return res;
  }

  // [l, r) で x 以上 (>= x) の最小値 (O(log^2 N))
  optional<T> next_or_equal(int l, int r, const T &x) const {
    assert(0 <= l && l <= r && r <= n);
    optional<T> res;
    for_each_node(l, r, [&](int idx) {
      auto it = lower_bound(tree[idx].begin(), tree[idx].end(), x);
      if (it != tree[idx].end()) {
        if (!res || *it < *res)
          res = *it;
      }
    });
    return res;
  }

  // [l, r) で k 番目に小さい値 (0-indexed, O(log^3 N))
  T kth_smallest(int l, int r, int k) const {
    assert(0 <= l && l < r && r <= n);
    assert(0 <= k && k < r - l);
    vector<int> nodes;
    nodes.reserve(64);
    for_each_node(l, r, [&](int idx) { nodes.push_back(idx); });

    const vector<T> &sorted = tree[1];
    int lo = 0, hi = n - 1;
    while (lo < hi) {
      int mid = lo + (hi - lo) / 2;
      const T &cand = sorted[mid];
      int cnt = 0;
      for (int idx : nodes) {
        cnt += (int)(upper_bound(tree[idx].begin(), tree[idx].end(), cand) -
                     tree[idx].begin());
      }
      if (cnt > k) {
        hi = mid;
      } else {
        lo = mid + 1;
      }
    }
    return sorted[lo];
  }

  // [l, r) で k 番目に大きい値 (0-indexed, O(log^3 N))
  T kth_largest(int l, int r, int k) const {
    assert(0 <= l && l < r && r <= n);
    assert(0 <= k && k < r - l);
    return kth_smallest(l, r, (r - l - 1) - k);
  }

private:
  template <typename F> void for_each_node(int l, int r, F &&fn) const {
    for (int li = l + n, ri = r + n; li < ri; li >>= 1, ri >>= 1) {
      if (li & 1)
        fn(li++);
      if (ri & 1)
        fn(--ri);
    }
  }
};
