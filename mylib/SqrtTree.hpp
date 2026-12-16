#pragma once
#include <algorithm>
#include <cassert>
#include <vector>

template <class S, S (*op)(S, S), S (*e)()> struct SqrtTree {
private:
  struct Impl {
    int n_ = 0;
    int lg_ = 0;
    int between_offset_ = 0;
    bool with_index_ = false;
    std::vector<S> v_;
    std::vector<int> layers_;
    std::vector<int> on_layer_;
    std::vector<std::vector<S>> pref_;
    std::vector<std::vector<S>> suf_;
    std::vector<std::vector<S>> between_;
    std::vector<Impl> index_;

    static int msb(unsigned int x) { return 31 - __builtin_clz(x); }

    void build_block(int layer, int l, int r) {
      pref_[layer][l] = v_[l];
      for (int i = l + 1; i < r; ++i) {
        pref_[layer][i] = op(pref_[layer][i - 1], v_[i]);
      }
      suf_[layer][r - 1] = v_[r - 1];
      for (int i = r - 2; i >= l; --i) {
        suf_[layer][i] = op(v_[i], suf_[layer][i + 1]);
      }
    }

    void build_between(int layer, int l_bound, int r_bound, int b_sz_log,
                       int b_cnt_log) {
      int b_sz = 1 << b_sz_log;
      int b_cnt = ((r_bound - l_bound - 1) >> b_sz_log) + 1;
      int idx = layer - between_offset_;
      for (int i = 0; i < b_cnt; ++i) {
        S ans = suf_[layer][l_bound + (i << b_sz_log)];
        between_[idx][l_bound + (i << b_cnt_log) + i] = ans;
        for (int j = i + 1; j < b_cnt; ++j) {
          ans = op(ans, suf_[layer][l_bound + (j << b_sz_log)]);
          between_[idx][l_bound + (i << b_cnt_log) + j] = ans;
        }
      }
      (void)b_sz;
    }

    void build(const std::vector<S> &v, bool with_index) {
      v_ = v;
      n_ = (int)v_.size();
      with_index_ = with_index;
      layers_.clear();
      on_layer_.clear();
      pref_.clear();
      suf_.clear();
      between_.clear();
      index_.clear();

      if (n_ <= 2) {
        lg_ = (n_ <= 1 ? 0 : 1);
        return;
      }

      lg_ = 0;
      while ((1 << lg_) < n_) ++lg_;
      on_layer_.assign(lg_, -1);

      int cur_lg = lg_;
      while (cur_lg > 1) {
        int layer_idx = (int)layers_.size();
        layers_.push_back(cur_lg);
        int b_sz_log = (cur_lg + 1) >> 1;
        for (int k = b_sz_log; k < cur_lg; ++k) {
          on_layer_[k] = layer_idx;
        }
        cur_lg = b_sz_log;
      }

      between_offset_ = with_index_ ? 1 : 0;
      int num_layers = (int)layers_.size();
      pref_.assign(num_layers, std::vector<S>(n_, e()));
      suf_.assign(num_layers, std::vector<S>(n_, e()));
      between_.resize(num_layers - between_offset_);

      for (int layer = 0; layer < num_layers; ++layer) {
        int layer_lg = layers_[layer];
        int b_sz_log = (layer_lg + 1) >> 1;
        int b_cnt_log = layer_lg - b_sz_log;
        int super_sz = 1 << layer_lg;
        int b_sz = 1 << b_sz_log;

        if (!(layer == 0 && with_index_)) {
          int padded = (((n_ - 1) >> layer_lg) + 1) << layer_lg;
          between_[layer - between_offset_].assign(padded, e());
        }

        for (int l_bound = 0; l_bound < n_; l_bound += super_sz) {
          int r_bound = std::min(l_bound + super_sz, n_);
          for (int bl = l_bound; bl < r_bound; bl += b_sz) {
            int br = std::min(bl + b_sz, r_bound);
            build_block(layer, bl, br);
          }
          if (layer == 0 && with_index_) {
            int b_cnt = ((r_bound - l_bound - 1) >> b_sz_log) + 1;
            std::vector<S> blk(b_cnt);
            for (int i = 0; i < b_cnt; ++i) {
              blk[i] = suf_[0][l_bound + (i << b_sz_log)];
            }
            index_.resize(1);
            index_[0].build(blk, false);
          } else {
            build_between(layer, l_bound, r_bound, b_sz_log, b_cnt_log);
          }
        }
      }
    }

    void update(int p, const S &x) {
      v_[p] = x;
      int num_layers = (int)layers_.size();
      for (int layer = 0; layer < num_layers; ++layer) {
        int layer_lg = layers_[layer];
        int b_sz_log = (layer_lg + 1) >> 1;
        int b_cnt_log = layer_lg - b_sz_log;
        int super_sz = 1 << layer_lg;
        int b_sz = 1 << b_sz_log;

        int l_bound = (p >> layer_lg) << layer_lg;
        int r_bound = std::min(l_bound + super_sz, n_);
        int blk_idx = (p - l_bound) >> b_sz_log;
        int bl = l_bound + (blk_idx << b_sz_log);
        int br = std::min(bl + b_sz, r_bound);
        build_block(layer, bl, br);

        if (layer == 0 && with_index_) {
          index_[0].update(blk_idx, suf_[0][bl]);
        } else {
          build_between(layer, l_bound, r_bound, b_sz_log, b_cnt_log);
        }
      }
    }

    S query_inclusive(int l, int r) const {
      if (l == r) return v_[l];
      if (l + 1 == r) return op(v_[l], v_[r]);
      int layer = on_layer_[msb(static_cast<unsigned int>(l ^ r))];
      int layer_lg = layers_[layer];
      int b_sz_log = (layer_lg + 1) >> 1;
      int b_cnt_log = layer_lg - b_sz_log;
      int l_bound = (l >> layer_lg) << layer_lg;
      int l_block = ((l - l_bound) >> b_sz_log) + 1;
      int r_block = ((r - l_bound) >> b_sz_log) - 1;
      S ans = suf_[layer][l];
      if (l_block <= r_block) {
        S mid = (layer == 0 && with_index_)
                    ? index_[0].query_inclusive(l_block, r_block)
                    : between_[layer - between_offset_]
                              [l_bound + (l_block << b_cnt_log) + r_block];
        ans = op(ans, mid);
      }
      return op(ans, pref_[layer][r]);
    }
  };

  Impl impl_;

public:
  SqrtTree() = default;
  explicit SqrtTree(int n) { build(n); }
  explicit SqrtTree(const std::vector<S> &v) { build(v); }

  void build(int n) {
    assert(n >= 0);
    impl_.build(std::vector<S>(n, e()), true);
  }

  void build(const std::vector<S> &v) { impl_.build(v, true); }

  int size() const { return impl_.n_; }

  S get(int p) const {
    assert(0 <= p && p < impl_.n_);
    return impl_.v_[p];
  }

  void set(int p, S x) {
    assert(0 <= p && p < impl_.n_);
    impl_.update(p, x);
  }

  S prod(int l, int r) const {
    assert(0 <= l && l <= r && r <= impl_.n_);
    if (l == r) return e();
    return impl_.query_inclusive(l, r - 1);
  }

  S all_prod() const { return prod(0, impl_.n_); }
};
