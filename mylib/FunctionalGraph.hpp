#pragma once
#include <algorithm>
#include <cassert>
#include <queue>
#include <utility>
#include <vector>

struct FunctionalGraph {
private:
  int n_ = 0;
  bool built_ = false;
  std::vector<int> to_;
  std::vector<int> cycle_id_;
  std::vector<int> cycle_pos_;
  std::vector<int> cycle_entry_;
  std::vector<int> dist_to_cycle_;
  std::vector<int> head_;
  std::vector<int> tin_;
  std::vector<int> tout_;
  std::vector<int> euler_;
  std::vector<unsigned char> in_cycle_;
  std::vector<std::vector<int>> cycles_;
  std::vector<std::vector<int>> children_;

  int level_ancestor(int u, int k) const {
    while (k > 0) {
      int h = head_[u];
      int d = dist_to_cycle_[u] - dist_to_cycle_[h];
      if (k <= d) return euler_[tin_[u] - k];
      k -= d + 1;
      u = to_[h];
    }
    return u;
  }

public:
  FunctionalGraph() = default;

  explicit FunctionalGraph(int n) : n_(n), to_(n, -1) { assert(n >= 0); }

  explicit FunctionalGraph(const std::vector<int> &to) { build(to); }

  void set_edge(int u, int v) {
    assert(0 <= u && u < n_);
    assert(0 <= v && v < n_);
    to_[u] = v;
    built_ = false;
  }

  void build(const std::vector<int> &to) {
    n_ = (int)to.size();
    to_ = to;
    build();
  }

  void build() {
    cycles_.clear();
    children_.assign(n_, {});
    cycle_id_.assign(n_, -1);
    cycle_pos_.assign(n_, -1);
    cycle_entry_.assign(n_, -1);
    dist_to_cycle_.assign(n_, 0);
    in_cycle_.assign(n_, 0);
    head_.assign(n_, 0);
    tin_.assign(n_, 0);
    tout_.assign(n_, 0);
    euler_.assign(n_, 0);

    if (n_ == 0) {
      built_ = true;
      return;
    }

    std::vector<int> indeg(n_, 0);
    for (int u = 0; u < n_; ++u) {
      assert(0 <= to_[u] && to_[u] < n_);
      ++indeg[to_[u]];
    }

    std::queue<int> q;
    for (int u = 0; u < n_; ++u) {
      if (indeg[u] == 0) q.push(u);
    }

    std::vector<int> tree_order;
    tree_order.reserve(n_);
    while (!q.empty()) {
      int u = q.front();
      q.pop();
      tree_order.push_back(u);
      int p = to_[u];
      if (--indeg[p] == 0) q.push(p);
    }

    for (int i = 0; i < n_; ++i) {
      if (indeg[i] == 0) continue;
      int cid = (int)cycles_.size();
      std::vector<int> cyc;
      int x = i;
      while (indeg[x] > 0) {
        indeg[x] = 0;
        cyc.push_back(x);
        x = to_[x];
      }
      int len = (int)cyc.size();
      for (int pos = 0; pos < len; ++pos) {
        int v = cyc[pos];
        in_cycle_[v] = 1;
        cycle_id_[v] = cid;
        cycle_pos_[v] = pos;
        cycle_entry_[v] = v;
        dist_to_cycle_[v] = 0;
      }
      cycles_.push_back(std::move(cyc));
    }

    for (int u : tree_order) {
      children_[to_[u]].push_back(u);
    }
    for (int i = (int)tree_order.size() - 1; i >= 0; --i) {
      int u = tree_order[i];
      int p = to_[u];
      cycle_id_[u] = cycle_id_[p];
      cycle_entry_[u] = cycle_entry_[p];
      dist_to_cycle_[u] = dist_to_cycle_[p] + 1;
    }

    std::vector<int> sz(n_, 1), heavy(n_, -1);
    for (int u : tree_order) {
      int p = to_[u];
      sz[p] += sz[u];
      if (heavy[p] == -1 || sz[u] > sz[heavy[p]]) {
        heavy[p] = u;
      }
    }

    int timer = 0;
    std::vector<int> st;
    st.reserve(n_);
    for (int r = 0; r < n_; ++r) {
      if (!in_cycle_[r]) continue;
      st.push_back(r);
      while (!st.empty()) {
        int x = st.back();
        st.pop_back();
        if (x >= 0) {
          int u = x;
          head_[u] = (u == r || u != heavy[to_[u]]) ? u : head_[to_[u]];
          tin_[u] = timer;
          euler_[timer++] = u;
          st.push_back(~u);
          for (int c : children_[u]) {
            if (c != heavy[u]) st.push_back(c);
          }
          if (heavy[u] != -1) st.push_back(heavy[u]);
        } else {
          int u = ~x;
          tout_[u] = timer;
        }
      }
    }

    built_ = true;
  }

  int size() const { return n_; }

  int next(int v) const {
    assert(0 <= v && v < n_);
    return to_[v];
  }

  int jump(int v, long long k) const {
    assert(built_);
    assert(0 <= v && v < n_);
    assert(k >= 0);
    if (k <= dist_to_cycle_[v]) return level_ancestor(v, (int)k);
    k -= dist_to_cycle_[v];
    int entry = cycle_entry_[v];
    int len = (int)cycles_[cycle_id_[v]].size();
    int pos = (cycle_pos_[entry] + (int)(k % len)) % len;
    return cycles_[cycle_id_[v]][pos];
  }

