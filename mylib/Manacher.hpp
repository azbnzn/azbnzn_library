#pragma once
#include <algorithm>
#include <cassert>
#include <string>
#include <utility>
#include <vector>

struct Manacher {
private:
  int n_ = 0;
  std::vector<int> rad_;

  template <typename Seq> void build_impl(const Seq &s) {
    n_ = (int)s.size();
    int m = 2 * n_ + 1;
    rad_.assign(m, 0);
    auto eq = [&](int p, int q) -> bool {
      if ((p & 1) != (q & 1)) return false;
      if ((p & 1) == 0) return true;
      return s[p >> 1] == s[q >> 1];
    };
    int i = 0, j = 0;
    while (i < m) {
      while (i - j >= 0 && i + j < m && eq(i - j, i + j)) ++j;
      rad_[i] = j - 1;
      int k = 1;
      while (i - k >= 0 && k + rad_[i - k] < j - 1) {
        rad_[i + k] = rad_[i - k];
        ++k;
      }
      i += k;
      j -= k;
      if (j < 0) j = 0;
    }
  }

public:
  Manacher() = default;
  explicit Manacher(const std::string &s) { build(s); }
  template <typename T> explicit Manacher(const std::vector<T> &v) { build(v); }

  void build(const std::string &s) { build_impl(s); }
  template <typename T> void build(const std::vector<T> &v) { build_impl(v); }

  int size() const { return n_; }

  bool is_palindrome(int l, int r) const {
    assert(0 <= l && l <= r && r <= n_);
    return rad_[l + r] >= r - l;
  }

  // Returns k >= 1 such that longest odd palindrome centered at i has length 2k - 1
  int odd_radius(int i) const {
    assert(0 <= i && i < n_);
    return (rad_[2 * i + 1] + 1) / 2;
  }

  // Returns k >= 0 such that longest even palindrome centered between i-1 and i has length 2k
  int even_radius(int i) const {
    assert(0 <= i && i <= n_);
    return rad_[2 * i] / 2;
  }

  // Longest odd palindrome centered at i as half-open [l, r)
  std::pair<int, int> odd_range(int i) const {
    int k = odd_radius(i);
    return {i - k + 1, i + k};
  }

  // Longest even palindrome centered between i-1 and i as half-open [l, r)
  std::pair<int, int> even_range(int i) const {
    int k = even_radius(i);
    return {i - k, i + k};
  }

  // Longest palindrome as half-open [l, r)
  std::pair<int, int> longest_palindrome() const {
    if (n_ == 0) return {0, 0};
    int best_c = 1;
    for (int c = 0; c <= 2 * n_; ++c) {
      if (rad_[c] > rad_[best_c]) best_c = c;
    }
    int l = (best_c - rad_[best_c]) / 2;
    return {l, l + rad_[best_c]};
  }

  // Total number of non-empty palindromic substrings
  long long count_palindromes() const {
    long long ans = 0;
    for (int c = 1; c < 2 * n_; ++c) {
      ans += (rad_[c] + 1) / 2;
    }
    return ans;
  }

  // res[i] = max length of a palindrome starting at index i
  std::vector<int> max_len_starting_at() const {
    std::vector<int> res(n_, n_ > 0 ? 1 : 0);
    for (int c = 1; c < 2 * n_; ++c) {
      if (rad_[c] <= 0) continue;
      int l = (c - rad_[c]) / 2;
      if (rad_[c] > res[l]) res[l] = rad_[c];
    }
    for (int i = 1; i < n_; ++i) {
      if (res[i - 1] - 2 > res[i]) res[i] = res[i - 1] - 2;
    }
    return res;
  }

  // res[i] = max length of a palindrome ending at index i (inclusive)
  std::vector<int> max_len_ending_at() const {
    std::vector<int> res(n_, n_ > 0 ? 1 : 0);
    for (int c = 1; c < 2 * n_; ++c) {
      if (rad_[c] <= 0) continue;
      int r = (c + rad_[c]) / 2 - 1;
      if (rad_[c] > res[r]) res[r] = rad_[c];
    }
    for (int i = n_ - 2; i >= 0; --i) {
      if (res[i + 1] - 2 > res[i]) res[i] = res[i + 1] - 2;
    }
    return res;
  }
};
