#pragma once
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <queue>
#include <type_traits>
#include <utility>
#include <vector>

// 形式的冪級数 (Formal Power Series) 高速ライブラリ
// - atcoder::modint998244353 等の NTT-friendly 静的 modint では自前 Radix-4 NTT + DFT 再利用で最速動作
// - 10^9+7 や動的 atcoder::modint 等の任意 mod には 3-mod NTT + Garner 法で自動対応
template <class mint> struct FPS : std::vector<mint> {
private:
  using std::vector<mint>::vector;

  static constexpr bool is_supported_ntt_mod(uint32_t m) {
    return m == 998244353u || m == 167772161u || m == 469762049u ||
           m == 754974721u || m == 1004535809u;
  }

  static constexpr uint32_t primitive_root_of(uint32_t m) {
    if (m == 754974721u) return 11u;
    return 3u;
  }

  template <class T, class = void> struct is_ntt_friendly_mint : std::false_type {};
  template <class T>
  struct is_ntt_friendly_mint<
      T, std::void_t<std::integral_constant<uint32_t, static_cast<uint32_t>(T::mod())>>>
      : std::integral_constant<bool, is_supported_ntt_mod(static_cast<uint32_t>(T::mod()))> {};

  // 3-mod NTT 用内部軽量静的 modint
  template <uint32_t MOD> struct RawMint {
    uint32_t v;
    constexpr RawMint() : v(0) {}
    constexpr RawMint(uint64_t x) : v(static_cast<uint32_t>(x % MOD)) {}
    static constexpr uint32_t mod() { return MOD; }
    constexpr uint32_t val() const { return v; }
    constexpr RawMint operator+(const RawMint &r) const {
      uint32_t s = v + r.v;
      if (s >= MOD) s -= MOD;
      RawMint res;
      res.v = s;
      return res;
    }
    constexpr RawMint operator-(const RawMint &r) const {
      uint32_t s = (v >= r.v) ? (v - r.v) : (v + MOD - r.v);
      RawMint res;
      res.v = s;
      return res;
    }
    constexpr RawMint operator*(const RawMint &r) const {
      RawMint res;
      res.v = static_cast<uint32_t>((static_cast<uint64_t>(v) * r.v) % MOD);
      return res;
    }
    constexpr RawMint &operator+=(const RawMint &r) { return *this = *this + r; }
    constexpr RawMint &operator-=(const RawMint &r) { return *this = *this - r; }
    constexpr RawMint &operator*=(const RawMint &r) { return *this = *this * r; }
    constexpr RawMint pow(uint64_t e) const {
      RawMint res(1), base(*this);
      while (e > 0) {
        if (e & 1) res *= base;
        base *= base;
        e >>= 1;
      }
      return res;
    }
    constexpr RawMint inv() const { return pow(MOD - 2); }
  };

  static constexpr int countr_zero_constexpr(uint32_t n) {
    int x = 0;
    while (!(n & (1u << x))) ++x;
    return x;
  }

  static int ctz32(uint32_t n) { return __builtin_ctz(n); }

  static int bit_ceil_int(int n) {
    int z = 1;
    while (z < n) z <<= 1;
    return z;
  }

  // Radix-4 Cooley-Tukey / Gentleman-Sande NTT コア
  template <class M, uint32_t G> struct NttCore {
    struct Info {
      static constexpr int rank2 = countr_zero_constexpr(static_cast<uint32_t>(M::mod()) - 1u);
      std::array<M, rank2 + 1> root;
      std::array<M, rank2 + 1> iroot;
      std::array<M, (rank2 >= 2 ? rank2 - 1 : 1)> rate2;
      std::array<M, (rank2 >= 2 ? rank2 - 1 : 1)> irate2;
      std::array<M, (rank2 >= 3 ? rank2 - 2 : 1)> rate3;
      std::array<M, (rank2 >= 3 ? rank2 - 2 : 1)> irate3;

      Info() {
        uint64_t exp = (static_cast<uint64_t>(M::mod()) - 1u) >> rank2;
        M g(G);
        M r_top(1);
        while (exp > 0) {
          if (exp & 1) r_top *= g;
          g *= g;
          exp >>= 1;
        }
        root[rank2] = r_top;
        iroot[rank2] = root[rank2].inv();
        for (int i = rank2 - 1; i >= 0; --i) {
          root[i] = root[i + 1] * root[i + 1];
          iroot[i] = iroot[i + 1] * iroot[i + 1];
        }
        {
          M prod = 1, iprod = 1;
          for (int i = 0; i <= rank2 - 2; ++i) {
            rate2[i] = root[i + 2] * prod;
            irate2[i] = iroot[i + 2] * iprod;
            prod *= iroot[i + 2];
            iprod *= root[i + 2];
          }
        }
        {
          M prod = 1, iprod = 1;
          for (int i = 0; i <= rank2 - 3; ++i) {
            rate3[i] = root[i + 3] * prod;
            irate3[i] = iroot[i + 3] * iprod;
            prod *= iroot[i + 3];
            iprod *= root[i + 3];
          }
        }
      }
    };

    static const Info &info() {
      static const Info inst;
      return inst;
    }

    static void butterfly(std::vector<M> &a) {
      int n = static_cast<int>(a.size());
      if (n <= 1) return;
      int h = ctz32(static_cast<uint32_t>(n));
      const Info &inf = info();
      assert(h <= Info::rank2);

      constexpr uint64_t mod = static_cast<uint64_t>(M::mod());
      constexpr uint64_t mod2 = mod * mod;
      int len = 0;
      while (len < h) {
        if (h - len == 1) {
          int p = 1 << (h - len - 1);
          M rot = 1;
          for (int s = 0; s < (1 << len); ++s) {
            int offset = s << (h - len);
            for (int i = 0; i < p; ++i) {
              M l = a[i + offset];
              M r = a[i + offset + p] * rot;
              a[i + offset] = l + r;
              a[i + offset + p] = l - r;
            }
            if (s + 1 != (1 << len)) {
              rot *= inf.rate2[ctz32(~static_cast<uint32_t>(s))];
            }
          }
          ++len;
        } else {
          int p = 1 << (h - len - 2);
          M rot = 1, imag = inf.root[2];
          for (int s = 0; s < (1 << len); ++s) {
            M rot2 = rot * rot;
            M rot3 = rot2 * rot;
            int offset = s << (h - len);
            uint64_t r1 = rot.val(), r2 = rot2.val(), r3 = rot3.val(), im = imag.val();
            for (int i = 0; i < p; ++i) {
              uint64_t a0 = a[i + offset].val();
              uint64_t a1 = static_cast<uint64_t>(a[i + offset + p].val()) * r1;
              uint64_t a2 = static_cast<uint64_t>(a[i + offset + 2 * p].val()) * r2;
              uint64_t a3 = static_cast<uint64_t>(a[i + offset + 3 * p].val()) * r3;
              uint64_t a1na3imag = static_cast<uint64_t>(M(a1 + mod2 - a3).val()) * im;
              uint64_t na2 = mod2 - a2;
              a[i + offset] = a0 + a2 + a1 + a3;
              a[i + offset + p] = a0 + a2 + (2 * mod2 - (a1 + a3));
              a[i + offset + 2 * p] = a0 + na2 + a1na3imag;
              a[i + offset + 3 * p] = a0 + na2 + (mod2 - a1na3imag);
            }
            if (s + 1 != (1 << len)) {
              rot *= inf.rate3[ctz32(~static_cast<uint32_t>(s))];
            }
          }
          len += 2;
        }
      }
    }

    static void butterfly_inv(std::vector<M> &a) {
      int n = static_cast<int>(a.size());
      if (n <= 1) return;
      int h = ctz32(static_cast<uint32_t>(n));
      const Info &inf = info();
      assert(h <= Info::rank2);

      constexpr uint64_t mod = static_cast<uint64_t>(M::mod());
      int len = h;
      while (len) {
        if (len == 1) {
          int p = 1 << (h - len);
          M irot = 1;
          for (int s = 0; s < (1 << (len - 1)); ++s) {
            int offset = s << (h - len + 1);
            uint64_t ir = irot.val();
            for (int i = 0; i < p; ++i) {
              M l = a[i + offset];
              M r = a[i + offset + p];
              a[i + offset] = l + r;
              a[i + offset + p] =
                  (static_cast<uint64_t>(l.val()) + mod - r.val()) * ir;
            }
            if (s + 1 != (1 << (len - 1))) {
              irot *= inf.irate2[ctz32(~static_cast<uint32_t>(s))];
            }
          }
          --len;
        } else {
          int p = 1 << (h - len);
          M irot = 1, iimag = inf.iroot[2];
          for (int s = 0; s < (1 << (len - 2)); ++s) {
            M irot2 = irot * irot;
            M irot3 = irot2 * irot;
            int offset = s << (h - len + 2);
            uint64_t ir1 = irot.val(), ir2 = irot2.val(), ir3 = irot3.val(), iim = iimag.val();
            for (int i = 0; i < p; ++i) {
              uint64_t a0 = a[i + offset].val();
              uint64_t a1 = a[i + offset + p].val();
              uint64_t a2 = a[i + offset + 2 * p].val();
              uint64_t a3 = a[i + offset + 3 * p].val();
              uint64_t a2na3iimag =
                  static_cast<uint64_t>(M((mod + a2 - a3) * iim).val());
              a[i + offset] = a0 + a1 + a2 + a3;
              a[i + offset + p] = (a0 + (mod - a1) + a2na3iimag) * ir1;
              a[i + offset + 2 * p] = (a0 + a1 + (mod - a2) + (mod - a3)) * ir2;
              a[i + offset + 3 * p] = (a0 + (mod - a1) + (mod - a2na3iimag)) * ir3;
            }
            if (s + 1 != (1 << (len - 2))) {
              irot *= inf.irate3[ctz32(~static_cast<uint32_t>(s))];
            }
          }
          len -= 2;
        }
      }
    }

    static std::vector<M> multiply_ntt(std::vector<M> a, std::vector<M> b) {
      int n = static_cast<int>(a.size());
      int m = static_cast<int>(b.size());
      int z = bit_ceil_int(n + m - 1);
      a.resize(z);
      butterfly(a);
      b.resize(z);
      butterfly(b);
      for (int i = 0; i < z; ++i) a[i] *= b[i];
      butterfly_inv(a);
      a.resize(n + m - 1);
      M iz = M(static_cast<uint64_t>(z)).inv();
      for (int i = 0; i < n + m - 1; ++i) a[i] *= iz;
      return a;
    }
  };

  static std::vector<mint> multiply_naive(const std::vector<mint> &a, const std::vector<mint> &b) {
    int n = static_cast<int>(a.size());
    int m = static_cast<int>(b.size());
    std::vector<mint> ans(n + m - 1);
    if (n < m) {
      for (int j = 0; j < m; ++j) {
        if (b[j] == 0) continue;
        for (int i = 0; i < n; ++i) ans[i + j] += a[i] * b[j];
      }
    } else {
      for (int i = 0; i < n; ++i) {
        if (a[i] == 0) continue;
        for (int j = 0; j < m; ++j) ans[i + j] += a[i] * b[j];
      }
    }
    return ans;
  }

  static std::vector<mint> multiply_vec(const std::vector<mint> &a, const std::vector<mint> &b) {
    int n = static_cast<int>(a.size());
    int m = static_cast<int>(b.size());
    if (n == 0 || m == 0) return {};
    if (std::min(n, m) <= 60) return multiply_naive(a, b);

    if constexpr (is_ntt_friendly_mint<mint>::value) {
      constexpr uint32_t g = primitive_root_of(static_cast<uint32_t>(mint::mod()));
      return NttCore<mint, g>::multiply_ntt(a, b);
    } else {
      constexpr uint32_t M1 = 167772161u; // 5 * 2^25 + 1, root = 3
      constexpr uint32_t M2 = 469762049u; // 7 * 2^26 + 1, root = 3
      constexpr uint32_t M3 = 754974721u; // 45 * 2^24 + 1, root = 11
      using MT1 = RawMint<M1>;
      using MT2 = RawMint<M2>;
      using MT3 = RawMint<M3>;

      std::vector<MT1> a1(n), b1(m);
      std::vector<MT2> a2(n), b2(m);
      std::vector<MT3> a3(n), b3(m);
      for (int i = 0; i < n; ++i) {
        uint32_t v = static_cast<uint32_t>(a[i].val());
        a1[i] = MT1(v);
        a2[i] = MT2(v);
        a3[i] = MT3(v);
      }
      for (int i = 0; i < m; ++i) {
        uint32_t v = static_cast<uint32_t>(b[i].val());
        b1[i] = MT1(v);
        b2[i] = MT2(v);
        b3[i] = MT3(v);
      }

      auto c1 = NttCore<MT1, 3u>::multiply_ntt(std::move(a1), std::move(b1));
      auto c2 = NttCore<MT2, 3u>::multiply_ntt(std::move(a2), std::move(b2));
      auto c3 = NttCore<MT3, 11u>::multiply_ntt(std::move(a3), std::move(b3));

      static const uint64_t INV_M1_M2 = MT2(M1).inv().val();
      static const uint64_t INV_M12_M3 = (MT3(M1) * MT3(M2)).inv().val();

      uint64_t mod_out = static_cast<uint64_t>(mint::mod());
      uint64_t m1_mod = M1 % mod_out;
      uint64_t m12_mod = ((M1 % mod_out) * (M2 % mod_out)) % mod_out;
      mint mm1(m1_mod), mm12(m12_mod);

      int len = n + m - 1;
      std::vector<mint> res(len);
      for (int i = 0; i < len; ++i) {
        uint64_t x1 = c1[i].val();
        uint64_t x2 = ((c2[i].val() + M2 - (x1 % M2)) % M2) * INV_M1_M2 % M2;
        uint64_t v12 = (x1 + x2 * M1) % M3;
        uint64_t x3 = ((c3[i].val() + M3 - v12) % M3) * INV_M12_M3 % M3;
        res[i] = mint(x1) + mint(x2) * mm1 + mint(x3) * mm12;
      }
      return res;
    }
  }

  // 線形逆元テーブル（動的 mod 切替時も自動リセット）
  static mint inv_small(int k) {
    static int cached_mod = -1;
    static std::vector<mint> invs;
    int cur_mod = static_cast<int>(mint::mod());
    if (cached_mod != cur_mod) {
      cached_mod = cur_mod;
      invs = {mint(0), mint(1)};
    }
    int cur = static_cast<int>(invs.size());
    if (k >= cur) {
      int nxt = std::max(cur * 2, k + 1);
      invs.resize(nxt);
      for (int i = cur; i < nxt; ++i) {
        invs[i] = -invs[cur_mod % i] * mint(cur_mod / i);
      }
    }
    return invs[k];
  }

  static void ensure_inv_table(int limit) {
    if (limit >= 1) (void)inv_small(limit);
  }

  int count_nonzero(int limit, int stop_after) const {
    int ub = std::min(static_cast<int>(this->size()), limit);
    int cnt = 0;
    for (int i = 0; i < ub; ++i) {
      if ((*this)[i] != 0) {
        ++cnt;
        if (cnt > stop_after) return cnt;
      }
    }
    return cnt;
  }

  std::vector<std::pair<int, mint>> collect_nonzero(int limit) const {
    int ub = std::min(static_cast<int>(this->size()), limit);
    std::vector<std::pair<int, mint>> terms;
    for (int i = 0; i < ub; ++i) {
      if ((*this)[i] != 0) terms.emplace_back(i, (*this)[i]);
    }
    return terms;
  }

  // Tonelli-Shanks 法による mod sqrt
  static std::pair<bool, mint> mod_sqrt(mint a) {
    uint64_t p = static_cast<uint64_t>(mint::mod());
    if (a == 0) return {true, mint(0)};
    if (p == 2) return {true, a};
    if (a.pow((p - 1) >> 1) != 1) return {false, mint(0)};
    if (p % 4 == 3) return {true, a.pow((p + 1) >> 2)};

    uint64_t q = p - 1;
    int s = 0;
    while ((q & 1) == 0) {
      q >>= 1;
      ++s;
    }
    mint z(2);
    while (z.pow((p - 1) >> 1) == 1) z += 1;

    int m = s;
    mint c = z.pow(q);
    mint t = a.pow(q);
    mint r = a.pow((q + 1) >> 1);
    while (t != 1) {
      int i = 0;
      mint tt = t;
      while (tt != 1) {
        tt *= tt;
        ++i;
      }
      mint b = c;
      for (int j = 0; j < m - i - 1; ++j) b *= b;
      m = i;
      c = b * b;
      t *= c;
      r *= b;
    }
    return {true, r};
  }

  // DFT 再利用 Half-DFT Newton 法による inv (NTT-friendly mod 専用)
  FPS inv_ntt_fast(int deg) const {
    constexpr uint32_t g_root = primitive_root_of(static_cast<uint32_t>(mint::mod()));
    using Core = NttCore<mint, g_root>;

    FPS ret = {(*this)[0].inv()};
    for (int m = 1; m < deg; m <<= 1) {
      int n2 = m << 1;
      std::vector<mint> f(n2), g(n2);
      int copy_n = std::min(static_cast<int>(this->size()), n2);
      for (int i = 0; i < copy_n; ++i) f[i] = (*this)[i];
      for (int i = 0; i < m; ++i) g[i] = ret[i];
      Core::butterfly(f);
      Core::butterfly(g);
      for (int i = 0; i < n2; ++i) f[i] *= g[i];
      Core::butterfly_inv(f);
      for (int i = 0; i < m; ++i) f[i] = 0;
      Core::butterfly(f);
      for (int i = 0; i < n2; ++i) f[i] *= g[i];
      Core::butterfly_inv(f);
      mint iz = mint(static_cast<uint64_t>(n2)).inv();
      mint coeff = -(iz * iz);
      int nxt = std::min(n2, deg);
      ret.resize(nxt);
      for (int i = m; i < nxt; ++i) ret[i] = f[i] * coeff;
    }
    return ret;
  }

  // inv 同時更新による高速 Newton 法 exp (NTT-friendly mod 専用)
  FPS exp_ntt_fast(int deg) const {
    constexpr uint32_t g_root = primitive_root_of(static_cast<uint32_t>(mint::mod()));
    using Core = NttCore<mint, g_root>;

    if (deg == 0) return {};
    if (deg == 1) return {mint(1)};

    ensure_inv_table(deg - 1);
    FPS b = {mint(1), (this->size() > 1 ? (*this)[1] : mint(0))};
    if (deg == 2) return b;

    FPS c = {mint(1)};
    std::vector<mint> z1, z2;

    for (int m = 2; m < deg; m <<= 1) {
      mint inv_m = mint(static_cast<uint64_t>(m)).inv();
      mint neg_inv_m2 = -(inv_m * inv_m);

      // Step 1: y = DFT_m(b), c を mod x^{m/2} から mod x^m へ拡張
      std::vector<mint> y = b;
      Core::butterfly(y);

      z2.assign(m, mint(0));
      for (int i = 0; i < (m >> 1); ++i) z2[i] = c[i];
      Core::butterfly(z2);

      std::vector<mint> s(m);
      for (int i = 0; i < m; ++i) s[i] = y[i] * z2[i];
      Core::butterfly_inv(s);
      for (int i = 0; i < (m >> 1); ++i) s[i] = 0;
      Core::butterfly(s);
      for (int i = 0; i < m; ++i) s[i] *= z2[i];
      Core::butterfly_inv(s);
      c.resize(m);
      for (int i = (m >> 1); i < m; ++i) c[i] = s[i] * neg_inv_m2;

      // Step 2: h0 = f' mod x^{m-1} として長さ m の巡回畳み込みで w = (b*h0 - b') / x^{m-1} を計算
      std::vector<mint> h0(m);
      int f_ub = std::min(static_cast<int>(this->size()), m);
      for (int i = 0; i < f_ub - 1; ++i) h0[i] = (*this)[i + 1] * mint(i + 1);
      Core::butterfly(h0);
      for (int i = 0; i < m; ++i) y[i] *= h0[i];
      Core::butterfly_inv(y);

      std::vector<mint> w(m);
      w[0] = y[m - 1] * inv_m;
      for (int i = 1; i < m; ++i) {
        w[i] = y[i - 1] * inv_m - b[i] * mint(i);
      }

      // Step 3: c * w mod x^m を長さ n2 = 2m で計算し、積分 + f_{m..2m-1} で u_{m..2m-1} を得る
      int n2 = m << 1;
      int next_deg = std::min(n2, deg);
      z1.assign(n2, mint(0));
      for (int i = 0; i < m; ++i) z1[i] = c[i];
      w.resize(n2, mint(0));
      Core::butterfly(z1);
      Core::butterfly(w);
      for (int i = 0; i < n2; ++i) w[i] *= z1[i];
      Core::butterfly_inv(w);

      mint inv_n2 = mint(static_cast<uint64_t>(n2)).inv();
      std::vector<mint> u(n2);
      for (int i = 0; i < next_deg - m; ++i) {
        mint fi = (m + i < static_cast<int>(this->size())) ? (*this)[m + i] : mint(0);
        u[i] = fi + w[i] * inv_n2 * inv_small(m + i);
      }

      // Step 4: b_new = b + x^m * (b * u mod x^m)
      Core::butterfly(u);
      std::vector<mint> bu(n2);
      for (int i = 0; i < m; ++i) bu[i] = b[i];
      Core::butterfly(bu);
      for (int i = 0; i < n2; ++i) bu[i] *= u[i];
      Core::butterfly_inv(bu);

      b.resize(next_deg);
      for (int i = m; i < next_deg; ++i) b[i] = bu[i - m] * inv_n2;
    }
    return b;
  }

public:
  FPS() = default;
  FPS(const std::vector<mint> &v) : std::vector<mint>(v) {}
  FPS(std::vector<mint> &&v) : std::vector<mint>(std::move(v)) {}

  // 末尾のゼロ項を削除する (計算量: 出力サイズに対して線形)
  void shrink() {
    while (!this->empty() && this->back() == 0) this->pop_back();
  }

  // 先頭 sz 項 (x^0 .. x^{sz-1}) のみに切り詰める / 0 埋め拡張する
  FPS pre(int sz) const {
    assert(sz >= 0);
    FPS res = *this;
    res.resize(sz);
    return res;
  }

  // 係数列を反転する (f_rev(x) = x^{n-1} f(1/x))
  FPS rev() const {
    FPS res = *this;
    std::reverse(res.begin(), res.end());
    return res;
  }

  // 各次数の要素ごとの積 (Hadamard 積)
  FPS dot(const FPS &r) const {
    int n = std::min(static_cast<int>(this->size()), static_cast<int>(r.size()));
    FPS res(n);
    for (int i = 0; i < n; ++i) res[i] = (*this)[i] * r[i];
    return res;
  }

  // Horner 法で f(x) を評価する (計算量: O(|f|))
  mint eval(mint x) const {
    mint res = 0, w = 1;
    for (const mint &c : *this) {
      res += w * c;
      w *= x;
    }
    return res;
  }

  FPS operator-() const {
    FPS res = *this;
    for (mint &c : res) c = -c;
    return res;
  }

  FPS &operator+=(const FPS &r) {
    if (r.size() > this->size()) this->resize(r.size());
    for (size_t i = 0; i < r.size(); ++i) (*this)[i] += r[i];
    return *this;
  }

  FPS &operator+=(const mint &v) {
    if (this->empty()) this->resize(1);
    (*this)[0] += v;
    return *this;
  }

  FPS &operator-=(const FPS &r) {
    if (r.size() > this->size()) this->resize(r.size());
    for (size_t i = 0; i < r.size(); ++i) (*this)[i] -= r[i];
    return *this;
  }

  FPS &operator-=(const mint &v) {
    if (this->empty()) this->resize(1);
    (*this)[0] -= v;
    return *this;
  }

  FPS &operator*=(const mint &v) {
    for (mint &c : *this) c *= v;
    return *this;
  }

  FPS &operator*=(const FPS &r) {
    if (this->empty() || r.empty()) {
      this->clear();
      return *this;
    }
    *this = multiply_vec(*this, r);
    return *this;
  }

  FPS &operator/=(const mint &v) {
    mint iv = v.inv();
    for (mint &c : *this) c *= iv;
    return *this;
  }

  FPS &operator<<=(int s) {
    if (s == 0) return *this;
    if (s < 0) return (*this >>= (-s));
    if (this->empty()) return *this;
    FPS res(this->size() + s);
    std::copy(this->begin(), this->end(), res.begin() + s);
    *this = std::move(res);
    return *this;
  }

  FPS &operator>>=(int s) {
    if (s == 0) return *this;
    if (s < 0) return (*this <<= (-s));
    if (static_cast<int>(this->size()) <= s) {
      this->clear();
      return *this;
    }
    FPS res(this->begin() + s, this->end());
    *this = std::move(res);
    return *this;
  }

  // 多項式除算の商と余りを返す: (*this) = q * g + r, deg(r) < deg(g)
  std::pair<FPS, FPS> divmod(const FPS &g) const {
    FPS f = *this, gg = g;
    f.shrink();
    gg.shrink();
    assert(!gg.empty());
    if (f.size() < gg.size()) return {FPS{}, f};
    int d = static_cast<int>(f.size()) - static_cast<int>(gg.size()) + 1;
    FPS q = (f.rev().pre(d) * gg.rev().inv(d)).pre(d).rev();
    FPS r = (f - q * gg).pre(static_cast<int>(gg.size()) - 1);
    q.shrink();
    r.shrink();
    return {std::move(q), std::move(r)};
  }

  FPS &operator/=(const FPS &r) {
    *this = divmod(r).first;
    return *this;
  }

  FPS &operator%=(const FPS &r) {
    *this = divmod(r).second;
    return *this;
  }

  FPS operator+(const FPS &r) const { return FPS(*this) += r; }
  FPS operator+(const mint &v) const { return FPS(*this) += v; }
  FPS operator-(const FPS &r) const { return FPS(*this) -= r; }
  FPS operator-(const mint &v) const { return FPS(*this) -= v; }
  FPS operator*(const FPS &r) const { return FPS(*this) *= r; }
  FPS operator*(const mint &v) const { return FPS(*this) *= v; }
  FPS operator/(const FPS &r) const { return FPS(*this) /= r; }
  FPS operator/(const mint &v) const { return FPS(*this) /= v; }
  FPS operator%(const FPS &r) const { return FPS(*this) %= r; }
  FPS operator<<(int s) const { return FPS(*this) <<= s; }
  FPS operator>>(int s) const { return FPS(*this) >>= s; }
  friend FPS operator*(const mint &v, const FPS &f) { return f * v; }

  // 微分 f'(x) (計算量: O(|f|))
  FPS diff() const {
    int n = static_cast<int>(this->size());
    if (n <= 1) return {};
    FPS res(n - 1);
    for (int i = 1; i < n; ++i) res[i - 1] = (*this)[i] * mint(i);
    return res;
  }

  // 不定積分 ∫f(x)dx (定数項は 0, 計算量: O(|f|))
  FPS integral() const {
    int n = static_cast<int>(this->size());
    if (n == 0) return {};
    ensure_inv_table(n);
    FPS res(n + 1);
    res[0] = 0;
    for (int i = 0; i < n; ++i) res[i + 1] = (*this)[i] * inv_small(i + 1);
    return res;
  }

  // 疎な多項式との積 mod x^deg (非ゼロ項数 K に対し O(N K))
  FPS mul_sparse(const FPS &g, int deg = -1) const {
    if (deg == -1) deg = static_cast<int>(this->size()) + static_cast<int>(g.size()) - 1;
    if (deg <= 0 || this->empty() || g.empty()) return {};
    int nz_f = count_nonzero(deg, static_cast<int>(g.size()) + 1);
    int nz_g = g.count_nonzero(deg, static_cast<int>(this->size()) + 1);
    if (nz_f < nz_g) {
      auto terms = collect_nonzero(deg);
      FPS res(deg, mint(0));
      int ub = static_cast<int>(g.size());
      for (const auto &[d, c] : terms) {
        int lim = std::min(ub, deg - d);
        for (int i = 0; i < lim; ++i) res[i + d] += g[i] * c;
      }
      return res;
    } else {
      auto terms = g.collect_nonzero(deg);
      FPS res(deg, mint(0));
      int ub = static_cast<int>(this->size());
      for (const auto &[d, c] : terms) {
        int lim = std::min(ub, deg - d);
        for (int i = 0; i < lim; ++i) res[i + d] += (*this)[i] * c;
      }
      return res;
    }
  }

  // べき級数の除算 f(x) / g(x) mod x^deg (g 側の非ゼロ項数 K に対し O(deg * K))
  FPS div_sparse(const FPS &g, int deg = -1) const {
    if (deg == -1) deg = static_cast<int>(this->size());
    if (deg <= 0) return {};
    assert(!g.empty() && g[0] != 0);
    auto terms = g.collect_nonzero(deg);
    mint ig0 = g[0].inv();
    FPS res(deg, mint(0));
    for (int i = 0; i < deg; ++i) {
      mint cur = (i < static_cast<int>(this->size())) ? (*this)[i] : mint(0);
      for (size_t j = 1; j < terms.size(); ++j) {
        int d = terms[j].first;
        if (d > i) break;
        cur -= res[i - d] * terms[j].second;
      }
      res[i] = cur * ig0;
    }
    return res;
  }

  // 疎な多項式の逆元 1 / f(x) mod x^deg (非ゼロ項数 K に対し O(deg * K))
  FPS inv_sparse(int deg = -1) const {
    if (deg == -1) deg = static_cast<int>(this->size());
    if (deg <= 0) return {};
    assert(!this->empty() && (*this)[0] != 0);
    auto terms = collect_nonzero(deg);
    mint ig0 = (*this)[0].inv();
    FPS res(deg, mint(0));
    res[0] = ig0;
    for (int i = 1; i < deg; ++i) {
      mint cur = 0;
      for (size_t j = 1; j < terms.size(); ++j) {
        int d = terms[j].first;
        if (d > i) break;
        cur -= res[i - d] * terms[j].second;
      }
      res[i] = cur * ig0;
    }
    return res;
  }

  // 疎な多項式の対数 log(f(x)) mod x^deg (f[0] == 1, O(deg * K))
  FPS log_sparse(int deg = -1) const {
    if (deg == -1) deg = static_cast<int>(this->size());
    if (deg <= 0) return {};
    assert(!this->empty() && (*this)[0] == 1);
    if (deg == 1) return {mint(0)};
    return diff().pre(deg - 1).div_sparse(*this, deg - 1).integral();
  }

  // 疎な多項式の指数 exp(f(x)) mod x^deg (f[0] == 0, O(deg * K))
  FPS exp_sparse(int deg = -1) const {
    if (deg == -1) deg = static_cast<int>(this->size());
    if (deg <= 0) return {};
    assert(this->empty() || (*this)[0] == 0);
    if (deg == 1) return {mint(1)};
    ensure_inv_table(deg - 1);
    auto raw = collect_nonzero(deg);
    std::vector<std::pair<int, mint>> d_terms;
    d_terms.reserve(raw.size());
    for (const auto &[d, c] : raw) {
      if (d > 0) d_terms.emplace_back(d, c * mint(d));
    }
    FPS res(deg, mint(0));
    res[0] = 1;
    for (int i = 1; i < deg; ++i) {
      mint s = 0;
      for (const auto &[d, dc] : d_terms) {
        if (d > i) break;
        s += dc * res[i - d];
      }
      res[i] = s * inv_small(i);
    }
    return res;
  }

  // 疎な多項式の k 乗 f(x)^k mod x^deg (O(deg * K))
  FPS pow_sparse(long long k, int deg = -1) const {
    assert(k >= 0);
    if (deg == -1) deg = static_cast<int>(this->size());
    if (deg <= 0) return {};
    if (k == 0) {
      FPS res(deg, mint(0));
      res[0] = 1;
      return res;
    }
    int zero = 0;
    while (zero < static_cast<int>(this->size()) && (*this)[zero] == 0) ++zero;
    if (zero == static_cast<int>(this->size())) return FPS(deg, mint(0));
    if (zero > 0 && k > (deg - 1) / zero) return FPS(deg, mint(0));

    int shift = static_cast<int>(zero * k);
    int rem_deg = deg - shift;
    FPS f = (*this) >> zero;
    mint c0 = f[0];
    mint ic0 = c0.inv();
    auto raw = f.collect_nonzero(rem_deg);
    std::vector<std::pair<int, mint>> terms;
    terms.reserve(raw.size());
    for (const auto &[d, c] : raw) {
      if (d > 0) terms.emplace_back(d, c * ic0);
    }

    ensure_inv_table(rem_deg - 1);
    mint mk(k);
    FPS g(rem_deg, mint(0));
    g[0] = 1;
    for (int i = 1; i < rem_deg; ++i) {
      mint s = 0;
      for (const auto &[d, nc] : terms) {
        if (d > i) break;
        s += nc * g[i - d] * (mk * mint(d) - mint(i - d));
      }
      g[i] = s * inv_small(i);
    }
    mint c0k = c0.pow(static_cast<uint64_t>(k));
    FPS res(deg, mint(0));
    for (int i = 0; i < rem_deg; ++i) res[i + shift] = g[i] * c0k;
    return res;
  }

  // 乗法的逆元 1 / f(x) mod x^deg (f[0] != 0)
  FPS inv(int deg = -1) const {
    if (deg == -1) deg = static_cast<int>(this->size());
    if (deg <= 0) return {};
    assert(!this->empty() && (*this)[0] != 0);
    if (deg >= 64 && deg <= 1000000 && count_nonzero(deg, 32) <= 32) {
      return inv_sparse(deg);
    }
    if constexpr (is_ntt_friendly_mint<mint>::value) {
      return inv_ntt_fast(deg);
    } else {
      FPS ret = {(*this)[0].inv()};
      for (int m = 1; m < deg; m <<= 1) {
        int n2 = std::min(m << 1, deg);
        FPS f_part = pre(n2);
        FPS prod = f_part * ret;
        FPS err(n2 - m);
        for (int i = m; i < n2; ++i) {
          err[i - m] = (i < static_cast<int>(prod.size()) ? -prod[i] : mint(0));
        }
        FPS corr = err * ret;
        ret.resize(n2);
        for (int i = m; i < n2; ++i) {
          ret[i] = (i - m < static_cast<int>(corr.size()) ? corr[i - m] : mint(0));
        }
      }
      return ret;
    }
  }

  // 対数 log(f(x)) mod x^deg (f[0] == 1)
  FPS log(int deg = -1) const {
    if (deg == -1) deg = static_cast<int>(this->size());
    if (deg <= 0) return {};
    assert(!this->empty() && (*this)[0] == 1);
    if (deg == 1) return {mint(0)};
    if (deg >= 64 && deg <= 1000000 && count_nonzero(deg, 32) <= 32) {
      return log_sparse(deg);
    }
    return (diff().pre(deg - 1) * inv(deg - 1)).pre(deg - 1).integral();
  }

  // 指数 exp(f(x)) mod x^deg (f[0] == 0)
  FPS exp(int deg = -1) const {
    if (deg == -1) deg = static_cast<int>(this->size());
    if (deg <= 0) return {};
    assert(this->empty() || (*this)[0] == 0);
    if (deg == 1) return {mint(1)};
    if (deg >= 64 && deg <= 1000000 && count_nonzero(deg, 32) <= 32) {
      return exp_sparse(deg);
    }
    if constexpr (is_ntt_friendly_mint<mint>::value) {
      return exp_ntt_fast(deg);
    } else {
      FPS b = {mint(1)};
      for (int m = 1; m < deg; m <<= 1) {
        int n2 = std::min(m << 1, deg);
        FPS lb = b.log(n2);
        FPS u(n2 - m);
        for (int i = m; i < n2; ++i) {
          mint fi = (i < static_cast<int>(this->size()) ? (*this)[i] : mint(0));
          u[i - m] = fi - lb[i];
        }
        FPS bu = b * u;
        b.resize(n2);
        for (int i = m; i < n2; ++i) {
          b[i] = (i - m < static_cast<int>(bu.size()) ? bu[i - m] : mint(0));
        }
      }
      return b;
    }
  }

  // k 乗 f(x)^k mod x^deg (k >= 0)
  FPS pow(long long k, int deg = -1) const {
    assert(k >= 0);
    if (deg == -1) deg = static_cast<int>(this->size());
    if (deg <= 0) return {};
    if (k == 0) {
      FPS res(deg, mint(0));
      res[0] = 1;
      return res;
    }
    int zero = 0;
    while (zero < static_cast<int>(this->size()) && (*this)[zero] == 0) ++zero;
    if (zero == static_cast<int>(this->size())) return FPS(deg, mint(0));
    if (zero > 0 && k > (deg - 1) / zero) return FPS(deg, mint(0));

    int shift = static_cast<int>(zero * k);
    int rem_deg = deg - shift;
    if (rem_deg >= 64 && rem_deg <= 1000000 && count_nonzero(zero + rem_deg, 32) <= 32) {
      return pow_sparse(k, deg);
    }

    FPS f = ((*this) >> zero).pre(rem_deg);
    mint c0 = f[0];
    FPS g = ((f * c0.inv()).log(rem_deg) * mint(k)).exp(rem_deg) * c0.pow(static_cast<uint64_t>(k));
    FPS res(deg, mint(0));
    for (int i = 0; i < rem_deg; ++i) res[i + shift] = g[i];
    return res;
  }

  // 平方根 sqrt(f(x)) mod x^deg (存在しない場合は空 vector を返す)
  FPS sqrt(int deg = -1) const {
    if (deg == -1) deg = static_cast<int>(this->size());
    if (deg <= 0) return {};
    int zero = 0;
    while (zero < static_cast<int>(this->size()) && (*this)[zero] == 0) ++zero;
    if (zero == static_cast<int>(this->size())) return FPS(deg, mint(0));
    if (zero >= deg) return FPS(deg, mint(0));
    if (zero & 1) return {};

    auto [ok, r0] = mod_sqrt((*this)[zero]);
    if (!ok) return {};

    int shift = zero >> 1;
    int rem_deg = deg - shift;
    FPS f = (*this) >> zero;
    FPS h = {r0};
    mint inv2 = mint(2).inv();
    for (int m = 1; m < rem_deg; m <<= 1) {
      int n2 = std::min(m << 1, rem_deg);
      FPS q = (f.pre(n2) * h.inv(n2)).pre(n2);
      h.resize(n2);
      for (int i = 0; i < n2; ++i) h[i] = (h[i] + q[i]) * inv2;
    }
    FPS res(deg, mint(0));
    for (int i = 0; i < rem_deg; ++i) res[i + shift] = h[i];
    return res;
  }

  // Bostan-Mori 法: [x^k] (P(x) / Q(x)) を O(|Q| log |Q| log k) で求める
  static mint bostan_mori(FPS p, FPS q, long long k) {
    assert(k >= 0);
    p.shrink();
    q.shrink();
    assert(!q.empty() && q[0] != 0);
    if (p.empty()) return mint(0);

    if constexpr (is_ntt_friendly_mint<mint>::value) {
      constexpr uint32_t g_root = primitive_root_of(static_cast<uint32_t>(mint::mod()));
      using Core = NttCore<mint, g_root>;
      while (k > 0) {
        if (p.empty()) return mint(0);
        int z_need = static_cast<int>(std::max(p.size() + q.size(), 2 * q.size()) - 1);
        if (z_need <= 128) {
          FPS q_neg = q;
          for (size_t i = 1; i < q_neg.size(); i += 2) q_neg[i] = -q_neg[i];
          FPS u = multiply_naive(p, q_neg);
          FPS v = multiply_naive(q, q_neg);
          FPS np, nq;
          np.reserve((u.size() + 1) / 2);
          for (size_t i = (k & 1); i < u.size(); i += 2) np.push_back(u[i]);
          nq.reserve((v.size() + 1) / 2);
          for (size_t i = 0; i < v.size(); i += 2) nq.push_back(v[i]);
          p = std::move(np);
          q = std::move(nq);
        } else {
          int z = bit_ceil_int(z_need);
          std::vector<mint> qp(z), qm(z), pp(z);
          for (size_t i = 0; i < p.size(); ++i) pp[i] = p[i];
          for (size_t i = 0; i < q.size(); ++i) {
            qp[i] = q[i];
            qm[i] = (i & 1) ? -q[i] : q[i];
          }
          Core::butterfly(pp);
          Core::butterfly(qp);
          Core::butterfly(qm);
          for (int i = 0; i < z; ++i) {
            pp[i] *= qm[i];
            qp[i] *= qm[i];
          }
          Core::butterfly_inv(pp);
          Core::butterfly_inv(qp);
          mint iz = mint(static_cast<uint64_t>(z)).inv();
          int u_len = static_cast<int>(p.size() + q.size()) - 1;
          int v_len = static_cast<int>(2 * q.size()) - 1;
          FPS np, nq;
          np.reserve((u_len + 1) / 2);
          for (int i = static_cast<int>(k & 1); i < u_len; i += 2) np.push_back(pp[i] * iz);
          nq.reserve((v_len + 1) / 2);
          for (int i = 0; i < v_len; i += 2) nq.push_back(qp[i] * iz);
          p = std::move(np);
          q = std::move(nq);
        }
        p.shrink();
        q.shrink();
        k >>= 1;
      }
      return p.empty() ? mint(0) : p[0] * q[0].inv();
    } else {
      while (k > 0) {
        if (p.empty()) return mint(0);
        FPS q_neg = q;
        for (size_t i = 1; i < q_neg.size(); i += 2) q_neg[i] = -q_neg[i];
        FPS u = p * q_neg;
        FPS v = q * q_neg;
        FPS np, nq;
        np.reserve((u.size() + 1) / 2);
        for (size_t i = (k & 1); i < u.size(); i += 2) np.push_back(u[i]);
        nq.reserve((v.size() + 1) / 2);
        for (size_t i = 0; i < v.size(); i += 2) nq.push_back(v[i]);
        p = std::move(np);
        q = std::move(nq);
        p.shrink();
        q.shrink();
        k >>= 1;
      }
      return p.empty() ? mint(0) : p[0] * q[0].inv();
    }
  }

  // 多項式列の全積 ∏ fs[i] を次数昇順マージで計算する (総次数 S に対し O(S log^2 S))
  static FPS prod_all(std::vector<FPS> fs) {
    if (fs.empty()) return {mint(1)};
    struct Cmp {
      const std::vector<FPS> &a;
      bool operator()(int i, int j) const { return a[i].size() > a[j].size(); }
    };
    for (const auto &f : fs) {
      if (f.empty()) return {};
    }
    std::priority_queue<int, std::vector<int>, Cmp> pq(Cmp{fs});
    for (int i = 0; i < static_cast<int>(fs.size()); ++i) pq.push(i);
    while (pq.size() > 1) {
      int i = pq.top();
      pq.pop();
      int j = pq.top();
      pq.pop();
      fs[i] *= fs[j];
      fs[j].clear();
      pq.push(i);
    }
    return std::move(fs[pq.top()]);
  }
};