  int dist(int u, int v) const {
    assert(built_);
    assert(0 <= u && u < n_);
    assert(0 <= v && v < n_);
    if (cycle_id_[u] != cycle_id_[v]) return -1;
    if (!in_cycle_[v]) {
      if (tin_[v] <= tin_[u] && tin_[u] < tout_[v]) {
        return dist_to_cycle_[u] - dist_to_cycle_[v];
      }
      return -1;
    }
    int len = (int)cycles_[cycle_id_[u]].size();
    int e_u = cycle_entry_[u];
    int cyc_d = (cycle_pos_[v] - cycle_pos_[e_u] + len) % len;
    return dist_to_cycle_[u] + cyc_d;
  }

  bool in_cycle(int v) const {
    assert(built_);
    assert(0 <= v && v < n_);
    return in_cycle_[v] != 0;
  }

  int cycle_id(int v) const {
    assert(built_);
    assert(0 <= v && v < n_);
    return cycle_id_[v];
  }

  int cycle_len(int v) const {
    assert(built_);
    assert(0 <= v && v < n_);
    return (int)cycles_[cycle_id_[v]].size();
  }

  int cycle_pos(int v) const {
    assert(built_);
    assert(0 <= v && v < n_);
    return cycle_pos_[v];
  }

  int cycle_entry(int v) const {
    assert(built_);
    assert(0 <= v && v < n_);
    return cycle_entry_[v];
  }

  int dist_to_cycle(int v) const {
    assert(built_);
    assert(0 <= v && v < n_);
    return dist_to_cycle_[v];
  }

  int cycle_count() const {
    assert(built_);
    return (int)cycles_.size();
  }

  const std::vector<std::vector<int>> &cycles() const {
    assert(built_);
    return cycles_;
  }

  const std::vector<int> &cycle(int cid) const {
    assert(built_);
    assert(0 <= cid && cid < (int)cycles_.size());
    return cycles_[cid];
  }

  const std::vector<int> &children(int v) const {
    assert(built_);
    assert(0 <= v && v < n_);
    return children_[v];
  }
};

template <class S, S (*op)(S, S), S (*e)()> struct MonoidFunctionalGraph {
private:
  int n_ = 0;
  bool built_ = false;
  std::vector<int> to_;
  std::vector<S> val_;
  mutable std::vector<std::vector<int>> nxt_;
  mutable std::vector<std::vector<S>> agg_;

  void ensure_levels(long long k) const {
    if (k <= 0 || n_ == 0) return;
    int need = 64 - __builtin_clzll(static_cast<unsigned long long>(k));
    if (need <= (int)nxt_.size()) return;
    int cur_sz = (int)nxt_.size();
    nxt_.resize(need);
    agg_.resize(need);
    for (int d = cur_sz; d < need; ++d) {
      nxt_[d].resize(n_);
      agg_[d].resize(n_);
      for (int v = 0; v < n_; ++v) {
        int mid = nxt_[d - 1][v];
        nxt_[d][v] = nxt_[d - 1][mid];
        agg_[d][v] = op(agg_[d - 1][v], agg_[d - 1][mid]);
      }
    }
  }

public:
  MonoidFunctionalGraph() = default;

  explicit MonoidFunctionalGraph(int n)
      : n_(n), to_(n, -1), val_(n, e()) {
    assert(n >= 0);
  }

  MonoidFunctionalGraph(const std::vector<int> &to, const std::vector<S> &val,
                        long long max_k = 0) {
    build(to, val, max_k);
  }

  void set_edge(int u, int v, S w) {
    assert(0 <= u && u < n_);
    assert(0 <= v && v < n_);
    to_[u] = v;
    val_[u] = std::move(w);
    built_ = false;
  }

  void build(const std::vector<int> &to, const std::vector<S> &val,
             long long max_k = 0) {
    assert(to.size() == val.size());
    n_ = (int)to.size();
    to_ = to;
    val_ = val;
    build(max_k);
  }

  void build(long long max_k = 0) {
    assert(max_k >= 0);
    nxt_.clear();
    agg_.clear();
    for (int u = 0; u < n_; ++u) {
      assert(0 <= to_[u] && to_[u] < n_);
    }
    if (n_ > 0) {
      nxt_.push_back(to_);
      agg_.push_back(val_);
    }
    built_ = true;
    ensure_levels(max_k);
  }

  int size() const { return n_; }

  int next(int v) const {
    assert(0 <= v && v < n_);
    return to_[v];
  }

  S value(int v) const {
    assert(0 <= v && v < n_);
    return val_[v];
  }

  std::pair<int, S> jump_prod(int v, long long k) const {
    assert(built_);
    assert(0 <= v && v < n_);
    assert(k >= 0);
    ensure_levels(k);
    S acc = e();
    int cur = v;
    for (int d = 0; k > 0; ++d, k >>= 1) {
      if (k & 1LL) {
        acc = op(acc, agg_[d][cur]);
        cur = nxt_[d][cur];
      }
    }
    return {cur, acc};
  }

  int jump(int v, long long k) const { return jump_prod(v, k).first; }

  S prod(int v, long long k) const { return jump_prod(v, k).second; }

  template <typename Pred>
  long long max_steps(int v, const Pred &pred,
                      long long max_k = (1LL << 60)) const {
    assert(built_);
    assert(0 <= v && v < n_);
    assert(max_k >= 0);
    assert(pred(e()));
    if (max_k == 0) return 0;
    ensure_levels(max_k);
    S acc = e();
    int cur = v;
    long long steps = 0;
    int top = std::min((int)nxt_.size() - 1, 62);
    for (int d = top; d >= 0; --d) {
      long long step = 1LL << d;
      if (step > max_k - steps) continue;
      S next_acc = op(acc, agg_[d][cur]);
      if (pred(next_acc)) {
        acc = std::move(next_acc);
        cur = nxt_[d][cur];
        steps += step;
      }
    }
    return steps;
  }
};
