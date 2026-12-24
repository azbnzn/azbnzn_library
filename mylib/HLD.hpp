#pragma once
#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>

// ============================================================================
// Heavy-Light Decomposition (HLD)
// ============================================================================
// ・Algo/1.cpp と同じ方針 (id / head / par / depth / sub) に基づいた HLD ライブラリ。
// ・訪問順配列は EulerTour.hpp に合わせて `tour` (tour[id[v]] == v)。
// ・非再帰 (反復) 構築のため N = 5e5 の一直線木でもスタックオーバーフローしません。
// ・非連結な森にも対応 (lca / dist / jump は異なる連結成分なら -1 を返す)。
// ・頂点属性 (edge = false) / 辺属性 (edge = true) の両対応。
// ・可換パスクエリ (for_each_path) だけでなく、非可換パスクエリ (path_query_ranges /
//   for_each_path_ordered) にも対応。
//
// 使用例 (Algo/1.cpp 型の非可換パス合成):
//   HLD hld(n);
//   for (auto [u, v] : edges) hld.add_edge(u, v);
//   hld.build(0);
//   auto [up, down] = hld.path_query_ranges(u, v);
//   // up   : u -> lca (lca除く) の区間列 [l, r) (各区間内は HLD 昇順 = 上→下)
//   // down : lca -> v (edge=true なら lca除く) の区間列 [l, r) (上→下順)
// ============================================================================

struct HLD {
private:
  int n_ = 0;
  bool built_ = false;
  std::vector<std::vector<int>> g_;
  std::vector<int> heavy_;
  std::vector<int> comp_root_;

  void build_component(int r, int &timer) {
    // Pass 1: iterative traversal to determine par, depth, comp_root_, order
    std::vector<int> order;
    order.push_back(r);
    par[r] = -1;
    depth[r] = 0;
    comp_root_[r] = r;

    for (std::size_t idx = 0; idx < order.size(); ++idx) {
      int u = order[idx];
      for (int v : g_[u]) {
        if (v == par[u]) continue;
        par[v] = u;
        depth[v] = depth[u] + 1;
        comp_root_[v] = r;
        order.push_back(v);
      }
    }

    // Reverse sweep to compute subtree sizes and heavy child
    for (int idx = static_cast<int>(order.size()) - 1; idx >= 0; --idx) {
      int u = order[idx];
      int best_sz = -1;
      sub[u] = 1;
      heavy_[u] = -1;
      for (int v : g_[u]) {
        if (v == par[u]) continue;
        sub[u] += sub[v];
        if (sub[v] > best_sz) {
          best_sz = sub[v];
          heavy_[u] = v;
        }
      }
    }

    // Pass 2: iterative heavy-first DFS to assign id, tour, head, out
    std::vector<std::pair<int, int>> st;
    st.push_back({r, r});
    while (!st.empty()) {
      auto [u, h] = st.back();
      st.pop_back();
      id[u] = timer;
      tour[timer] = u;
      head[u] = h;
      out[u] = timer + sub[u];
      ++timer;

      for (int v : g_[u]) {
        if (v == par[u] || v == heavy_[u]) continue;
        st.push_back({v, v});
      }
      if (heavy_[u] != -1) {
        st.push_back({heavy_[u], h});
      }
    }
  }

public:
  std::vector<int> tour;  // HLD訪問順の頂点列 (tour[id[v]] == v)
  std::vector<int> id;    // 頂点 v の HLD インデックス [0, n)
  std::vector<int> out;   // 部分木 v の終端 (半開区間 [id[v], out[v]))
  std::vector<int> head;  // heavy path の先頭頂点
  std::vector<int> par;   // 親頂点 (根は -1)
  std::vector<int> depth; // 深さ (根は 0)
  std::vector<int> sub;   // 部分木サイズ

  HLD() = default;

  explicit HLD(int n) : n_(n), g_(n) {
    assert(n >= 0);
  }

  explicit HLD(const std::vector<std::vector<int>> &adj, int root = 0)
      : n_(static_cast<int>(adj.size())), g_(adj) {
    build(root);
  }

  void add_edge(int u, int v) {
    assert(0 <= u && u < n_ && 0 <= v && v < n_);
    g_[u].push_back(v);
    g_[v].push_back(u);
    built_ = false;
  }

  void build(int root = 0) {
    tour.assign(n_, 0);
    id.assign(n_, 0);
    out.assign(n_, 0);
    head.assign(n_, 0);
    par.assign(n_, -1);
    depth.assign(n_, 0);
    sub.assign(n_, 1);
    heavy_.assign(n_, -1);
    comp_root_.assign(n_, -1);

    if (n_ == 0) {
      built_ = true;
      return;
    }

    assert(0 <= root && root < n_);
    int timer = 0;
    build_component(root, timer);
    for (int v = 0; v < n_; ++v) {
      if (comp_root_[v] == -1) {
        build_component(v, timer);
      }
    }
    built_ = true;
  }

  int size() const { return n_; }

