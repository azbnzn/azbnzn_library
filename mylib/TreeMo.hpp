#pragma once
#include <algorithm>
#include <cassert>
#include <cmath>
#include <utility>
#include <vector>

struct TreeMo {
private:
  struct Edge {
    int to, id;
  };
  struct RawQuery {
    int u, v;
  };
  struct MoQuery {
    int l, r, extra, id;
  };

  int n_ = 0;
  int edge_cnt_ = 0;
  int root_ = 0;
  int bucket_size_ = -1;
  bool built_ = false;
  std::vector<std::vector<Edge>> adj_;
  std::vector<int> parent_, depth_, sz_, heavy_, head_, parent_edge_, in_, out_,
      tour_;
  std::vector<RawQuery> queries_;

  template <typename Toggle, typename Out>
  void run_impl(std::vector<MoQuery> &mq, const Toggle &toggle, const Out &out) {
    int q = (int)mq.size();
    if (q == 0) return;

    int tour_len = 2 * n_;
    int bs = bucket_size_;
    if (bs <= 0) {
      bs = std::max(1, (int)(tour_len / std::max(1.0, std::sqrt(q * 2.0 / 3.0))));
    }

    std::sort(mq.begin(), mq.end(), [&](const MoQuery &a, const MoQuery &b) {
      int ab = a.l / bs, bb = b.l / bs;
      if (ab != bb) return ab < bb;
      return (ab & 1) ? (a.r > b.r) : (a.r < b.r);
    });

    int cur_l = 0, cur_r = 0;
    for (const auto &qry : mq) {
      while (cur_l > qry.l) toggle(tour_[--cur_l]);
      while (cur_r < qry.r) toggle(tour_[cur_r++]);
      while (cur_l < qry.l) toggle(tour_[cur_l++]);
      while (cur_r > qry.r) toggle(tour_[--cur_r]);
      if (qry.extra != -1) toggle(qry.extra);
      out(qry.id);
      if (qry.extra != -1) toggle(qry.extra);
    }
  }

public:
  TreeMo() = default;

  explicit TreeMo(int n, int bucket_size = -1)
      : n_(n), bucket_size_(bucket_size) {
    assert(n >= 0);
    adj_.resize(n);
  }

  int add_edge(int u, int v) {
    assert(0 <= u && u < n_);
    assert(0 <= v && v < n_);
    assert(u != v);
    int id = edge_cnt_++;
    adj_[u].push_back({v, id});
    adj_[v].push_back({u, id});
    built_ = false;
    return id;
  }

  void build(int root = 0) {
    if (n_ == 0) {
      built_ = true;
      return;
    }
    assert(0 <= root && root < n_);
    assert(edge_cnt_ == n_ - 1);
    root_ = root;

    parent_.assign(n_, -1);
    depth_.assign(n_, 0);
    parent_edge_.assign(n_, -1);
    sz_.assign(n_, 1);
    heavy_.assign(n_, -1);
    head_.assign(n_, root_);
    in_.assign(n_, 0);
    out_.assign(n_, 0);
    tour_.assign(2 * n_, 0);

    std::vector<int> order;
    order.reserve(n_);
    std::vector<int> st;
    st.reserve(n_);
    st.push_back(root_);
    while (!st.empty()) {
      int u = st.back();
      st.pop_back();
      order.push_back(u);
      for (const auto &e : adj_[u]) {
        if (e.to == parent_[u]) continue;
        parent_[e.to] = u;
        depth_[e.to] = depth_[u] + 1;
        parent_edge_[e.to] = e.id;
        st.push_back(e.to);
      }
    }
    assert((int)order.size() == n_);

    for (int i = n_ - 1; i >= 1; --i) {
      int u = order[i];
      int p = parent_[u];
      sz_[p] += sz_[u];
      if (heavy_[p] == -1 || sz_[u] > sz_[heavy_[p]]) {
        heavy_[p] = u;
      }
    }

    int timer = 0;
    st.push_back(root_);
    while (!st.empty()) {
      int x = st.back();
      st.pop_back();
      if (x >= 0) {
        int u = x;
        head_[u] =
            (u == root_ || u != heavy_[parent_[u]]) ? u : head_[parent_[u]];
        in_[u] = timer;
        tour_[timer++] = u;
        st.push_back(~u);
        for (const auto &e : adj_[u]) {
          if (e.to != parent_[u] && e.to != heavy_[u]) st.push_back(e.to);
        }
        if (heavy_[u] != -1) st.push_back(heavy_[u]);
      } else {
        int u = ~x;
        out_[u] = timer;
        tour_[timer++] = u;
      }
    }
    built_ = true;
  }

  int size() const { return n_; }

  int lca(int u, int v) const {
    assert(built_);
    assert(0 <= u && u < n_);
    assert(0 <= v && v < n_);
    while (head_[u] != head_[v]) {
      if (depth_[head_[u]] < depth_[head_[v]]) std::swap(u, v);
      u = parent_[head_[u]];
    }
    return depth_[u] < depth_[v] ? u : v;
  }

  void add_query(int u, int v) {
    assert(0 <= u && u < n_);
    assert(0 <= v && v < n_);
    queries_.push_back({u, v});
  }

  void clear_queries() { queries_.clear(); }

  template <typename Add, typename Del, typename Out>
  void run_vertex(const Add &add, const Del &del, const Out &out) {
    assert(built_);
    int q = (int)queries_.size();
    if (q == 0) return;

    std::vector<MoQuery> mq;
    mq.reserve(q);
    for (int id = 0; id < q; ++id) {
      int u = queries_[id].u;
      int v = queries_[id].v;
      if (in_[u] > in_[v]) std::swap(u, v);
      int w = lca(u, v);
      if (w == u) {
        mq.push_back({in_[u], in_[v] + 1, -1, id});
      } else {
        mq.push_back({out_[u], in_[v] + 1, w, id});
      }
    }

    std::vector<unsigned char> used(n_, 0);
    auto toggle = [&](int v) {
      used[v] ^= 1;
      if (used[v]) add(v);
      else del(v);
    };
    run_impl(mq, toggle, out);
  }

  template <typename Add, typename Del, typename Out>
  void run_edge(const Add &add, const Del &del, const Out &out) {
    assert(built_);
    int q = (int)queries_.size();
    if (q == 0) return;

    std::vector<MoQuery> mq;
    mq.reserve(q);
    for (int id = 0; id < q; ++id) {
      int u = queries_[id].u;
      int v = queries_[id].v;
      if (in_[u] > in_[v]) std::swap(u, v);
      int w = lca(u, v);
      if (w == u) {
        mq.push_back({in_[u] + 1, in_[v] + 1, -1, id});
      } else {
        mq.push_back({out_[u], in_[v] + 1, -1, id});
      }
    }

    std::vector<unsigned char> used(n_, 0);
    auto toggle = [&](int v) {
      int eid = parent_edge_[v];
      if (eid == -1) return;
      used[v] ^= 1;
      if (used[v]) add(eid);
      else del(eid);
    };
    run_impl(mq, toggle, out);
  }
};
