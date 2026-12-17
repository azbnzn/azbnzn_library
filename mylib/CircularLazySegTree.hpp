#pragma once
#include <algorithm>
#include <cassert>
#include <vector>

// 円環遅延評価セグメント木 (ACL lazy_segtree 完全互換テンプレート引数・非可換対応・O(1)回転シフト付き)
template <class S,
          S (*op)(S, S),
          S (*e)(),
          class F,
          S (*mapping)(F, S),
          F (*composition)(F, F),
          F (*id)()>
struct CircularLazySegTree {
private:
  int n_ = 0;
  int size_ = 1;
  int log_ = 0;
  int offset_ = 0; // 論理位置 i の物理添字は (i + offset_) % n_
  std::vector<S> d_;
  std::vector<F> lz_;

  int norm(long long x) const {
    if (n_ == 0) return 0;
    long long r = x % n_;
    if (r < 0) r += n_;
    return static_cast<int>(r);
  }

  int to_phys(long long x) const {
    if (n_ == 0) return 0;
    long long r = (x % n_ + offset_) % n_;
    if (r < 0) r += n_;
    return static_cast<int>(r);
  }

  void update(int k) { d_[k] = op(d_[2 * k], d_[2 * k + 1]); }

  void all_apply(int k, F f) {
    d_[k] = mapping(f, d_[k]);
    if (k < size_) lz_[k] = composition(f, lz_[k]);
  }

  void push(int k) {
    all_apply(2 * k, lz_[k]);
    all_apply(2 * k + 1, lz_[k]);
    lz_[k] = id();
  }

  S raw_prod(int l, int r) {
    if (l == r) return e();
    l += size_;
    r += size_;
    for (int i = log_; i >= 1; --i) {
      if (((l >> i) << i) != l) push(l >> i);
      if (((r >> i) << i) != r) push((r - 1) >> i);
    }
    S sml = e(), smr = e();
    while (l < r) {
      if (l & 1) sml = op(sml, d_[l++]);
      if (r & 1) smr = op(d_[--r], smr);
      l >>= 1;
      r >>= 1;
    }
    return op(sml, smr);
  }

  void raw_apply(int l, int r, F f) {
    if (l == r) return;
    l += size_;
    r += size_;
    for (int i = log_; i >= 1; --i) {
      if (((l >> i) << i) != l) push(l >> i);
      if (((r >> i) << i) != r) push((r - 1) >> i);
    }
    {
      int l2 = l, r2 = r;
      while (l < r) {
        if (l & 1) all_apply(l++, f);
        if (r & 1) all_apply(--r, f);
        l >>= 1;
        r >>= 1;
      }
      l = l2;
      r = r2;
    }
    for (int i = 1; i <= log_; ++i) {
      if (((l >> i) << i) != l) update(l >> i);
      if (((r >> i) << i) != r) update((r - 1) >> i);
    }
  }

  template <class G> int raw_max_right(int l, G g) {
    assert(g(e()));
    if (l == n_) return n_;
    l += size_;
    for (int i = log_; i >= 1; --i) push(l >> i);
    S sm = e();
    do {
      while ((l & 1) == 0) l >>= 1;
      if (!g(op(sm, d_[l]))) {
        while (l < size_) {
          push(l);
          l <<= 1;
          if (g(op(sm, d_[l]))) {
            sm = op(sm, d_[l]);
            ++l;
          }
        }
        return l - size_;
      }
      sm = op(sm, d_[l]);
      ++l;
    } while ((l & -l) != l);
    return n_;
  }

