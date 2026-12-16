#pragma once
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <map>
#include <string>
#include <tuple>
#include <type_traits>
#include <utility>
#include <vector>

template <int SIGMA = 26, char BASE = 'a'> struct SuffixAutomaton {
  static_assert(SIGMA > 0);

private:
  struct State {
    int len = 0;
    int link = -1;
    int first_pos = -1;
    bool is_clone = false;
    std::array<int, SIGMA> next;
    State() { next.fill(-1); }
  };

  int last_ = 0;
  long long n_ = 0;
  long long distinct_ = 0;
  std::vector<State> st_;

  mutable bool occ_ready_ = false;
  mutable bool topo_ready_ = false;
  mutable bool sub_ready_ = false;
  mutable std::vector<int> topo_cache_;
  mutable std::vector<long long> occ_cache_;
  mutable std::vector<long long> sub_dp_;

  static int to_idx(char c) {
    return static_cast<int>(static_cast<unsigned char>(c)) -
           static_cast<int>(static_cast<unsigned char>(BASE));
  }

  void invalidate_caches() {
    occ_ready_ = false;
    topo_ready_ = false;
    sub_ready_ = false;
  }

  void build_topo() const {
    if (topo_ready_) return;
    int sz = (int)st_.size();
    int max_len = 0;
    for (int i = 0; i < sz; ++i) {
      if (st_[i].len > max_len) max_len = st_[i].len;
    }
    std::vector<int> cnt(max_len + 1, 0);
    for (int i = 0; i < sz; ++i) ++cnt[st_[i].len];
    for (int i = 1; i <= max_len; ++i) cnt[i] += cnt[i - 1];
    topo_cache_.resize(sz);
    for (int i = sz - 1; i >= 0; --i) {
      topo_cache_[--cnt[st_[i].len]] = i;
    }
    topo_ready_ = true;
  }

  void build_occ() const {
    if (occ_ready_) return;
    build_topo();
    int sz = (int)st_.size();
    occ_cache_.assign(sz, 0);
    for (int i = 1; i < sz; ++i) {
      if (!st_[i].is_clone) occ_cache_[i] = 1;
    }
    for (int i = sz - 1; i >= 1; --i) {
      int v = topo_cache_[i];
      if (st_[v].link >= 0) occ_cache_[st_[v].link] += occ_cache_[v];
    }
    occ_ready_ = true;
  }

  void build_sub_dp() const {
    if (sub_ready_) return;
    build_topo();
    int sz = (int)st_.size();
    sub_dp_.assign(sz, 1);
    for (int i = sz - 1; i >= 0; --i) {
      int v = topo_cache_[i];
      for (int c = 0; c < SIGMA; ++c) {
        int to = st_[v].next[c];
        if (to != -1) sub_dp_[v] += sub_dp_[to];
      }
    }
    sub_ready_ = true;
  }

  std::pair<int, int> walk(const std::string &p) const {
    int v = 0;
    int len = 0;
    for (char ch : p) {
      int c = to_idx(ch);
      if (c < 0 || c >= SIGMA) return {-1, len};
      int nxt = st_[v].next[c];
      if (nxt == -1) return {-1, len};
      v = nxt;
      ++len;
    }
    return {v, len};
  }

public:
  SuffixAutomaton() { clear(); }

  explicit SuffixAutomaton(const std::string &s) {
    clear();
    reserve((int)s.size());
    extend(s);
  }

  void clear() {
    st_.clear();
    st_.emplace_back();
    st_[0].is_clone = true;
    last_ = 0;
    n_ = 0;
    distinct_ = 0;
    invalidate_caches();
  }

  void reserve(int n) {
    if (n > 0) st_.reserve(2ULL * n + 2);
  }

  int extend(char ch) {
    int c = to_idx(ch);
    assert(0 <= c && c < SIGMA);

    int cur = (int)st_.size();
    st_.emplace_back();
    st_[cur].len = st_[last_].len + 1;
    st_[cur].first_pos = (int)n_;
    ++n_;

    int p = last_;
    while (p != -1 && st_[p].next[c] == -1) {
      st_[p].next[c] = cur;
      p = st_[p].link;
    }

    if (p == -1) {
      st_[cur].link = 0;
    } else {
      int q = st_[p].next[c];
      if (st_[p].len + 1 == st_[q].len) {
        st_[cur].link = q;
      } else {
        State cloned = st_[q];
        cloned.len = st_[p].len + 1;
        cloned.is_clone = true;
        int clone = (int)st_.size();
        st_.push_back(std::move(cloned));
        while (p != -1 && st_[p].next[c] == q) {
          st_[p].next[c] = clone;
          p = st_[p].link;
        }
        st_[q].link = clone;
        st_[cur].link = clone;
      }
    }

    distinct_ += st_[cur].len - st_[st_[cur].link].len;
    last_ = cur;
    invalidate_caches();
    return cur;
  }

  void extend(const std::string &s) {
    for (char c : s) extend(c);
  }

  long long length() const { return n_; }

  int state_count() const { return (int)st_.size(); }

  long long distinct_substrings() const { return distinct_; }

  bool contains(const std::string &p) const { return walk(p).first != -1; }

  long long count_occurrences(const std::string &p) const {
    auto [v, len] = walk(p);
    if (v == -1) return 0;
    if (len == 0) return n_ + 1;
    build_occ();
    return occ_cache_[v];
  }

  int first_occurrence(const std::string &p) const {
    auto [v, len] = walk(p);
    if (v == -1) return -1;
    if (len == 0) return 0;
    return st_[v].first_pos - len + 1;
  }

  std::tuple<int, int, int> longest_common_substring(const std::string &t) const {
    int v = 0;
    int l = 0;
    int best_len = 0;
    int best_state = 0;
    int best_other_end = -1;
    int m = (int)t.size();
    for (int idx = 0; idx < m; ++idx) {
      int c = to_idx(t[idx]);
      if (c < 0 || c >= SIGMA) {
        v = 0;
        l = 0;
        continue;
      }
      while (v != 0 && st_[v].next[c] == -1) {
        v = st_[v].link;
        l = st_[v].len;
      }
      if (st_[v].next[c] != -1) {
        v = st_[v].next[c];
        ++l;
      }
      if (l > best_len) {
        best_len = l;
        best_state = v;
        best_other_end = idx;
      }
    }
    if (best_len == 0) return {0, 0, 0};
    return {best_len, st_[best_state].first_pos - best_len + 1,
            best_other_end - best_len + 1};
  }

  std::string kth_distinct_substring(long long k) const {
    assert(1 <= k && k <= distinct_);
    build_sub_dp();
    std::string res;
    int v = 0;
    while (k > 0) {
      for (int c = 0; c < SIGMA; ++c) {
        int to = st_[v].next[c];
        if (to == -1) continue;
        if (k <= sub_dp_[to]) {
          res.push_back(static_cast<char>(
              static_cast<unsigned char>(BASE) + c));
          --k;
          v = to;
          break;
        }
        k -= sub_dp_[to];
      }
    }
    return res;
  }

  std::vector<std::vector<int>> suffix_link_tree() const {
    int sz = (int)st_.size();
    std::vector<std::vector<int>> g(sz);
    for (int i = 1; i < sz; ++i) {
      g[st_[i].link].push_back(i);
    }
    return g;
  }

  const std::vector<int> &topo_order() const {
    build_topo();
    return topo_cache_;
  }

  int state_len(int v) const {
    assert(0 <= v && v < (int)st_.size());
    return st_[v].len;
  }

  int state_min_len(int v) const {
    assert(0 <= v && v < (int)st_.size());
    if (v == 0) return 0;
    return st_[st_[v].link].len + 1;
  }

  int state_link(int v) const {
    assert(0 <= v && v < (int)st_.size());
    return st_[v].link;
  }

  long long state_occ(int v) const {
    assert(0 <= v && v < (int)st_.size());
    build_occ();
    return occ_cache_[v];
  }

  int state_first_pos(int v) const {
    assert(0 <= v && v < (int)st_.size());
    return st_[v].first_pos;
  }

  int state_next(int v, char ch) const {
    assert(0 <= v && v < (int)st_.size());
    int c = to_idx(ch);
    if (c < 0 || c >= SIGMA) return -1;
    return st_[v].next[c];
  }

  const std::array<int, SIGMA> &state_transitions(int v) const {
    assert(0 <= v && v < (int)st_.size());
    return st_[v].next;
  }
};

