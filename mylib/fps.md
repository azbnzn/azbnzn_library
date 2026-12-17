# `FPS<mint>` (`mylib/FPS.hpp`) 使い方・レシピ集

AtCoder Library (ACL) の `atcoder::modint` とそのまま連携できる、単一ヘッダの高速 **形式的冪級数 (Formal Power Series)** ライブラリです。

---

## 1. 導入・セットアップ

```cpp
#include <atcoder/modint>
#include "mylib/FPS.hpp" // または #include "mylib/All.hpp"

using mint = atcoder::modint998244353;
using Poly = FPS<mint>;
```

- `FPS<mint>` は `std::vector<mint>` を `public` 継承しているため、`Poly f(N);`, `Poly f = {1, 2, 3};`, `f.size()`, `f[i]` など `vector` の操作がそのまま使えます。
- **係数の対応**:
  - `f[i]` が **$x^i$ の係数** を表します（`f[0]` が定数項、`f[1]` が $x$ の係数、…）。
  - `vector<mint> vec` を渡して `Poly f(vec);` とすると、`vec[i]` がそのまま $x^i$ の係数（$f(x) = \sum_{i=0}^{\text{vec.size()}-1} \text{vec}[i]\, x^i$）になります（例: `{1, 2, 3}` → $1 + 2x + 3x^2$）。
- **mod の自動判定**:
  - **NTT-friendly な静的 `modint`**（`998244353`, `167772161`, `469762049`, `754974721`, `1004535809`）: 自前 Radix-4 NTT ＋ DFT 再利用 Newton 法で最速動作します。
  - **任意 mod / 動的 `modint`**（`1000000007` や `atcoder::modint`）: 3-mod NTT (`167772161`, `469762049`, `754974721`) ＋ Garner 法へ自動フォールバックします（途中 `set_mod()` で mod を切り替えても逆元テーブルは自動追従します）。
- **疎 (Sparse) 自動高速化**:
  - `min(|f|, |g|) <= 60` の乗算は愚直 $O(|f||g|)$ へ自動分岐します。
  - `inv` / `log` / `exp` / `pow` は、`64 <= n <= 1,000,000` かつ非ゼロ項が $32$ 個以下のとき自動的に $O(n K)$ の疎パスに分岐します。

---

## 2. 公開 API クイックリファレンス

以下、出力長引数 `n` を省略（`n = -1`）すると **`this->size()`** が使われます。
> **引数 `n` と $\bmod x^n$ の意味**:
> - $\bmod x^n$ は **「無限級数の $n$ 次以降（$x^n, x^{n+1}, \dots$）をすべて無視して切り捨て、$0$ 次から $n-1$ 次の先頭 $n$ 項だけを残す」** という意味です（例: $\frac{1}{1-x} = 1 + x + x^2 + x^3 + \dots$ に `inv(3)` を使うと $\bmod x^3$ で $1 + x + x^2$ すなわち `{1, 1, 1}` が返る）。
> - つまり `n` は最高次数ではなく **「求める配列の長さ（項数）」** です。$x^M$ の係数（`f[M]`）まで欲しいときは $M+1$ 次以降を無視する $\bmod x^{M+1}$ になるため、**`n = M + 1`** を渡します。

### 2.1 基本操作・シフト・演算子

