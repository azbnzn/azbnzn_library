#pragma once
#include <cstddef>
#include <utility>
#include <vector>

// ============================================================================
// Cartesian Tree (非再帰・単調スタック O(N))
// ============================================================================
// ・is_min = true  : Min-Heap 条件 (a[parent] <= a[child])
// ・is_min = false : Max-Heap 条件 (a[parent] >= a[child])
// ・タイブレーク   : 小さい添字が上 (浅い)
// ・range[i]       : 頂点 i の部分木が覆う半開区間 [l, r)
//                    (= タイブレーク込みで a[i] が最小/最大となる極大区間)
// ============================================================================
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