template <typename T = char> struct MapSuffixAutomaton {
private:
  struct State {
    int len = 0;
    int link = -1;
    int first_pos = -1;
    bool is_clone = false;
    std::map<T, int> next;
  };

  int last_ = 0;
  long long n_ = 0;
  long long distinct_ = 0;
  std::vector<State> st_;

  mutable bool occ_ready_ = false;
  mutable bool topo_ready_ = false;
  mutable bool sub_ready_ = false;
  mutable std::vector<int> topo_cache_;
  mutable std::vector<long long> occ_cache_;
  mutable std::vector<long long> sub_dp_;

  void invalidate_caches() {
    occ_ready_ = false;
    topo_ready_ = false;
    sub_ready_ = false;
  }

  void build_topo() const {
    if (topo_ready_) return;
    int sz = (int)st_.size();
    int max_len = 0;
    for (int i = 0; i < sz; ++i) {
      if (st_[i].len > max_len) max_len = st_[i].len;
    }
    std::vector<int> cnt(max_len + 1, 0);
    for (int i = 0; i < sz; ++i) ++cnt[st_[i].len];
    for (int i = 1; i <= max_len; ++i) cnt[i] += cnt[i - 1];
    topo_cache_.resize(sz);
    for (int i = sz - 1; i >= 0; --i) {
      topo_cache_[--cnt[st_[i].len]] = i;
    }
    topo_ready_ = true;
  }

  void build_occ() const {
    if (occ_ready_) return;
    build_topo();
    int sz = (int)st_.size();
    occ_cache_.assign(sz, 0);
    for (int i = 1; i < sz; ++i) {
      if (!st_[i].is_clone) occ_cache_[i] = 1;
    }
    for (int i = sz - 1; i >= 1; --i) {
      int v = topo_cache_[i];
      if (st_[v].link >= 0) occ_cache_[st_[v].link] += occ_cache_[v];
    }
    occ_ready_ = true;
  }

  void build_sub_dp() const {
    if (sub_ready_) return;
    build_topo();
    int sz = (int)st_.size();
    sub_dp_.assign(sz, 1);
    for (int i = sz - 1; i >= 0; --i) {
      int v = topo_cache_[i];
      for (const auto &[ch, to] : st_[v].next) {
        (void)ch;
        sub_dp_[v] += sub_dp_[to];
      }
    }
    sub_ready_ = true;
  }

  template <typename Iter> std::pair<int, int> walk(Iter first, Iter last) const {
    int v = 0;
    int len = 0;
    for (auto it = first; it != last; ++it) {
      auto nxt = st_[v].next.find(*it);
      if (nxt == st_[v].next.end()) return {-1, len};
      v = nxt->second;
      ++len;
    }
    return {v, len};
  }

public:
  MapSuffixAutomaton() { clear(); }

  template <typename U = T, std::enable_if_t<std::is_same_v<U, char>, int> = 0>
  explicit MapSuffixAutomaton(const std::string &s) {
    clear();
    reserve((int)s.size());
    extend(s);
  }

  explicit MapSuffixAutomaton(const std::vector<T> &v) {
    clear();
    reserve((int)v.size());
    extend(v);
  }

  template <typename Iter> MapSuffixAutomaton(Iter first, Iter last) {
    clear();
    extend(first, last);
  }

  void clear() {
    st_.clear();
    st_.push_back(State{0, -1, -1, true, {}});
    last_ = 0;
    n_ = 0;
    distinct_ = 0;
    invalidate_caches();
  }

  void reserve(int n) {
    if (n > 0) st_.reserve(2ULL * n + 2);
  }

  int extend(const T &c) {
    int cur = (int)st_.size();
    st_.push_back(State{st_[last_].len + 1, -1, (int)n_, false, {}});
    ++n_;

    int p = last_;
    while (p != -1 && st_[p].next.find(c) == st_[p].next.end()) {
      st_[p].next[c] = cur;
      p = st_[p].link;
    }

    if (p == -1) {
      st_[cur].link = 0;
    } else {
      int q = st_[p].next[c];
      if (st_[p].len + 1 == st_[q].len) {
        st_[cur].link = q;
      } else {
        State cloned = st_[q];
        cloned.len = st_[p].len + 1;
        cloned.is_clone = true;
        int clone = (int)st_.size();
        st_.push_back(std::move(cloned));
        while (p != -1) {
          auto it = st_[p].next.find(c);
          if (it == st_[p].next.end() || it->second != q) break;
          it->second = clone;
          p = st_[p].link;
        }
        st_[q].link = clone;
        st_[cur].link = clone;
      }
    }

    distinct_ += st_[cur].len - st_[st_[cur].link].len;
    last_ = cur;
    invalidate_caches();
    return cur;
  }

  template <typename U = T, std::enable_if_t<std::is_same_v<U, char>, int> = 0>
  void extend(const std::string &s) {
    for (char c : s) extend(c);
  }

  void extend(const std::vector<T> &v) {
    for (const T &x : v) extend(x);
  }

  template <typename Iter> void extend(Iter first, Iter last) {
    for (auto it = first; it != last; ++it) extend(*it);
  }

  long long length() const { return n_; }

  int state_count() const { return (int)st_.size(); }

  long long distinct_substrings() const { return distinct_; }

  template <typename Iter> bool contains(Iter first, Iter last) const {
    return walk(first, last).first != -1;
  }

  template <typename U = T, std::enable_if_t<std::is_same_v<U, char>, int> = 0>
  bool contains(const std::string &p) const {
    return contains(p.begin(), p.end());
  }

  bool contains(const std::vector<T> &p) const {
    return contains(p.begin(), p.end());
  }

  template <typename Iter> long long count_occurrences(Iter first, Iter last) const {
    auto [v, len] = walk(first, last);
    if (v == -1) return 0;
    if (len == 0) return n_ + 1;
    build_occ();
    return occ_cache_[v];
  }

  template <typename U = T, std::enable_if_t<std::is_same_v<U, char>, int> = 0>
  long long count_occurrences(const std::string &p) const {
    return count_occurrences(p.begin(), p.end());
  }

  long long count_occurrences(const std::vector<T> &p) const {
    return count_occurrences(p.begin(), p.end());
  }

  template <typename Iter> int first_occurrence(Iter first, Iter last) const {
    auto [v, len] = walk(first, last);
    if (v == -1) return -1;
    if (len == 0) return 0;
    return st_[v].first_pos - len + 1;
  }

  template <typename U = T, std::enable_if_t<std::is_same_v<U, char>, int> = 0>
  int first_occurrence(const std::string &p) const {
    return first_occurrence(p.begin(), p.end());
  }

  int first_occurrence(const std::vector<T> &p) const {
    return first_occurrence(p.begin(), p.end());
  }

  template <typename Iter>
  std::tuple<int, int, int> longest_common_substring(Iter first, Iter last) const {
    int v = 0;
    int l = 0;
    int best_len = 0;
    int best_state = 0;
    int best_other_end = -1;
    int idx = 0;
    for (auto it = first; it != last; ++it, ++idx) {
      const T &c = *it;
      while (v != 0 && st_[v].next.find(c) == st_[v].next.end()) {
        v = st_[v].link;
        l = st_[v].len;
      }
      auto nxt = st_[v].next.find(c);
      if (nxt != st_[v].next.end()) {
        v = nxt->second;
        ++l;
      }
      if (l > best_len) {
        best_len = l;
        best_state = v;
        best_other_end = idx;
      }
    }
    if (best_len == 0) return {0, 0, 0};
    return {best_len, st_[best_state].first_pos - best_len + 1,
            best_other_end - best_len + 1};
  }

  template <typename U = T, std::enable_if_t<std::is_same_v<U, char>, int> = 0>
  std::tuple<int, int, int> longest_common_substring(const std::string &t) const {
    return longest_common_substring(t.begin(), t.end());
  }

  std::tuple<int, int, int> longest_common_substring(const std::vector<T> &t) const {
    return longest_common_substring(t.begin(), t.end());
  }

  std::vector<T> kth_distinct_substring_vec(long long k) const {
    assert(1 <= k && k <= distinct_);
    build_sub_dp();
    std::vector<T> res;
    int v = 0;
    while (k > 0) {
      for (const auto &[ch, to] : st_[v].next) {
        if (k <= sub_dp_[to]) {
          res.push_back(ch);
          --k;
          v = to;
          break;
        }
        k -= sub_dp_[to];
      }
    }
    return res;
  }

  template <typename U = T, std::enable_if_t<std::is_same_v<U, char>, int> = 0>
  std::string kth_distinct_substring(long long k) const {
    std::vector<char> vec = kth_distinct_substring_vec(k);
    return std::string(vec.begin(), vec.end());
  }

  std::vector<std::vector<int>> suffix_link_tree() const {
    int sz = (int)st_.size();
    std::vector<std::vector<int>> g(sz);
    for (int i = 1; i < sz; ++i) {
      g[st_[i].link].push_back(i);
    }
    return g;
  }

  const std::vector<int> &topo_order() const {
    build_topo();
    return topo_cache_;
  }

  int state_len(int v) const {
    assert(0 <= v && v < (int)st_.size());
    return st_[v].len;
  }

  int state_min_len(int v) const {
    assert(0 <= v && v < (int)st_.size());
    if (v == 0) return 0;
    return st_[st_[v].link].len + 1;
  }

  int state_link(int v) const {
    assert(0 <= v && v < (int)st_.size());
    return st_[v].link;
  }

  long long state_occ(int v) const {
    assert(0 <= v && v < (int)st_.size());
    build_occ();
    return occ_cache_[v];
  }

  int state_first_pos(int v) const {
    assert(0 <= v && v < (int)st_.size());
    return st_[v].first_pos;
  }

  int state_next(int v, const T &c) const {
    assert(0 <= v && v < (int)st_.size());
    auto it = st_[v].next.find(c);
    return it == st_[v].next.end() ? -1 : it->second;
  }

  const std::map<T, int> &state_transitions(int v) const {
    assert(0 <= v && v < (int)st_.size());
    return st_[v].next;
  }
};