| メソッド / 演算子 | 意味・仕様 | 計算量 |
| :--- | :--- | :--- |
| `f.shrink()` | 末尾の `0` を削除（`pop_back`） | $O(\|f\|)$ |
| `f.pre(n)` | 先頭 `n` 項（$x^0 \dots x^{n-1}$）に切り詰め / `0` 埋め（`n >= 0`） | $O(n)$ |
| `f.rev()` | 係数列を反転（`std::reverse` したコピー） | $O(\|f\|)$ |
| `f.dot(g)` | Hadamard 積（`res[i] = f[i] * g[i]`、長さは $\min(\|f\|, \|g\|)$） | $O(\min(\|f\|, \|g\|))$ |
| `f.eval(x)` | Horner 法による $f(x)$ の点評価 | $O(\|f\|)$ |
| `+`, `-`, `+=`, `-=`, 単項 `-` | 多項式同士・定数 `mint` との加減算 | $O(\max(\|f\|, \|g\|))$ |
| `*`, `*=`, `v * f` | 多項式乗算（NTT / 3-mod NTT）・定数 `mint` 倍 | $O(N \log N)$ / $O(N)$ |
| `f.divmod(g)` | 多項式整除 `{q, r}` を返す（$f = q g + r$, $\deg r < \deg g$, $g \neq 0$） | $O(N \log N)$ |
| `/`, `/=`, `%`, `%=` | 多項式の商 `q`・余り `r`（および定数 `mint` での除算） | $O(N \log N)$ / $O(N)$ |
| `<<`, `<<=`, `>>`, `>>=` | $x^s$ を掛ける（左シフト）・$x^s$ で割って切り捨て（右シフト） | $O(N)$ |

### 2.2 微積・級数変換

| メソッド | 計算内容 ($\bmod x^n$) | 前提条件・戻り値注意 | 計算量 |
| :--- | :--- | :--- | :--- |
| `f.diff()` | 微分 $f'(x)$ | 長さ $\le 1$ なら空 `{}` | $O(\|f\|)$ |
| `f.integral()` | 不定積分 $\int_0^x f(t)\,dt$（定数項 `0`） | 空なら `{}` | $O(\|f\|)$ |
| `f.inv(n = -1)` | 逆元 $1 / f(x) \bmod x^n$ | **$f_0 \neq 0$ 必須** | $O(n \log n)$ |
| `f.log(n = -1)` | 対数 $\log f(x) \bmod x^n$ | **$f_0 = 1$ 必須** | $O(n \log n)$ |
| `f.exp(n = -1)` | 指数 $\exp f(x) \bmod x^n$ | **$f_0 = 0$ 必須**（空でも可） | $O(n \log n)$ |
| `f.pow(k, n = -1)` | 累乗 $f(x)^k \bmod x^n$ | **$k \ge 0$ 必須**（先頭 `0`・巨大 $k$ 対応） | $O(n \log n)$ |
| `f.sqrt(n = -1)` | 平方根 $\sqrt{f(x)} \bmod x^n$ | 解なし（奇数個の先頭 `0` や非平方剰余）時は **空 `{}`** を返す | $O(n \log n)$ |

### 2.3 疎多項式専用 API（非ゼロ項数 $K$ に対して $O(n K)$）

「$N = 5 \times 10^5$ だけど非ゼロ項は $3$〜$100$ 個だけ」という DP 遷移では、こちらを使うと NTT なしで極めて高速に動作します。

| メソッド | 意味 |
| :--- | :--- |
| `f.mul_sparse(g, n = -1)` | $f(x)g(x) \bmod x^n$（`f`, `g` のうち非ゼロ項が少ない方を使って積を取る） |
| `f.div_sparse(g, n = -1)` | べき級数としての商 $f(x)/g(x) \bmod x^n$（$g_0 \neq 0$、$g$ 側が疎なときに有効） |
| `f.inv_sparse(n = -1)` | $1 / f(x) \bmod x^n$（$f_0 \neq 0$） |
| `f.log_sparse(n = -1)` | $\log f(x) \bmod x^n$（$f_0 = 1$） |
| `f.exp_sparse(n = -1)` | $\exp f(x) \bmod x^n$（$f_0 = 0$） |
| `f.pow_sparse(k, n = -1)` | $f(x)^k \bmod x^n$（$k \ge 0$、先頭 `0` 対応） |

### 2.4 静的関数

| 関数 | 意味・仕様 | 計算量 |
| :--- | :--- | :--- |
| `Poly::bostan_mori(P, Q, k)` | $[x^k] \frac{P(x)}{Q(x)}$（$Q_0 \neq 0, k \ge 0$）を返す | $O(\|Q\| \log \|Q\| \log k)$ |
| `Poly::prod_all(fs)` | 多項式列 $\prod fs[i]$ を長さ最小のペアから順に掛けて返す（空列なら `{1}`） | $O(S \log^2 S)$ ($S = \sum \|fs[i]\|$) |