  template <class G> int raw_min_left(int r, G g) {
    assert(g(e()));
    if (r == 0) return 0;
    r += size_;
    for (int i = log_; i >= 1; --i) push((r - 1) >> i);
    S sm = e();
    do {
      --r;
      while (r > 1 && (r & 1)) r >>= 1;
      if (!g(op(d_[r], sm))) {
        while (r < size_) {
          push(r);
          r = 2 * r + 1;
          if (g(op(d_[r], sm))) {
            sm = op(d_[r], sm);
            --r;
          }
        }
        return r + 1 - size_;
      }
      sm = op(d_[r], sm);
    } while ((r & -r) != r);
    return 0;
  }

public:
  CircularLazySegTree() : CircularLazySegTree(0) {}
  explicit CircularLazySegTree(int n) : CircularLazySegTree(std::vector<S>(n, e())) {}
  explicit CircularLazySegTree(const std::vector<S> &v) : n_(static_cast<int>(v.size())) {
    assert(n_ >= 0);
    size_ = 1;
    log_ = 0;
    while (size_ < n_) {
      size_ <<= 1;
      ++log_;
    }
    offset_ = 0;
    d_.assign(2 * size_, e());
    lz_.assign(size_, id());
    for (int i = 0; i < n_; ++i) d_[size_ + i] = v[i];
    for (int i = size_ - 1; i >= 1; --i) update(i);
  }

  int size() const { return n_; }
  int rotation() const { return offset_; }

  // 配列全体を左に k 要素シフト (計算量: O(1))
  // 例: [a0, a1, a2] を左1回転 -> [a1, a2, a0]
  void rotate_left(long long k) {
    if (n_ == 0) return;
    offset_ = norm(static_cast<long long>(offset_) + (k % n_));
  }

  // 配列全体を右に k 要素シフト (計算量: O(1))
  // 例: [a0, a1, a2] を右1回転 -> [a2, a0, a1]
  void rotate_right(long long k) { rotate_left(-(k % (n_ == 0 ? 1 : n_))); }

  // 回転オフセットを 0 に戻す (計算量: O(1))
  void reset_rotation() { offset_ = 0; }

  // 1点代入 (計算量: O(log N))
  void set(long long p, S x) {
    assert(n_ > 0);
    int phys = to_phys(p) + size_;
    for (int i = log_; i >= 1; --i) push(phys >> i);
    d_[phys] = x;
    for (int i = 1; i <= log_; ++i) update(phys >> i);
  }

  // 1点取得 (計算量: O(log N))
  S get(long long p) {
    assert(n_ > 0);
    int phys = to_phys(p) + size_;
    for (int i = log_; i >= 1; --i) push(phys >> i);
    return d_[phys];
  }

  // 1点作用 (計算量: O(log N))
  void apply(long long p, F f) {
    assert(n_ > 0);
    int phys = to_phys(p) + size_;
    for (int i = log_; i >= 1; --i) push(phys >> i);
    d_[phys] = mapping(f, d_[phys]);
    for (int i = 1; i <= log_; ++i) update(phys >> i);
  }

  // 現在の論理配列（回転反映済み）を O(N) で取得
  std::vector<S> to_vector() {
    if (n_ == 0) return {};
    for (int i = 1; i < size_; ++i) push(i);
    std::vector<S> res(n_);
    for (int i = 0; i < n_; ++i) {
      int phys = i + offset_;
      if (phys >= n_) phys -= n_;
      res[i] = d_[size_ + phys];
    }
    return res;
  }

  // 位置 start から時計回りに len 個の総積 (len == 0 で e(), len >= N で全周)
  S prod_len(long long start, long long len) {
    assert(len >= 0);
    if (n_ == 0 || len == 0) return e();
    int p = to_phys(start);
    if (len >= n_) {
      if (p == 0) return d_[1];
      return op(raw_prod(p, n_), raw_prod(0, p));
    }
    int l_len = static_cast<int>(len);
    if (p + l_len <= n_) return raw_prod(p, p + l_len);
    return op(raw_prod(p, n_), raw_prod(0, p + l_len - n_));
  }

  // 半開区間 [l, r) の総積 (l == r (mod N) は空区間, l > r は N を跨ぐ区間)
  S prod(long long l, long long r) {
    if (n_ == 0) return e();
    int nl = norm(l);
    int nr = norm(r);
    if (nl == nr) return e();
    int len = (nr > nl) ? (nr - nl) : (n_ - nl + nr);
    return prod_len(nl, len);
  }

