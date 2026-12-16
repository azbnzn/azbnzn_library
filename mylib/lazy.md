# ACL `atcoder::lazy_segtree` テンプレート集

`atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>` 用のコピペテンプレート集です。

> **使い方の注意**
> - **`composition(f, g)` の順番**: ACL では **先に `g`、後から `f`** を適用する合成関数 $f \circ g$（すなわち $f(g(x))$）を書きます。
> - **`size`（区間長）を含む場合**: 初期配列 `vector<S>(n)` 作成時に各要素の `size = 1` を入れ忘れないでください。
> - **ヘッダ**: 各スニペットは `#include <atcoder/lazysegtree>`（モジュロ版は `#include <atcoder/modint>`）を前提としています。

## 目次

- [1. 区間更新 (`A[i] = x`)](#1-区間更新-aix)
- [2. 区間加算 (`A[i] += x`)](#2-区間加算-aix)
- [3. 区間加算 ＋ 区間更新（併用）](#3-区間加算--区間更新併用)
- [4. 区間アフィン変換・定数倍 (`A[i] = b * A[i] + c`)](#4-区間アフィン変換定数倍-aib--aic)
- [5. 区間 chmin / chmax / クランプ](#5-区間-chmin--chmax--クランプ)
- [6. 0/1 反転・ビット演算系](#6-01-反転ビット演算系)
- [7. 等差数列加算・2配列内積・履歴和](#7-等差数列加算2配列内積履歴和)
- [8. 文字列・括弧列・行列作用](#8-文字列括弧列行列作用)
- [9. `lazy_segtree` 単体では直接できない代表例](#9-lazy_segtree-単体では直接できない代表例)

---

## 1. 区間更新 (`A[i] = x`)

<details><summary>区間更新・区間和</summary>

```cpp
struct S {
    long long value;
    long long size;
};
using F = long long;

const F ID = 4e18; // 更新で絶対に使われない値を指定

S op(S a, S b) {
    return {a.value + b.value, a.size + b.size};
}
S e() {
    return {0, 0};
}
S mapping(F f, S x) {
    if (f == ID) return x;
    return {f * x.size, x.size};
}
F composition(F f, F g) {
    if (f == ID) return g;
    return f;
}
F id() {
    return ID;
}
// 初期化: vector<S> init(n); init[i] = {a[i], 1};
// atcoder::lazy_segtree<S, op, e, F, mapping, composition, id> seg(init);
```

</details>

<details><summary>区間更新・区間最小値</summary>

```cpp
using S = long long;
using F = long long;

const S INF = 2e18;
const F ID = 4e18; // 更新で絶対に使われない値を指定

S op(S a, S b) {
    return std::min(a, b);
}
S e() {
    return INF;
}
S mapping(F f, S x) {
    if (f == ID) return x;
    return f;
}
F composition(F f, F g) {
    if (f == ID) return g;
    return f;
}
F id() {
    return ID;
}
// atcoder::lazy_segtree<S, op, e, F, mapping, composition, id> seg(init);
```

</details>

<details><summary>区間更新・区間最大値</summary>

```cpp
using S = long long;
using F = long long;

const S INF = 2e18;
const F ID = 4e18; // 更新で絶対に使われない値を指定

S op(S a, S b) {
    return std::max(a, b);
}
S e() {
    return -INF;
}
S mapping(F f, S x) {
    if (f == ID) return x;
    return f;
}
F composition(F f, F g) {
    if (f == ID) return g;
    return f;
}
F id() {
    return ID;
}
// atcoder::lazy_segtree<S, op, e, F, mapping, composition, id> seg(init);
```

</details>

<details><summary>区間更新・区間最小値と最大値</summary>

```cpp
struct S {
    long long mn;
    long long mx;
};
using F = long long;

const long long INF = 2e18;
const F ID = 4e18;

S op(S a, S b) {
    return {std::min(a.mn, b.mn), std::max(a.mx, b.mx)};
}
S e() {
    return {INF, -INF};
}
S mapping(F f, S x) {
    if (f == ID || x.mn > x.mx) return x;
    return {f, f};
}
F composition(F f, F g) {
    if (f == ID) return g;
    return f;
}
F id() {
    return ID;
}
// 初期化: init[i] = {a[i], a[i]};
// atcoder::lazy_segtree<S, op, e, F, mapping, composition, id> seg(init);
```

</details>

<details><summary>区間更新・区間最小値とその個数</summary>

```cpp
struct S {
    long long val;
    long long cnt;
    long long size;
};
using F = long long;

const long long INF = 2e18;
const F ID = 4e18;

S op(S a, S b) {
    if (a.size == 0) return b;
    if (b.size == 0) return a;
    if (a.val < b.val) return {a.val, a.cnt, a.size + b.size};
    if (b.val < a.val) return {b.val, b.cnt, a.size + b.size};
    return {a.val, a.cnt + b.cnt, a.size + b.size};
}
S e() {
    return {INF, 0, 0};
}
S mapping(F f, S x) {
    if (f == ID || x.size == 0) return x;
    return {f, x.size, x.size};
}
F composition(F f, F g) {
    if (f == ID) return g;
    return f;
}
F id() {
    return ID;
}
// 初期化: init[i] = {a[i], 1, 1};
// atcoder::lazy_segtree<S, op, e, F, mapping, composition, id> seg(init);
```

</details>

<details><summary>区間更新・区間最小値とその最左添字 (ArgMin)</summary>

```cpp
struct S {
    long long val;
    int idx;      // 区間最小値の最左添字
    int left_idx; // 区間自体の左端添字
};
using F = long long;

const long long INF = 2e18;
const F ID = 4e18;

S op(S a, S b) {
    if (a.left_idx == -1) return b;
    if (b.left_idx == -1) return a;
    if (a.val <= b.val) return {a.val, a.idx, a.left_idx};
    return {b.val, b.idx, a.left_idx};
}
S e() {
    return {INF, -1, -1};
}
S mapping(F f, S x) {
    if (f == ID || x.left_idx == -1) return x;
    return {f, x.left_idx, x.left_idx};
}
F composition(F f, F g) {
    if (f == ID) return g;
    return f;
}
F id() {
    return ID;
}
// 初期化: init[i] = {a[i], i, i};
// atcoder::lazy_segtree<S, op, e, F, mapping, composition, id> seg(init);
```

</details>

<details><summary>区間更新・区間AND</summary>

```cpp
using S = unsigned long long;
using F = long long;

const F ID = -1; // 更新値が非負整数 (0 <= f) の場合

S op(S a, S b) {
    return a & b;
}
S e() {
    return ~0ULL;
}
S mapping(F f, S x) {
    if (f == ID) return x;
    return static_cast<unsigned long long>(f);
}
F composition(F f, F g) {
    if (f == ID) return g;
    return f;
}
F id() {
    return ID;
}
// atcoder::lazy_segtree<S, op, e, F, mapping, composition, id> seg(init);
```

</details>

<details><summary>区間更新・区間OR</summary>

```cpp
using S = unsigned long long;
using F = long long;

const F ID = -1; // 更新値が非負整数 (0 <= f) の場合

S op(S a, S b) {
    return a | b;
}
S e() {
    return 0ULL;
}
S mapping(F f, S x) {
    if (f == ID) return x;
    return static_cast<unsigned long long>(f);
}
F composition(F f, F g) {
    if (f == ID) return g;
    return f;
}
F id() {
    return ID;
}
// atcoder::lazy_segtree<S, op, e, F, mapping, composition, id> seg(init);
```

</details>

<details><summary>区間更新・区間XOR</summary>

```cpp
struct S {
    unsigned long long val;
    int size;
};
using F = long long;

const F ID = -1; // 更新値が非負整数 (0 <= f) の場合

S op(S a, S b) {
    return {a.val ^ b.val, a.size + b.size};
}
S e() {
    return {0ULL, 0};
}
S mapping(F f, S x) {
    if (f == ID) return x;
    return {(x.size & 1) ? static_cast<unsigned long long>(f) : 0ULL, x.size};
}
F composition(F f, F g) {
    if (f == ID) return g;
    return f;
}
F id() {
    return ID;
}
// 初期化: init[i] = {(unsigned long long)a[i], 1};
// atcoder::lazy_segtree<S, op, e, F, mapping, composition, id> seg(init);
```

</details>

<details><summary>区間更新・区間二乗和</summary>

```cpp
struct S {
    long long sq_sum;
    long long sum;
    long long size;
};
using F = long long;

const F ID = 4e18;

S op(S a, S b) {
    return {a.sq_sum + b.sq_sum, a.sum + b.sum, a.size + b.size};
}
S e() {
    return {0, 0, 0};
}
S mapping(F f, S x) {
    if (f == ID || x.size == 0) return x;
    return {f * f * x.size, f * x.size, x.size};
}
F composition(F f, F g) {
    if (f == ID) return g;
    return f;
}
F id() {
    return ID;
}
// 初期化: init[i] = {a[i] * a[i], a[i], 1};
// atcoder::lazy_segtree<S, op, e, F, mapping, composition, id> seg(init);
```

</details>

<details><summary>区間更新・区間最大連続部分和（空部分列なし / 負数のみ可）</summary>

```cpp
struct S {
    long long sum;
    long long pref;
    long long suf;
    long long ans;
    long long size;
};
using F = long long;

const F ID = 4e18;

S op(S a, S b) {
    if (a.size == 0) return b;
    if (b.size == 0) return a;
    return {
        a.sum + b.sum,
        std::max(a.pref, a.sum + b.pref),
        std::max(b.suf, b.sum + a.suf),
        std::max({a.ans, b.ans, a.suf + b.pref}),
        a.size + b.size
    };
}
S e() {
    return {0, 0, 0, 0, 0};
}
S mapping(F f, S x) {
    if (f == ID || x.size == 0) return x;
    long long s = f * x.size;
    long long best = (f >= 0 ? s : f);
    return {s, best, best, best, x.size};
}
F composition(F f, F g) {
    if (f == ID) return g;
    return f;
}
F id() {
    return ID;
}
// 初期化: init[i] = {a[i], a[i], a[i], a[i], 1};
// 空部分列を許す場合は取得時に std::max(0LL, seg.prod(l, r).ans) とする
// atcoder::lazy_segtree<S, op, e, F, mapping, composition, id> seg(init);
```

</details>

---

## 2. 区間加算 (`A[i] += x`)

<details><summary>区間加算・区間和</summary>

```cpp
struct S {
    long long value;
    long long size;
};
using F = long long;

S op(S a, S b) {
    return {a.value + b.value, a.size + b.size};
}
S e() {
    return {0, 0};
}
S mapping(F f, S x) {
    return {x.value + f * x.size, x.size};
}
F composition(F f, F g) {
    return f + g;
}
F id() {
    return 0;
}
// 初期化: init[i] = {a[i], 1};
// atcoder::lazy_segtree<S, op, e, F, mapping, composition, id> seg(init);
```

</details>

<details><summary>区間加算・区間最小値</summary>

```cpp
using S = long long;
using F = long long;

const S INF = 2e18;

S op(S a, S b) {
    return std::min(a, b);
}
S e() {
    return INF;
}
S mapping(F f, S x) {
    if (x == INF) return x;
    return x + f;
}
F composition(F f, F g) {
    return f + g;
}
F id() {
    return 0;
}
// atcoder::lazy_segtree<S, op, e, F, mapping, composition, id> seg(init);
```

</details>

<details><summary>区間加算・区間最大値</summary>

```cpp
using S = long long;
using F = long long;

const S INF = 2e18;

S op(S a, S b) {
    return std::max(a, b);
}
S e() {
    return -INF;
}
S mapping(F f, S x) {
    if (x == -INF) return x;
    return x + f;
}
F composition(F f, F g) {
    return f + g;
}
F id() {
    return 0;
}
// atcoder::lazy_segtree<S, op, e, F, mapping, composition, id> seg(init);
```

</details>

<details><summary>区間加算・区間最小値と最大値</summary>

```cpp
struct S {
    long long mn;
    long long mx;
};
using F = long long;

const long long INF = 2e18;

S op(S a, S b) {
    return {std::min(a.mn, b.mn), std::max(a.mx, b.mx)};
}
S e() {
    return {INF, -INF};
}
S mapping(F f, S x) {
    if (x.mn > x.mx) return x;
    return {x.mn + f, x.mx + f};
}
F composition(F f, F g) {
    return f + g;
}
F id() {
    return 0;
}
// 初期化: init[i] = {a[i], a[i]};
// atcoder::lazy_segtree<S, op, e, F, mapping, composition, id> seg(init);
```

</details>

<details><summary>区間加算・区間最小値とその個数</summary>

```cpp
struct S {
    long long val;
    long long cnt;
};
using F = long long;

const long long INF = 2e18;

S op(S a, S b) {
    if (a.val < b.val) return a;
    if (b.val < a.val) return b;
    return {a.val, a.cnt + b.cnt};
}
S e() {
    return {INF, 0};
}
S mapping(F f, S x) {
    if (x.cnt == 0) return x;
    return {x.val + f, x.cnt};
}
F composition(F f, F g) {
    return f + g;
}
F id() {
    return 0;
}
// 初期化: init[i] = {a[i], 1}; (値 0 の個数数え上げで頻出)
// atcoder::lazy_segtree<S, op, e, F, mapping, composition, id> seg(init);
```

</details>

<details><summary>区間加算・区間最小値とその添字</summary>

```cpp
struct S {
    long long val;
    int idx;
};
using F = long long;

const long long INF = 2e18;

S op(S a, S b) {
    if (a.idx == -1) return b;
    if (b.idx == -1) return a;
    if (a.val <= b.val) return a; // 同値で最右が欲しければ < にする
    return b;
}
S e() {
    return {INF, -1};
}
S mapping(F f, S x) {
    if (x.idx == -1) return x;
    return {x.val + f, x.idx};
}
F composition(F f, F g) {
    return f + g;
}
F id() {
    return 0;
}
// 初期化: init[i] = {a[i], i};
// atcoder::lazy_segtree<S, op, e, F, mapping, composition, id> seg(init);
```

</details>

<details><summary>区間加算・区間二乗和</summary>

```cpp
struct S {
    long long sq_sum;
    long long sum;
    long long size;
};
using F = long long;

S op(S a, S b) {
    return {a.sq_sum + b.sq_sum, a.sum + b.sum, a.size + b.size};
}
S e() {
    return {0, 0, 0};
}
S mapping(F f, S x) {
    return {
        x.sq_sum + 2 * f * x.sum + f * f * x.size,
        x.sum + f * x.size,
        x.size
    };
}
F composition(F f, F g) {
    return f + g;
}
F id() {
    return 0;
}
// 初期化: init[i] = {a[i] * a[i], a[i], 1};
// atcoder::lazy_segtree<S, op, e, F, mapping, composition, id> seg(init);
```

</details>

<details><summary>区間加算・区間三乗和</summary>

```cpp
struct S {
    long long cb_sum;
    long long sq_sum;
    long long sum;
    long long size;
};
using F = long long;

S op(S a, S b) {
    return {
        a.cb_sum + b.cb_sum,
        a.sq_sum + b.sq_sum,
        a.sum + b.sum,
        a.size + b.size
    };
}
S e() {
    return {0, 0, 0, 0};
}
S mapping(F f, S x) {
    return {
        x.cb_sum + 3 * f * x.sq_sum + 3 * f * f * x.sum + f * f * f * x.size,
        x.sq_sum + 2 * f * x.sum + f * f * x.size,
        x.sum + f * x.size,
        x.size
    };
}
F composition(F f, F g) {
    return f + g;
}
F id() {
    return 0;
}
// 初期化: init[i] = {a[i] * a[i] * a[i], a[i] * a[i], a[i], 1};
// atcoder::lazy_segtree<S, op, e, F, mapping, composition, id> seg(init);
```

</details>

<details><summary>区間加算・重み付き和 Σ(i * A[i])</summary>

```cpp
struct S {
    long long sum;     // sum(A[i])
    long long wsum;    // sum(i * A[i])
    long long idx_sum; // sum(i)
    long long size;
};
using F = long long;

S op(S a, S b) {
    return {a.sum + b.sum, a.wsum + b.wsum, a.idx_sum + b.idx_sum, a.size + b.size};
}
S e() {
    return {0, 0, 0, 0};
}
S mapping(F f, S x) {
    return {x.sum + f * x.size, x.wsum + f * x.idx_sum, x.idx_sum, x.size};
}
F composition(F f, F g) {
    return f + g;
}
F id() {
    return 0;
}
// 初期化: init[i] = {a[i], i * a[i], i, 1};
// 区間 [l, r) の sum((i - l + 1) * A[i]) は wsum - (l - 1) * sum で O(1) 取得できる
// atcoder::lazy_segtree<S, op, e, F, mapping, composition, id> seg(init);
```

</details>

---

## 3. 区間加算 ＋ 区間更新（併用）

<details><summary>区間加算 ＋ 区間更新 ・ 区間和</summary>

```cpp
struct S {
    long long val;
    long long size;
};
struct F {
    bool has_set;
    long long set_val;
    long long add_val;
};

S op(S a, S b) {
    return {a.val + b.val, a.size + b.size};
}
S e() {
    return {0, 0};
}
S mapping(F f, S x) {
    if (x.size == 0) return x;
    long long v = f.has_set ? f.set_val * x.size : x.val;
    return {v + f.add_val * x.size, x.size};
}
F composition(F f, F g) {
    if (f.has_set) return f;
    return {g.has_set, g.set_val, g.add_val + f.add_val};
}
F id() {
    return {false, 0, 0};
}
// 区間更新 x: seg.apply(l, r, {true, x, 0});
// 区間加算 x: seg.apply(l, r, {false, 0, x});
// atcoder::lazy_segtree<S, op, e, F, mapping, composition, id> seg(init);
```

</details>

<details><summary>区間加算 ＋ 区間更新 ・ 区間最小値 / 最大値</summary>

```cpp
struct S {
    long long mn;
    long long mx;
};
struct F {
    bool has_set;
    long long set_val;
    long long add_val;
};

const long long INF = 2e18;

S op(S a, S b) {
    return {std::min(a.mn, b.mn), std::max(a.mx, b.mx)};
}
S e() {
    return {INF, -INF};
}
S mapping(F f, S x) {
    if (x.mn > x.mx) return x;
    long long mn = f.has_set ? f.set_val : x.mn;
    long long mx = f.has_set ? f.set_val : x.mx;
    return {mn + f.add_val, mx + f.add_val};
}
F composition(F f, F g) {
    if (f.has_set) return f;
    return {g.has_set, g.set_val, g.add_val + f.add_val};
}
F id() {
    return {false, 0, 0};
}
// 初期化: init[i] = {a[i], a[i]};
// 区間更新 x: seg.apply(l, r, {true, x, 0});
// 区間加算 x: seg.apply(l, r, {false, 0, x});
// atcoder::lazy_segtree<S, op, e, F, mapping, composition, id> seg(init);
```

</details>

---

## 4. 区間アフィン変換・定数倍 (`A[i] = b * A[i] + c`)

<details><summary>区間アフィン変換・区間和 (modint998244353)</summary>

```cpp
using mint = atcoder::modint998244353;

struct S {
    mint val;
    long long size;
};
struct F {
    mint b, c; // x -> b * x + c
};

S op(S a, S b) {
    return {a.val + b.val, a.size + b.size};
}
S e() {
    return {0, 0};
}
S mapping(F f, S x) {
    return {f.b * x.val + f.c * x.size, x.size};
}
F composition(F f, F g) {
    return {f.b * g.b, f.b * g.c + f.c};
}
F id() {
    return {1, 0};
}
// 区間更新 x は {0, x}, 区間加算 x は {1, x}, 定数倍 x は {x, 0} としてすべて併用可能
// atcoder::lazy_segtree<S, op, e, F, mapping, composition, id> seg(init);
```

</details>

<details><summary>区間アフィン変換・区間二乗和 (modint998244353)</summary>

```cpp
using mint = atcoder::modint998244353;

struct S {
    mint sq_sum;
    mint sum;
    long long size;
};
struct F {
    mint b, c; // x -> b * x + c
};

S op(S a, S b) {
    return {a.sq_sum + b.sq_sum, a.sum + b.sum, a.size + b.size};
}
S e() {
    return {0, 0, 0};
}
S mapping(F f, S x) {
    return {
        f.b * f.b * x.sq_sum + 2 * f.b * f.c * x.sum + f.c * f.c * x.size,
        f.b * x.sum + f.c * x.size,
        x.size
    };
}
F composition(F f, F g) {
    return {f.b * g.b, f.b * g.c + f.c};
}
F id() {
    return {1, 0};
}
// 初期化: init[i] = {mint(a[i]) * a[i], mint(a[i]), 1};
// atcoder::lazy_segtree<S, op, e, F, mapping, composition, id> seg(init);
```

</details>

<details><summary>区間アフィン変換（負の係数対応）・区間最小値と最大値</summary>

```cpp
struct S {
    long long mn;
    long long mx;
};
struct F {
    long long b, c; // x -> b * x + c
};

const long long INF = 2e18;

S op(S a, S b) {
    return {std::min(a.mn, b.mn), std::max(a.mx, b.mx)};
}
S e() {
    return {INF, -INF};
}
S mapping(F f, S x) {
    if (x.mn > x.mx) return x;
    long long v1 = f.b * x.mn + f.c;
    long long v2 = f.b * x.mx + f.c;
    return {std::min(v1, v2), std::max(v1, v2)};
}
F composition(F f, F g) {
    return {f.b * g.b, f.b * g.c + f.c};
}
F id() {
    return {1, 0};
}
// b < 0 の反転にも対応（例: 区間符号反転 A[i] = -A[i] は F{-1, 0}）
// オーバーフローしやすい場合は long long を __int128_t 等に変更
// atcoder::lazy_segtree<S, op, e, F, mapping, composition, id> seg(init);
```

</details>

<details><summary>区間定数倍 (A[i] *= c)・区間積 (modint998244353)</summary>

```cpp
using mint = atcoder::modint998244353;

struct S {
    mint prod;
    long long size;
};
using F = mint;

S op(S a, S b) {
    return {a.prod * b.prod, a.size + b.size};
}
S e() {
    return {1, 0};
}
S mapping(F f, S x) {
    return {x.prod * f.pow(x.size), x.size};
}
F composition(F f, F g) {
    return f * g;
}
F id() {
    return 1;
}
// 初期化: init[i] = {mint(a[i]), 1};
// atcoder::lazy_segtree<S, op, e, F, mapping, composition, id> seg(init);
```

</details>

---

## 5. 区間 chmin / chmax / クランプ

> **注意**: 区間 `chmin` / `chmax` で「区間和」も欲しい場合は `lazy_segtree` では不可のため [SegTreeBeats.hpp](file:///Users/satoyuma/Atcoder/include/mylib/SegTreeBeats.hpp) を使用してください。最小値・最大値のみなら `lazy_segtree` で高速に処理できます。

<details><summary>区間 chmin・区間最小値 / 最大値</summary>

```cpp
struct S {
    long long mn;
    long long mx;
};
using F = long long;

const long long INF = 2e18;

S op(S a, S b) {
    return {std::min(a.mn, b.mn), std::max(a.mx, b.mx)};
}
S e() {
    return {INF, -INF};
}
S mapping(F f, S x) {
    if (x.mn > x.mx) return x;
    return {std::min(x.mn, f), std::min(x.mx, f)};
}
F composition(F f, F g) {
    return std::min(f, g);
}
F id() {
    return INF;
}
// 初期化: init[i] = {a[i], a[i]};
// atcoder::lazy_segtree<S, op, e, F, mapping, composition, id> seg(init);
```

</details>

<details><summary>区間 chmax・区間最小値 / 最大値</summary>

```cpp
struct S {
    long long mn;
    long long mx;
};
using F = long long;

const long long INF = 2e18;

S op(S a, S b) {
    return {std::min(a.mn, b.mn), std::max(a.mx, b.mx)};
}
S e() {
    return {INF, -INF};
}
S mapping(F f, S x) {
    if (x.mn > x.mx) return x;
    return {std::max(x.mn, f), std::max(x.mx, f)};
}
F composition(F f, F g) {
    return std::max(f, g);
}
F id() {
    return -INF;
}
// 初期化: init[i] = {a[i], a[i]};
// atcoder::lazy_segtree<S, op, e, F, mapping, composition, id> seg(init);
```

</details>

<details><summary>区間クランプ (chmin + chmax + add + set)・区間最小値 / 最大値</summary>

```cpp
struct S {
    long long mn;
    long long mx;
};
struct F {
    long long add, lo, hi; // x -> clamp(x + add, lo, hi)
};

const long long INF = 2e18;

long long sadd(long long a, long long b) {
    if (a <= -INF) return -INF;
    if (a >= INF) return INF;
    __int128_t res = static_cast<__int128_t>(a) + b;
    if (res <= -INF) return -INF;
    if (res >= INF) return INF;
    return static_cast<long long>(res);
}

S op(S a, S b) {
    return {std::min(a.mn, b.mn), std::max(a.mx, b.mx)};
}
S e() {
    return {INF, -INF};
}
S mapping(F f, S x) {
    if (x.mn > x.mx) return x;
    long long mn = std::clamp(sadd(x.mn, f.add), f.lo, f.hi);
    long long mx = std::clamp(sadd(x.mx, f.add), f.lo, f.hi);
    return {mn, mx};
}
F composition(F f, F g) {
    return {
        sadd(g.add, f.add),
        std::clamp(sadd(g.lo, f.add), f.lo, f.hi),
        std::clamp(sadd(g.hi, f.add), f.lo, f.hi)
    };
}
F id() {
    return {0, -INF, INF};
}
// add(x):   {x, -INF, INF}
// chmax(x): {0, x, INF}
// chmin(x): {0, -INF, x}
// assign(x):{0, x, x}
// atcoder::lazy_segtree<S, op, e, F, mapping, composition, id> seg(init);
```

</details>

---

## 6. 0/1 反転・ビット演算系

<details><summary>区間 0/1 反転 (Flip)・区間 1 の個数 (和)</summary>

```cpp
struct S {
    long long ones;
    long long size;
};
using F = bool;

S op(S a, S b) {
    return {a.ones + b.ones, a.size + b.size};
}
S e() {
    return {0, 0};
}
S mapping(F f, S x) {
    if (!f) return x;
    return {x.size - x.ones, x.size};
}
F composition(F f, F g) {
    return f ^ g;
}
F id() {
    return false;
}
// 初期化: init[i] = {a[i], 1}; (a[i] ∈ {0, 1})
// 反転: seg.apply(l, r, true);
// atcoder::lazy_segtree<S, op, e, F, mapping, composition, id> seg(init);
```

</details>

<details><summary>区間 0/1 反転 (Flip)・区間転倒数 (ACL Practice L)</summary>

```cpp
struct S {
    long long zero;
    long long one;
    long long inv;
};
using F = bool;

S op(S a, S b) {
    return {
        a.zero + b.zero,
        a.one + b.one,
        a.inv + b.inv + a.one * b.zero
    };
}
S e() {
    return {0, 0, 0};
}
S mapping(F f, S x) {
    if (!f) return x;
    return {x.one, x.zero, x.zero * x.one - x.inv};
}
F composition(F f, F g) {
    return f ^ g;
}
F id() {
    return false;
}
// 初期化: a[i] == 0 -> {1, 0, 0}, a[i] == 1 -> {0, 1, 0}
// atcoder::lazy_segtree<S, op, e, F, mapping, composition, id> seg(init);
```

</details>

<details><summary>区間 0/1 反転 (Flip)・最長連続 1 の長さ</summary>

```cpp
struct S {
    int len;
    int l0, r0, m0;
    int l1, r1, m1;
};
using F = bool;

S op(S a, S b) {
    return {
        a.len + b.len,
        (a.l0 == a.len) ? a.len + b.l0 : a.l0,
        (b.r0 == b.len) ? b.len + a.r0 : b.r0,
        std::max({a.m0, b.m0, a.r0 + b.l0}),
        (a.l1 == a.len) ? a.len + b.l1 : a.l1,
        (b.r1 == b.len) ? b.len + a.r1 : b.r1,
        std::max({a.m1, b.m1, a.r1 + b.l1})
    };
}
S e() {
    return {0, 0, 0, 0, 0, 0, 0};
}
S mapping(F f, S x) {
    if (!f) return x;
    return {x.len, x.l1, x.r1, x.m1, x.l0, x.r0, x.m0};
}
F composition(F f, F g) {
    return f ^ g;
}
F id() {
    return false;
}
// 初期化: a[i] == 0 -> {1, 1, 1, 1, 0, 0, 0}, a[i] == 1 -> {1, 0, 0, 0, 1, 1, 1}
// 区間更新 x∈{0,1} と組み合わせたい場合は F を int (0, 1, flip=-1, id=2) にする
// atcoder::lazy_segtree<S, op, e, F, mapping, composition, id> seg(init);
```

</details>

<details><summary>区間 XOR・区間和（30bit / 各桁の 1 の個数管理）</summary>

```cpp
constexpr int BITS = 30; // 10^9 未満なら 30、10^18 なら 60 に変更

struct S {
    std::array<int, BITS> cnt{};
    int size = 0;
    long long sum() const {
        long long res = 0;
        for (int k = 0; k < BITS; ++k) {
            res += (static_cast<long long>(cnt[k]) << k);
        }
        return res;
    }
};
using F = unsigned int; // 60bit なら unsigned long long に変更

S op(S a, S b) {
    S res;
    for (int k = 0; k < BITS; ++k) res.cnt[k] = a.cnt[k] + b.cnt[k];
    res.size = a.size + b.size;
    return res;
}
S e() {
    return S{};
}
S mapping(F f, S x) {
    for (int k = 0; k < BITS; ++k) {
        if ((f >> k) & 1U) x.cnt[k] = x.size - x.cnt[k];
    }
    return x;
}
F composition(F f, F g) {
    return f ^ g;
}
F id() {
    return 0;
}
// 初期化: S s; s.size = 1; for(int b=0; b<BITS; ++b) if((a[i]>>b)&1) s.cnt[b] = 1;
// atcoder::lazy_segtree<S, op, e, F, mapping, composition, id> seg(init);
```

</details>

<details><summary>区間ビット一括作用 (AND / OR / XOR / 更新)・区間 AND / OR / XOR</summary>

```cpp
struct S {
    uint64_t and_v;
    uint64_t or_v;
    uint64_t xor_v;
    int size;
};
struct F {
    uint64_t f0; // 元ビットが 0 のときの遷移先
    uint64_t f1; // 元ビットが 1 のときの遷移先
};

S op(S a, S b) {
    return {a.and_v & b.and_v, a.or_v | b.or_v, a.xor_v ^ b.xor_v, a.size + b.size};
}
S e() {
    return {~0ULL, 0ULL, 0ULL, 0};
}
S mapping(F f, S x) {
    if (x.size == 0) return x;
    uint64_t all0 = ~x.or_v;
    uint64_t all1 = x.and_v;
    uint64_t mixed = x.or_v & ~x.and_v;
    uint64_t new_and = (all0 & f.f0) | (all1 & f.f1) | (mixed & f.f0 & f.f1);
    uint64_t new_or  = (all0 & f.f0) | (all1 & f.f1) | (mixed & (f.f0 | f.f1));
    uint64_t keep = (~f.f0 & f.f1);
    uint64_t flip = (f.f0 & ~f.f1);
    uint64_t one  = (f.f0 & f.f1);
    uint64_t new_xor = (x.xor_v & (keep | flip)) ^ ((x.size & 1) ? (flip | one) : 0ULL);
    return {new_and, new_or, new_xor, x.size};
}
F composition(F f, F g) {
    return {
        (g.f0 & f.f1) | (~g.f0 & f.f0),
        (g.f1 & f.f1) | (~g.f1 & f.f0)
    };
}
F id() {
    return {0ULL, ~0ULL};
}
// 初期化: uint64_t v = a[i]; init[i] = {v, v, v, 1};
// AND x:    F{0ULL, x}
// OR  x:    F{x, ~0ULL}
// XOR x:    F{x, ~x}
// ASSIGN x: F{x, x}
// atcoder::lazy_segtree<S, op, e, F, mapping, composition, id> seg(init);
```

</details>

---

## 7. 等差数列加算・2配列内積・履歴和

<details><summary>区間等差数列加算 (A[i] += a + d * (i - l))・区間和</summary>

```cpp
struct S {
    long long sum;     // sum(A[i])
    long long idx_sum; // sum(i)
    long long size;
};
struct F {
    long long p, q; // A[i] += p * i + q
};

S op(S a, S b) {
    return {a.sum + b.sum, a.idx_sum + b.idx_sum, a.size + b.size};
}
S e() {
    return {0, 0, 0};
}
S mapping(F f, S x) {
    return {x.sum + f.p * x.idx_sum + f.q * x.size, x.idx_sum, x.size};
}
F composition(F f, F g) {
    return {f.p + g.p, f.q + g.q};
}
F id() {
    return {0, 0};
}
// 初期化: init[i] = {a[i], i, 1};
// [l, r) への A[i] += a + d * (i - l) は seg.apply(l, r, {d, a - d * l});
// atcoder::lazy_segtree<S, op, e, F, mapping, composition, id> seg(init);
```

</details>

<details><summary>2配列 (A, B) への区間加算・内積和 Σ(A[i] * B[i])</summary>

```cpp
using mint = atcoder::modint998244353; // オーバーフローがなければ long long でも可

struct S {
    mint sum_a, sum_b, sum_ab;
    long long size;
};
struct F {
    mint add_a, add_b;
};

S op(S a, S b) {
    return {
        a.sum_a + b.sum_a,
        a.sum_b + b.sum_b,
        a.sum_ab + b.sum_ab,
        a.size + b.size
    };
}
S e() {
    return {0, 0, 0, 0};
}
S mapping(F f, S x) {
    return {
        x.sum_a + f.add_a * x.size,
        x.sum_b + f.add_b * x.size,
        x.sum_ab + f.add_a * x.sum_b + f.add_b * x.sum_a + f.add_a * f.add_b * x.size,
        x.size
    };
}
F composition(F f, F g) {
    return {f.add_a + g.add_a, f.add_b + g.add_b};
}
F id() {
    return {0, 0};
}
// 初期化: init[i] = {a[i], b[i], mint(a[i]) * b[i], 1};
// A に x 加算: seg.apply(l, r, {x, 0});  B に y 加算: seg.apply(l, r, {0, y});
// atcoder::lazy_segtree<S, op, e, F, mapping, composition, id> seg(init);
```

</details>

<details><summary>履歴和 (Historic Sum: 区間加算 + スナップショット加算)・区間履歴和</summary>

```cpp
struct S {
    long long cur;  // 現在の値 A[i] の和
    long long hist; // 履歴和 H[i] の和
    long long size;
};
struct F {
    long long a, t, b; // A' = A + a, H' = H + t * A + b
};

S op(S x, S y) {
    return {x.cur + y.cur, x.hist + y.hist, x.size + y.size};
}
S e() {
    return {0, 0, 0};
}
S mapping(F f, S x) {
    return {
        x.cur + f.a * x.size,
        x.hist + f.t * x.cur + f.b * x.size,
        x.size
    };
}
F composition(F f, F g) {
    return {
        g.a + f.a,
        g.t + f.t,
        g.b + f.t * g.a + f.b
    };
}
F id() {
    return {0, 0, 0};
}
// 初期化: init[i] = {a[i], 0, 1};
// 1. 区間 [l, r) に x 加算:              seg.apply(l, r, {x, 0, 0});
// 2. スナップショット (H[i] += A[i]):    seg.apply(0, n, {0, 1, 0});
// atcoder::lazy_segtree<S, op, e, F, mapping, composition, id> seg(init);
```

</details>

---

## 8. 文字列・括弧列・行列作用

<details><summary>括弧列の区間反転 (Flip)・正規括弧列判定</summary>

```cpp
struct S {
    int sum;      // '(' = +1, ')' = -1 の合計
    int min_pref; // 空を含む累積和の最小値
    int max_pref; // 空を含む累積和の最大値
};
using F = bool;

S op(S a, S b) {
    return {
        a.sum + b.sum,
        std::min(a.min_pref, a.sum + b.min_pref),
        std::max(a.max_pref, a.sum + b.max_pref)
    };
}
S e() {
    return {0, 0, 0};
}
S mapping(F f, S x) {
    if (!f) return x;
    return {-x.sum, -x.max_pref, -x.min_pref};
}
F composition(F f, F g) {
    return f ^ g;
}
F id() {
    return false;
}
// 初期化: '(' -> {1, 0, 1}, ')' -> {-1, -1, 0}
// 区間反転: seg.apply(l, r, true);
// 正規括弧列判定: auto res = seg.prod(l, r); bool ok = (res.sum == 0 && res.min_pref >= 0);
// atcoder::lazy_segtree<S, op, e, F, mapping, composition, id> seg(init);
```

</details>

<details><summary>区間文字置換・ローリングハッシュ (mod 998244353 / 任意基数)</summary>

```cpp
using mint = atcoder::modint998244353;

struct S {
    mint h;       // 左を上位桁としたハッシュ sum(c[k] * B^(len-1-k))
    mint pow_b;   // B^len
    mint sum_pow; // 1 + B + ... + B^(len-1)
};
using F = long long;

const F ID = -1; // 置換文字 (例: 'a'..'z' や 0 以上) と被らない値

S op(S a, S b) {
    return {
        a.h * b.pow_b + b.h,
        a.pow_b * b.pow_b,
        a.sum_pow * b.pow_b + b.sum_pow
    };
}
S e() {
    return {0, 1, 0};
}
S mapping(F f, S x) {
    if (f == ID) return x;
    return {mint(f) * x.sum_pow, x.pow_b, x.sum_pow};
}
F composition(F f, F g) {
    if (f == ID) return g;
    return f;
}
F id() {
    return ID;
}
// 初期化: const long long B = 911382323; init[i] = {mint((unsigned char)s[i]), mint(B), mint(1)};
// 回文判定など逆向きも必要なら、反転用にもう1本持つか 2x1 で拡張する
// atcoder::lazy_segtree<S, op, e, F, mapping, composition, id> seg(init);
```

</details>

<details><summary>区間 2×2 行列乗算・区間 2要素ベクトル和 (modint998244353)</summary>

```cpp
using mint = atcoder::modint998244353;

using S = std::array<mint, 2>;                  // 状態: (sum_x, sum_y)
using F = std::array<std::array<mint, 2>, 2>;   // 作用: [[m00, m01], [m10, m11]]

S op(S a, S b) {
    return {a[0] + b[0], a[1] + b[1]};
}
S e() {
    return {0, 0};
}
S mapping(F f, S x) {
    return {
        f[0][0] * x[0] + f[0][1] * x[1],
        f[1][0] * x[0] + f[1][1] * x[1]
    };
}
F composition(F f, F g) {
    F res{};
    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 2; ++j) {
            res[i][j] = f[i][0] * g[0][j] + f[i][1] * g[1][j];
        }
    }
    return res;
}
F id() {
    return {{{1, 0}, {0, 1}}};
}
// 例: x += y, swap(x, y), Fibonacci 遷移等の区間一括線形変換に利用可能
// atcoder::lazy_segtree<S, op, e, F, mapping, composition, id> seg(init);
```

</details>

---

## 9. `lazy_segtree` 単体では直接できない代表例

| やりたいこと | 理由 | 代替手段（`mylib` 等） |
| :--- | :--- | :--- |
| **区間 `chmin` / `chmax` ＋ 区間和** | ノード単位の最小/最大だけでは和の差分が求まらない | [`SegTreeBeats.hpp`](file:///Users/satoyuma/Atcoder/include/mylib/SegTreeBeats.hpp)（第2最大/最小管理） |
| **区間加算 ＋ 区間 $\gcd$** | `gcd(a+x, b+x) != gcd(a, b) + x` のため準同型にならない | 階差 $D_i = A_i - A_{i-1}$ を通常の `segtree` ($\gcd$) で持ち、$\gcd(A_l, \gcd_{l < i < r} D_i)$ を計算（$A_l$ は BIT 等で取得） |
| **区間要素のソート・値の個数や $k$ 番目** | 多重集合の順序・頻度状態が必要 | [IntervalMap](file:///Users/satoyuma/Atcoder/include/mylib/IntervalSet.hpp) + 動的セグ木マージ / 平方分割 / ウェーブレット行列（静的） |
| **巨大座標 ($10^9$〜$10^{18}$) 上の遅延セグ木** | メモリ $O(N)$ を確保できない | [`LazyDynamicSegTree.hpp`](file:///Users/satoyuma/Atcoder/include/mylib/LazyDynamicSegTree.hpp) |
| **過去バージョン保持・区間コピー付き遅延** | 配列が1本しかない | [`LazyPersistentSegTree.hpp`](file:///Users/satoyuma/Atcoder/include/mylib/LazyPersistentSegTree.hpp) |