---

## 3. 実戦でハマりやすい注意点

1. **引数 `n`（項数）を書き忘れない**
   - `Poly{1, -1}.inv()` は元のサイズ `2` に切り詰められて長さが `2` しか返りません。
   - $x^M$ の係数まで欲しいときは、**最高次数 $M$ ではなく項数 `M + 1`** を渡してください：
     ```cpp
     Poly a = {1, -1};
     Poly inv_a = a.inv(M + 1); // [x^0] .. [x^M] の M+1 項が返る
     ```
2. **「多項式の割り算 (`/`)」と「べき級数の割り算 (`f / g mod x^n`)」を混同しない**
   - `f / g`（`divmod`）は $f = qg + r$ となる**多項式整除の商**（高次から順に消す割り算）です。
   - 母関数 $P(x) / Q(x) \bmod x^{N+1}$（低次から順に求める級数除算）を計算したいときは、
     `(P * Q.inv(N + 1)).pre(N + 1)` または `P.div_sparse(Q, N + 1)` を使ってください。
3. **乗算 `*` の後に `.pre(N + 1)` を忘れない**
   - `f *= g` は両者の長さを足したサイズまで伸びます。ループ内で毎回積を取るときは `f = (f * g).pre(N + 1);` として高次を切り捨てないとサイズと計算量が膨らみます。
4. **`inv` / `log` / `exp` の定数項チェック**
   - `inv`: $f[0] \neq 0$（先頭に 0 があるなら `(f >> z)` してから処理）
   - `log`: $f[0] = 1$（$f[0] = c \neq 1$ なら定数項は別処理: $\log(c \cdot g) = \log c + \log g$ だが、$\log c$ は通常有理数・整数 mod 上に定義できないため注意）
   - `exp`: $f[0] = 0$（定数項 $c \neq 0$ なら $e^c$ が必要になる）
5. **`sqrt` が空を返すケース**
   - 解が存在しない場合、`f.sqrt(n)` はサイズ `0` の空 `FPS` を返します。必ず `if (s.empty())` で判定してください。
6. **シフト量 `<<` / `>>` の計算に注意**
   - `<< s` は `s < 0` なら `>> (-s)` として動作します（逆も同様）。`s == 0` なら無変更です。

---

## 4. コンテスト頻出レシピ集

### レシピ 1: ナップサック・部分和問題（`prod_all` & `log`/`exp` テク）

重さ $a_1, a_2, \dots, a_M$ の品物を 1 個ずつ選んで総和 $S$ ($0 \le S \le N$) を作る場合の数、すなわち $\prod_{i=1}^M (1 + x^{a_i}) \bmod x^{N+1}$ を求めます。

#### パターン A: $\sum a_i$ が小さい / 品物種類が少ない → `prod_all`
```cpp
vector<Poly> fs;
fs.reserve(M);
for (int a : A) {
    if (a > N) continue;
    Poly p(a + 1, 0);
    p[0] = 1;
    p[a] = 1;
    fs.push_back(std::move(p));
}
Poly ans = Poly::prod_all(std::move(fs)).pre(N + 1);
// ans[s] = 和が s になる選び方
```

#### パターン B: $N, M \le 5 \times 10^5$ の標準テクニック（$\log$ を取って足してから `exp`）
恒等式 $\ln(1 + x^a) = \sum_{k=1}^{\infty} \frac{(-1)^{k-1}}{k} x^{ak}$ を使うと、重複品物もまとめて $O(N \log N)$ で処理できます。
```cpp
// cnt[a] = 重さ a の品物の個数 (a >= 1)
vector<int> cnt(N + 1, 0);
for (int a : A) if (1 <= a && a <= N) cnt[a]++;

// 線形逆元を用意しておくと高速
vector<mint> inv(N + 1, 1);
for (int i = 2; i <= N; ++i) inv[i] = -inv[mint::mod() % i] * mint(mint::mod() / i);

Poly sum_log(N + 1, 0);
for (int a = 1; a <= N; ++a) {
    if (cnt[a] == 0) continue;
    mint c = cnt[a];
    for (int k = 1; a * k <= N; ++k) {
        mint term = c * inv[k];
        if (k & 1) sum_log[a * k] += term;
        else       sum_log[a * k] -= term;
    }
}
Poly ans = sum_log.exp(N + 1);
```
> **個数制限なし**（$\prod \frac{1}{1 - x^a}$）なら符号がすべて `+`、**$d_a$ 個以下**（$\prod \frac{1 - x^{(d_a+1)a}}{1 - x^a}$）なら $(d_a+1)a$ の倍数次を同様に引くだけです。

