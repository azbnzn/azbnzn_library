#pragma once
#include <algorithm>
#include <cassert>
#include <vector>

struct SegTreeBeats {
private:
  static constexpr long long INF = (1LL << 61);

  int n_ = 0;
  std::vector<long long> sum_, max1_, max2_, min1_, min2_, lazy_add_;
  std::vector<int> max_c_, min_c_;

  void init_arrays(int n) {
    n_ = n;
    int sz = 4 * std::max(1, n);
    sum_.assign(sz, 0);
    max1_.assign(sz, 0);
    max2_.assign(sz, -INF);
    min1_.assign(sz, 0);
    min2_.assign(sz, INF);
    lazy_add_.assign(sz, 0);
    max_c_.assign(sz, 0);
    min_c_.assign(sz, 0);
  }

  void pull(int u) {
    int l = u << 1, r = u << 1 | 1;
    sum_[u] = sum_[l] + sum_[r];

    if (max1_[l] > max1_[r]) {
      max1_[u] = max1_[l];
      max_c_[u] = max_c_[l];
      max2_[u] = std::max(max2_[l], max1_[r]);
    } else if (max1_[l] < max1_[r]) {
      max1_[u] = max1_[r];
      max_c_[u] = max_c_[r];
      max2_[u] = std::max(max1_[l], max2_[r]);
    } else {
      max1_[u] = max1_[l];
      max_c_[u] = max_c_[l] + max_c_[r];
      max2_[u] = std::max(max2_[l], max2_[r]);
    }

    if (min1_[l] < min1_[r]) {
      min1_[u] = min1_[l];
      min_c_[u] = min_c_[l];
      min2_[u] = std::min(min2_[l], min1_[r]);
    } else if (min1_[l] > min1_[r]) {
      min1_[u] = min1_[r];
      min_c_[u] = min_c_[r];
      min2_[u] = std::min(min1_[l], min2_[r]);
    } else {
      min1_[u] = min1_[l];
      min_c_[u] = min_c_[l] + min_c_[r];
      min2_[u] = std::min(min2_[l], min2_[r]);
    }
  }

  void apply_assign_node(int u, int len, long long v) {
    sum_[u] = v * len;
    max1_[u] = min1_[u] = v;
    max2_[u] = -INF;
    min2_[u] = INF;
    max_c_[u] = min_c_[u] = len;
    lazy_add_[u] = 0;
  }

  void apply_add_node(int u, int len, long long x) {
    sum_[u] += x * len;
    max1_[u] += x;
    if (max2_[u] != -INF) max2_[u] += x;
    min1_[u] += x;
    if (min2_[u] != INF) min2_[u] += x;
    lazy_add_[u] += x;
  }

  void apply_chmin_node(int u, int len, long long x) {
    if (x >= max1_[u]) return;
    if (max1_[u] == min1_[u]) {
      apply_assign_node(u, len, x);
      return;
    }
    sum_[u] += (x - max1_[u]) * max_c_[u];
    if (min2_[u] == max1_[u]) min2_[u] = x;
    max1_[u] = x;
  }

  void apply_chmax_node(int u, int len, long long x) {
    if (x <= min1_[u]) return;
    if (max1_[u] == min1_[u]) {
      apply_assign_node(u, len, x);
      return;
    }
    sum_[u] += (x - min1_[u]) * min_c_[u];
    if (max2_[u] == min1_[u]) max2_[u] = x;
    min1_[u] = x;
  }

  void push(int u, int l, int r) {
    if (r - l <= 1) {
      lazy_add_[u] = 0;
      return;
    }
    int mid = (l + r) >> 1;
    int lc = u << 1, rc = u << 1 | 1;
    if (max1_[u] == min1_[u]) {
      apply_assign_node(lc, mid - l, max1_[u]);
      apply_assign_node(rc, r - mid, max1_[u]);
      lazy_add_[u] = 0;
      return;
    }
    if (lazy_add_[u] != 0) {
      apply_add_node(lc, mid - l, lazy_add_[u]);
      apply_add_node(rc, r - mid, lazy_add_[u]);
      lazy_add_[u] = 0;
    }
    if (max1_[u] < max1_[lc]) apply_chmin_node(lc, mid - l, max1_[u]);
    if (max1_[u] < max1_[rc]) apply_chmin_node(rc, r - mid, max1_[u]);
    if (min1_[u] > min1_[lc]) apply_chmax_node(lc, mid - l, min1_[u]);
    if (min1_[u] > min1_[rc]) apply_chmax_node(rc, r - mid, min1_[u]);
  }

  void build_vec(int u, int l, int r, const std::vector<long long> &v) {
    lazy_add_[u] = 0;
    if (r - l == 1) {
      apply_assign_node(u, 1, v[l]);
      return;
    }
    int mid = (l + r) >> 1;
    build_vec(u << 1, l, mid, v);
    build_vec(u << 1 | 1, mid, r, v);
    pull(u);
  }

  void build_val(int u, int l, int r, long long val) {
    apply_assign_node(u, r - l, val);
    if (r - l == 1) return;
    int mid = (l + r) >> 1;
    build_val(u << 1, l, mid, val);
    build_val(u << 1 | 1, mid, r, val);
  }