  // 2頂点の最小共通祖先 (異なる連結成分なら -1)
  int lca(int u, int v) const {
    assert(built_);
    assert(0 <= u && u < n_ && 0 <= v && v < n_);
    if (comp_root_[u] != comp_root_[v]) return -1;
    while (head[u] != head[v]) {
      if (id[u] < id[v]) {
        v = par[head[v]];
      } else {
        u = par[head[u]];
      }
    }
    return (id[u] < id[v]) ? u : v;
  }

  // 2頂点間の辺数 (異なる連結成分なら -1)
  int dist(int u, int v) const {
    int l = lca(u, v);
    if (l == -1) return -1;
    return depth[u] + depth[v] - 2 * depth[l];
  }

  // anc が v の祖先 (anc == v を含む) か判定
  bool is_ancestor(int anc, int v) const {
    assert(built_);
    assert(0 <= anc && anc < n_ && 0 <= v && v < n_);
    return id[anc] <= id[v] && id[v] < out[anc];
  }

  // v から k 個上の祖先 (範囲外なら -1)
  int la(int v, int k) const {
    assert(built_);
    assert(0 <= v && v < n_);
    if (k < 0 || k > depth[v]) return -1;
    while (v != -1) {
      int h = head[v];
      int step = id[v] - id[h];
      if (k <= step) return tour[id[v] - k];
      k -= step + 1;
      v = par[h];
    }
    return -1;
  }

  // パス u -> v 上で u から k 番目の頂点 (0-indexed、範囲外/非連結なら -1)
  int jump(int u, int v, int k) const {
    int l = lca(u, v);
    if (l == -1 || k < 0) return -1;
    int d1 = depth[u] - depth[l];
    if (k <= d1) return la(u, k);
    int d2 = depth[v] - depth[l];
    if (k <= d1 + d2) return la(v, d1 + d2 - k);
    return -1;
  }

  // 部分木 u の半開区間 [l, r) (edge = true なら根 u を除く [id[u] + 1, out[u]))
  std::pair<int, int> subtree_range(int u, bool edge = false) const {
    assert(built_);
    assert(0 <= u && u < n_);
    return {id[u] + (edge ? 1 : 0), out[u]};
  }

  // 隣接する 2 頂点 (u, v) を結ぶ辺に対応する HLD インデックスを返す
  int edge_id(int u, int v) const {
    assert(built_);
    assert(0 <= u && u < n_ && 0 <= v && v < n_);
    assert(par[u] == v || par[v] == u);
    return (par[u] == v) ? id[u] : id[v];
  }

  // 可換なパスクエリ/更新用: パス u-v を覆う半開区間 [l, r) (l < r) ごとに f(l, r) を呼ぶ
  template <class F>
  void for_each_path(int u, int v, F &&f, bool edge = false) const {
    assert(built_);
    assert(0 <= u && u < n_ && 0 <= v && v < n_);
    assert(comp_root_[u] == comp_root_[v]);
    while (head[u] != head[v]) {
      if (id[u] < id[v]) {
        f(id[head[v]], id[v] + 1);
        v = par[head[v]];
      } else {
        f(id[head[u]], id[u] + 1);
        u = par[head[u]];
      }
    }
    if (id[u] > id[v]) std::swap(u, v);
    int l = id[u] + (edge ? 1 : 0);
    int r = id[v] + 1;
    if (l < r) f(l, r);
  }

  // 非可換パスクエリ用: {up_segs, down_segs} を返す
  // - up_segs   : u -> lca (lca除く) の順に並んだ区間 [l, r) (各区間内は HLD 昇順 = 上→下)
  // - down_segs : lca -> v (edge=true なら lca除く) の順に並んだ区間 [l, r) (各区間内は HLD 昇順 = 上→下)
  std::pair<std::vector<std::pair<int, int>>, std::vector<std::pair<int, int>>>
  path_query_ranges(int u, int v, bool edge = false) const {
    int l = lca(u, v);
    assert(l != -1);

    std::vector<std::pair<int, int>> up_segs;
    std::vector<std::pair<int, int>> down_segs;

    while (depth[head[u]] > depth[l]) {
      up_segs.push_back({id[head[u]], id[u] + 1});
      u = par[head[u]];
    }
    if (u != l) {
      up_segs.push_back({id[l] + 1, id[u] + 1});
    }

    while (depth[head[v]] > depth[l]) {
      down_segs.push_back({id[head[v]], id[v] + 1});
      v = par[head[v]];
    }
    if (edge) {
      if (v != l) {
        down_segs.push_back({id[l] + 1, id[v] + 1});
      }
    } else {
      down_segs.push_back({id[l], id[v] + 1});
    }
    std::reverse(down_segs.begin(), down_segs.end());

    return {std::move(up_segs), std::move(down_segs)};
  }

  // 非可換パスクエリ用コールバック版
  // up_f(l, r) を u->lca 順、down_f(l, r) を lca->v 順で呼ぶ (各区間 [l, r) は HLD 昇順)
  template <class UpF, class DownF>
  void for_each_path_ordered(int u, int v, UpF &&up_f, DownF &&down_f,
                             bool edge = false) const {
    auto [up_segs, down_segs] = path_query_ranges(u, v, edge);
    for (auto [l, r] : up_segs) up_f(l, r);
    for (auto [l, r] : down_segs) down_f(l, r);
  }
};