---

### レシピ 2: 疎な有理式・二項展開の高次計算（$O(NK)$）

たとえば $[x^S] \frac{(1 - x^M)^N}{(1 - x)^N}$ のように、分母・分子の非ゼロ項が数個しかない式を $S$ 次まで一気に求めたいとき:

```cpp
// f = (1 - x^M)^N, g = (1 - x)^N を求める（両方非ゼロ項が多くなるので注意）
// ただし「1 - x^M」「1 - x」そのものは K=2 の疎多項式なので、
//   log((1 - x^M)^N) = N * log(1 - x^M) -> exp
// あるいは pow_sparse / div_sparse をそのまま組み合わせられる

Poly num_base(M + 1, 0);
num_base[0] = 1; num_base[M] = -1;
Poly num = num_base.pow_sparse(N, S + 1); // O(S * 2) で (1 - x^M)^N を計算

Poly den_base = {1, -1};
Poly den = den_base.pow_sparse(N, S + 1); // O(S * 2) で (1 - x)^N を計算

// den 自体は密なので div は通常 inv を使う（疎な分母なら div_sparse を使う）
Poly ans = (num * den.inv(S + 1)).pre(S + 1);
```

また、DP 漸化式 $dp[i] = \sum_{j \in D} c_j \cdot dp[i - j] + b_i$（$|D| \le 100$ 程度）なら、
$$F(x) = \frac{B(x)}{1 - \sum_{j \in D} c_j x^j}$$
として **`B.div_sparse(Q, N + 1)`** 一発で $O(N |D|)$ で求まります。

```cpp
Poly Q(N + 1, 0);
Q[0] = 1;
for (auto [j, cj] : transitions) Q[j] -= cj;
Poly dp = B.div_sparse(Q, N + 1);
```

---

### レシピ 3: Bostan-Mori 法で線形漸化式の第 $K$ 項 ($K \le 10^{18}$)

長さ $d$ の線形漸化式
$$a_n = \sum_{i=1}^{d} c_i a_{n - i} \quad (n \ge d)$$
の母関数は $A(x) = \frac{P(x)}{Q(x)}$ で表せます:
- $Q(x) = 1 - \sum_{i=1}^d c_i x^i$
- $P(x) = (A_{\text{init}}(x) Q(x)) \bmod x^d$（$A_{\text{init}}$ は初項 $a_0, \dots, a_{d-1}$）

```cpp
// a[0..d-1] と遷移係数 c[1..d] が与えられたとき a[K] を O(d log d log K) で求める
Poly Q(d + 1, 0);
Q[0] = 1;
for (int i = 1; i <= d; ++i) Q[i] = -c[i];

Poly init(a.begin(), a.begin() + d);
Poly P = (init * Q).pre(d);

mint a_K = Poly::bostan_mori(P, Q, K);
```

---

### レシピ 4: 指数型母関数 (EGF) + `BiCoef<mint>` との連携

ラベル付きオブジェクトの数え上げ（連結グラフ数え上げなど）では、`BiCoef<mint>` と組み合わせて `exp` / `log` を使います。