  void update_chmin(int u, int l, int r, int ql, int qr, long long x) {
    if (qr <= l || r <= ql || max1_[u] <= x) return;
    if (ql <= l && r <= qr && max2_[u] < x) {
      apply_chmin_node(u, r - l, x);
      return;
    }
    push(u, l, r);
    int mid = (l + r) >> 1;
    update_chmin(u << 1, l, mid, ql, qr, x);
    update_chmin(u << 1 | 1, mid, r, ql, qr, x);
    pull(u);
  }

  void update_chmax(int u, int l, int r, int ql, int qr, long long x) {
    if (qr <= l || r <= ql || min1_[u] >= x) return;
    if (ql <= l && r <= qr && x < min2_[u]) {
      apply_chmax_node(u, r - l, x);
      return;
    }
    push(u, l, r);
    int mid = (l + r) >> 1;
    update_chmax(u << 1, l, mid, ql, qr, x);
    update_chmax(u << 1 | 1, mid, r, ql, qr, x);
    pull(u);
  }

  void update_add(int u, int l, int r, int ql, int qr, long long x) {
    if (qr <= l || r <= ql) return;
    if (ql <= l && r <= qr) {
      apply_add_node(u, r - l, x);
      return;
    }
    push(u, l, r);
    int mid = (l + r) >> 1;
    update_add(u << 1, l, mid, ql, qr, x);
    update_add(u << 1 | 1, mid, r, ql, qr, x);
    pull(u);
  }

  void update_assign(int u, int l, int r, int ql, int qr, long long x) {
    if (qr <= l || r <= ql) return;
    if (ql <= l && r <= qr) {
      apply_assign_node(u, r - l, x);
      return;
    }
    push(u, l, r);
    int mid = (l + r) >> 1;
    update_assign(u << 1, l, mid, ql, qr, x);
    update_assign(u << 1 | 1, mid, r, ql, qr, x);
    pull(u);
  }

  long long query_sum(int u, int l, int r, int ql, int qr) {
    if (qr <= l || r <= ql) return 0;
    if (ql <= l && r <= qr) return sum_[u];
    push(u, l, r);
    int mid = (l + r) >> 1;
    return query_sum(u << 1, l, mid, ql, qr) +
           query_sum(u << 1 | 1, mid, r, ql, qr);
  }

  long long query_min(int u, int l, int r, int ql, int qr) {
    if (qr <= l || r <= ql) return INF;
    if (ql <= l && r <= qr) return min1_[u];
    push(u, l, r);
    int mid = (l + r) >> 1;
    return std::min(query_min(u << 1, l, mid, ql, qr),
                    query_min(u << 1 | 1, mid, r, ql, qr));
  }

  long long query_max(int u, int l, int r, int ql, int qr) {
    if (qr <= l || r <= ql) return -INF;
    if (ql <= l && r <= qr) return max1_[u];
    push(u, l, r);
    int mid = (l + r) >> 1;
    return std::max(query_max(u << 1, l, mid, ql, qr),
                    query_max(u << 1 | 1, mid, r, ql, qr));
  }

public:
  SegTreeBeats() = default;
  explicit SegTreeBeats(int n) { build(n); }
  explicit SegTreeBeats(const std::vector<long long> &v) { build(v); }

  void build(int n, long long val = 0) {
    assert(n >= 0);
    init_arrays(n);
    if (n > 0) build_val(1, 0, n_, val);
  }

  void build(const std::vector<long long> &v) {
    init_arrays((int)v.size());
    if (n_ > 0) build_vec(1, 0, n_, v);
  }

  int size() const { return n_; }

  void range_chmin(int l, int r, long long x) {
    assert(0 <= l && l <= r && r <= n_);
    if (l < r) update_chmin(1, 0, n_, l, r, x);
  }

  void range_chmax(int l, int r, long long x) {
    assert(0 <= l && l <= r && r <= n_);
    if (l < r) update_chmax(1, 0, n_, l, r, x);
  }

  void range_add(int l, int r, long long x) {
    assert(0 <= l && l <= r && r <= n_);
    if (l < r && x != 0) update_add(1, 0, n_, l, r, x);
  }

  void range_update(int l, int r, long long x) {
    assert(0 <= l && l <= r && r <= n_);
    if (l < r) update_assign(1, 0, n_, l, r, x);
  }

  void set(int p, long long x) {
    assert(0 <= p && p < n_);
    update_assign(1, 0, n_, p, p + 1, x);
  }

  long long range_sum(int l, int r) {
    assert(0 <= l && l <= r && r <= n_);
    if (l == r) return 0;
    return query_sum(1, 0, n_, l, r);
  }

  long long range_min(int l, int r) {
    assert(0 <= l && l <= r && r <= n_);
    if (l == r) return INF;
    return query_min(1, 0, n_, l, r);
  }

  long long range_max(int l, int r) {
    assert(0 <= l && l <= r && r <= n_);
    if (l == r) return -INF;
    return query_max(1, 0, n_, l, r);
  }

  long long get(int p) {
    assert(0 <= p && p < n_);
    return query_sum(1, 0, n_, p, p + 1);
  }

  long long all_sum() const { return n_ == 0 ? 0 : sum_[1]; }
  long long all_min() const { return n_ == 0 ? INF : min1_[1]; }
  long long all_max() const { return n_ == 0 ? -INF : max1_[1]; }
};