  // 閉区間 [l, r] の総積 (l == r (mod N) は 1 点, r == l-1 (mod N) は全周)
  S prod_closed(long long l, long long r) {
    if (n_ == 0) return e();
    int nl = norm(l);
    int nr = norm(r);
    int len = (nr >= nl) ? (nr - nl + 1) : (n_ - nl + nr + 1);
    return prod_len(nl, len);
  }

  // 論理 0 起点の全周積 (計算量: O(log N) / offset == 0 なら O(1))
  S all_prod() {
    if (n_ == 0) return e();
    if (offset_ == 0) return d_[1];
    return op(raw_prod(offset_, n_), raw_prod(0, offset_));
  }

  // 位置 start から時計回りに len 個に f を作用 (len >= N で全周 1 回適用)
  void apply_len(long long start, long long len, F f) {
    assert(len >= 0);
    if (n_ == 0 || len == 0) return;
    if (len >= n_) {
      raw_apply(0, n_, f);
      return;
    }
    int p = to_phys(start);
    int l_len = static_cast<int>(len);
    if (p + l_len <= n_) {
      raw_apply(p, p + l_len, f);
    } else {
      raw_apply(p, n_, f);
      raw_apply(0, p + l_len - n_, f);
    }
  }

  // 半開区間 [l, r) に f を作用 (l == r (mod N) は空区間, l > r は N を跨ぐ区間)
  void apply(long long l, long long r, F f) {
    if (n_ == 0) return;
    int nl = norm(l);
    int nr = norm(r);
    if (nl == nr) return;
    int len = (nr > nl) ? (nr - nl) : (n_ - nl + nr);
    apply_len(nl, len, f);
  }

  // 閉区間 [l, r] に f を作用 (l == r (mod N) は 1 点, r == l-1 (mod N) は全周)
  void apply_closed(long long l, long long r, F f) {
    if (n_ == 0) return;
    int nl = norm(l);
    int nr = norm(r);
    int len = (nr >= nl) ? (nr - nl + 1) : (n_ - nl + nr + 1);
    apply_len(nl, len, f);
  }

  // 全要素に f を作用 (計算量: O(log N))
  void apply_all(F f) {
    if (n_ == 0) return;
    raw_apply(0, n_, f);
  }

  // 位置 l から時計回りに最大 N 個まで伸ばし、g(prod_len(l, len)) == true となる最大長 len を返す
  template <class G> int max_right_len(long long l, G g) {
    assert(g(e()));
    if (n_ == 0) return 0;
    int p = to_phys(l);
    int r1 = raw_max_right(p, g);
    if (r1 < n_ || p == 0) return r1 - p;
    S left_prod = raw_prod(p, n_);
    int r2 = raw_max_right(0, [&](S x) { return g(op(left_prod, x)); });
    return (n_ - p) + std::min(r2, p);
  }

  template <bool (*g)(S)> int max_right_len(long long l) {
    return max_right_len(l, [](S x) { return g(x); });
  }

  // 位置 r を右端（半開 [r - len, r)）として反時計回りに最大 N 個まで伸ばし、
  // g(prod_len(r - len, len)) == true となる最大長 len を返す
  template <class G> int min_left_len(long long r, G g) {
    assert(g(e()));
    if (n_ == 0) return 0;
    int p = to_phys(r);
    if (p == 0) {
      int l1 = raw_min_left(n_, g);
      return n_ - l1;
    }
    int l1 = raw_min_left(p, g);
    if (l1 > 0) return p - l1;
    S right_prod = raw_prod(0, p);
    int l2 = raw_min_left(n_, [&](S x) { return g(op(x, right_prod)); });
    return p + (n_ - std::max(l2, p));
  }

  template <bool (*g)(S)> int min_left_len(long long r) {
    return min_left_len(r, [](S x) { return g(x); });
  }
};