```cpp
#include "mylib/BiCoef.hpp"
#include "mylib/FPS.hpp"

BiCoef<mint> bc(N);

// 例: 1成分の重み・個数配列 g[k] から、全集合の分割和 f[N] = N! [x^N] exp(∑ g[k]/k! x^k)
Poly egf(N + 1, 0);
for (int k = 1; k <= N; ++k) egf[k] = g[k] * bc.inv_fact(k);

Poly res_egf = egf.exp(N + 1);
mint ans = res_egf[N] * bc.fact(N);

// 逆に、全パターン tot[k] から連結成分のみ conn[k] を復元したいときは log:
// tot_egf[0] = 1, tot_egf[k] = tot[k] / k! -> conn_egf = tot_egf.log(N + 1)
```

---

### レシピ 5: 多項式剰余 `%` を使った巨大 $K$ の線形漸化式・Fiduccia 法

同じ漸化式で **複数の $K$** ではなく **全 $a_0 \dots a_{d-1}$ への線型結合表現（$x^K \bmod R(x)$）** が欲しいときは多項式剰余 `%` で繰り返し二乗法ができます（単一項なら Bostan-Mori の方が通常 2 倍高速）。

```cpp
// x^K mod M(x) を O(d log d log K) で計算
Poly poly_pow_mod(long long K, const Poly &M) {
    Poly res = {1}, base = {0, 1};
    while (K > 0) {
        if (K & 1) res = (res * base) % M;
        K >>= 1;
        if (K > 0) base = (base * base) % M;
    }
    return res;
}
```

---

### レシピ 6: `sqrt` を使った二次方程式の級数解（例: カタラン数型母関数）

母関数が $C(x) = 1 + x C(x)^2 \iff C(x) = \frac{1 - \sqrt{1 - 4x}}{2x}$ のような形になったとき:

```cpp
Poly one_minus_4x = {1, -4};
Poly sq = one_minus_4x.sqrt(N + 2); // 解がない場合は sq.empty()
Poly num = Poly{1} - sq;            // num[0] == 0 になる
Poly C = (num >> 1) * mint(2).inv();
C = C.pre(N + 1);                   // C[n] = n 番目のカタラン数
```

---

### レシピ 7: 任意 mod (`1000000007` や実行時 `mod`) での使用

型を変えるだけで、書き方は `998244353` と **1 文字も変わりません**。

```cpp
// 10^9 + 7
using mint107 = atcoder::modint1000000007;
FPS<mint107> f = {1, 2, 3};
auto g = f.inv(N + 1); // 内部で自動的に 3-mod NTT + Garner 法が動く

// 実行時入力の動的 mod (atcoder::modint)
int M;
cin >> M;
atcoder::modint::set_mod(M);
FPS<atcoder::modint> h = {0, 1, 2};
auto eh = h.exp(N + 1); // M が素数で N < M なら動作
```

> **注意**: `1000000007` 等の任意 mod は 3-mod NTT を通すため、`998244353` 比で定数倍が約 3〜4 倍になります（$N \le 10^5$ 程度なら余裕、$N = 5 \times 10^5$ の `exp` 連打は 2 秒制限だとシビアな場合があるため適宜注意）。また `inv` / `log` / `exp` は最大次数 $< \text{mod}$ が前提です。

---

## 5. ローカル速度目安 (`clang++ -O3`, `modint998244353`)

実測環境: Apple Silicon Mac / `clang++ -std=c++17 -O3`（単発計測値）

| 操作 | $N = 200{,}000$ | $N = 500{,}000$ |
| :--- | :---: | :---: |
| 乗算 `f * g` | 10.3 ms | 20.6 ms |
| 逆元 `f.inv(N)` | 14.6 ms | 32.0 ms |
| 対数 `f.log(N)` | 25.7 ms | 53.6 ms |
| 指数 `f.exp(N)` | 28.6 ms | 60.0 ms |
| 累乗 `f.pow(k, N)` | 54.1 ms | 113.8 ms |
| 平方根 `f.sqrt(N)` | 48.5 ms | 100.4 ms |
| 多項式除算 `divmod(2N, N)` | 36.1 ms | 75.5 ms |
| 疎指数 `exp_sparse(N)` ($K=5$) | 1.83 ms | 4.49 ms |

- **Bostan-Mori** ($d = 100{,}000,\ k = 10^{18}$): **522.1 ms**
