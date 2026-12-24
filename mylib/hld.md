# `HLD` (`mylib/HLD.hpp`) 説明書・レシピ集

木の任意のパスを $O(\log N)$ 個の連続半開区間 `[l, r)` に分解し、ACL の `segtree` / `lazy_segtree` と組み合わせて **パス更新・パス集約・部分木更新・部分木集約・パス上二分探索** を行う **Heavy-Light Decomposition (HLD)** ライブラリです。

> 内部実装（非再帰 2 パス構築・スタックトレース・$O(\log N)$ 証明・各関数の動作原理）の詳細は **[`hld_internals.md`](hld_internals.md)** を参照してください。

---

## 1. 導入とセットアップ

```cpp
#include "mylib/HLD.hpp" // または #include "mylib/All.hpp"
```

構築方法は 2 通りあります（内部配列 `g_`, `heavy_`, `comp_root_` や `build_component` はすべて `private:` に隠蔽されています）。

```cpp
// 方法 1: add_edge() で辺を追加して build(root)
HLD hld(n);
for (auto [u, v] : edges) hld.add_edge(u, v);
hld.build(0); // 根は 0 (省略可)

// 方法 2: 隣接リストを直接渡す (自動で build(root) される)
HLD hld(adj, 0);
```

### 主な特徴と計算量

| 項目 | 仕様・計算量 |
| :--- | :--- |
| 構築方針 | `Algo/1.cpp` と同じ `id / head / par / depth / sub` ＋ 訪問順配列 `tour` ＋ 終端 `out` |
| 構築方式 | **非再帰 2 パス**（$N = 3 \times 10^5$ などの一直線木でもスタックオーバーフローしない） |
| 構築計算量 | 時間 $O(N)$、空間 $O(N)$ |
| グラフ対応 | 通常の木・**非連結な森**（`lca` / `dist` / `jump` は別成分で `-1`） |
| 属性対応 | **頂点属性**（`edge = false`）・**辺属性**（`edge = true`）の両対応 |
| パス合成 | **可換**（`for_each_path`）・**非可換**（`path_query_ranges` / `for_each_path_ordered`）の両対応 |
| クエリ計算量 | `lca` / `dist` / `la` / `jump` / パス分解: $O(\log N)$、`is_ancestor` / `subtree_range` / `edge_id`: $O(1)$ |

---

## 2. HLD の仕組みと配列の対応

### 2.1 Heavy Path と部分木区間
各頂点 `u` の子のうち、**部分木サイズ `sub[v]` が最大の子を heavy child**、それ以外を light child と呼びます。heavy child を優先して DFS 番号（`id`）を割り当てると、次の 2 つの強力な性質が成り立ちます。

1. **任意の部分木が 1 つの連続区間になる**
   - 頂点 `u` の部分木に含まれる全頂点は、半開区間 **`[id[u], out[u])`**（ただし `out[u] = id[u] + sub[u]`）に並びます。
2. **任意の 2 頂点間のパスが $O(\log N)$ 個の連続区間に分解される**
   - light edge を 1 本上るたびに部分木サイズが 2 倍以上になるため、任意の頂点から根までに経由する heavy path の本数は高々 $\lfloor \log_2 N \rfloor + 1$ 本です。

### 2.2 公開配列の意味と対応関係

| 配列 | 意味 | 備考 |
| :--- | :--- | :--- |
| `id[v]` | 頂点 `v` の HLD インデックス（`0..n-1`） | セグ木に載せるときの添字は常に `id[v]` |
| `tour[i]` | HLD 訪問順 `i` 番目の頂点番号 | **`tour[id[v]] == v`**（セグ木上の位置 `i` から頂点を復元） |
| `out[v]` | 部分木 `v` の終端（開端） | 部分木区間は `[id[v], out[v])`、`out[v] = id[v] + sub[v]` |
| `head[v]` | 頂点 `v` が属する heavy path の先頭（最も浅い）頂点 | 同じ heavy path なら `head[u] == head[v]` |
| `par[v]` | 親頂点 | 各連結成分の根は `-1` |
| `depth[v]` | 深さ | 各連結成分の根は `0` |
| `sub[v]` | 部分木サイズ | 葉は `1` |

### 2.3 辺属性の持ち方（`edge = true`）
木では各辺 `(par[v], v)` を **深い側の頂点 `v`** と 1 対 1 に対応付けられます（根だけは親辺を持ちません）。

- 辺 `(u, v)` に対応するセグ木の添字は **`hld.edge_id(u, v)`** で取得します（内部では深い側の `id` を返します）。
- 頂点 `u` の部分木に含まれる辺は、根 `u` の親辺を除いた **`hld.subtree_range(u, /*edge=*/true)`** = `[id[u] + 1, out[u])` です。
  - **注意**: `u` が葉のときは **`l == r`（空区間）** になるため、ACL の `lazy_segtree.apply` などを呼ぶ前に `if (l < r)` を確認してください。
- パス `u–v` 上の辺は、`lca(u, v)` を除外した **`edge = true`** のパス分解で過不足なく覆われます。

### 2.4 `path_query_ranges(u, v, edge)` の向き（超重要）
非可換クエリでバグらせないための最大のポイントは、**「配列の並び順」** と **「各区間 `[l, r)` の中の向き」** を切り分けて覚えることです。

| 返り値 | 配列の並び順（区間を回す順） | 各区間 `[l, r)` の**中**の向き | `lca` を含むか |
| :--- | :--- | :--- | :---: |
| `up_segs` | **下 → 上**（`u` 側から `lca` 側へ） | **HLD 昇順（上 → 下）**、`l < r` | 含まない |
| `down_segs` | **上 → 下**（`lca` 側から `v` 側へ） | **HLD 昇順（上 → 下）**、`l < r` | `!edge` なら含む / `edge` なら除く |

- `up_segs` では、**「各区間内では親→子の順に並んでいるが、区間同士は子→親の順に並んでいる」** という点に注意してください。
  - セグ木側で **逆向き合成（下→上）** も持っておけば、`up_segs` を先頭から回すだけで `u → lca` の正しい順序になります。
  - 二分探索でも、`up_segs` 内は **右端から左へ（`min_left`）**、`down_segs` 内は **左端から右へ（`max_right`）** 探します。

### 2.5 具体例：7 頂点木（`root = 0`）の全配列テーブル

辺 `(0, 1), (1, 2), (1, 3), (2, 4), (0, 5), (5, 6)` を持つ木で `hld.build(0)` を実行した結果です。

```mermaid
flowchart TD
  0["0 (id=0, head=0)"] === 1["1 (id=1, head=0)"]
  1 === 2["2 (id=2, head=0)"]
  2 === 4["4 (id=3, head=0)"]
  1 -.-> 3["3 (id=4, head=3)"]
  0 -.-> 5["5 (id=5, head=5)"]
  5 === 6["6 (id=6, head=5)"]
```

（太線 `===` が heavy edge、点線 `-.->` が light edge です）

- **`tour`**: `{0, 1, 2, 4, 3, 5, 6}`

| 頂点 `v` | `id[v]` | `out[v]` | `head[v]` | `par[v]` | `depth[v]` | `sub[v]` | `subtree_range(v)` |
| :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| `0` | `0` | `7` | `0` | `-1` | `0` | `7` | `[0, 7)` |
| `1` | `1` | `5` | `0` | `0` | `1` | `4` | `[1, 5)` |
| `2` | `2` | `4` | `0` | `1` | `2` | `2` | `[2, 4)` |
| `3` | `4` | `5` | `3` | `1` | `2` | `1` | `[4, 5)` |
| `4` | `3` | `4` | `0` | `2` | `3` | `1` | `[3, 4)` |
| `5` | `5` | `7` | `5` | `0` | `1` | `2` | `[5, 7)` |
| `6` | `6` | `7` | `5` | `5` | `2` | `1` | `[6, 7)` |

実際のクエリ出力：
- `path_query_ranges(4, 6)`（`lca = 0`, 頂点属性）
  - `up_segs`: `[1, 4)`（`tour[1..3]` = `1, 2, 4`。`4 → 2 → 1` に対応）
  - `down_segs`: `[0, 1)`, `[5, 7)`（`0` → `5, 6` に対応）
- `path_query_ranges(3, 6)`（`lca = 0`, 頂点属性）
  - `up_segs`: `[4, 5)`, `[1, 2)`（`3` → `1` に対応。複数区間の並びが下→上）
  - `down_segs`: `[0, 1)`, `[5, 7)`（`edge = true` なら `down_segs` は `[5, 7)` のみ）
- `edge_id(1, 2) = 2`, `edge_id(2, 4) = 3`, `edge_id(0, 5) = 5`
- `lca(4, 3) = 1`, `lca(4, 6) = 0`, `dist(4, 6) = 5`, `la(4, 2) = 1`, `jump(4, 6, 3) = 0`

---

## 3. 公開 API 完全リファレンス

### 3.1 公開メンバ配列

| メンバ | 型 | 内容 |
| :--- | :--- | :--- |
| `tour` | `std::vector<int>` | HLD 訪問順の頂点列（`tour[id[v]] == v`） |
| `id` | `std::vector<int>` | 頂点 `v` の HLD インデックス `[0, n)` |
| `out` | `std::vector<int>` | 部分木 `v` の終端（半開区間 `[id[v], out[v])`） |
| `head` | `std::vector<int>` | heavy path の先頭頂点 |
| `par` | `std::vector<int>` | 親頂点（根は `-1`） |
| `depth` | `std::vector<int>` | 深さ（根は `0`） |
| `sub` | `std::vector<int>` | 部分木サイズ |

### 3.2 構築・基本情報

| メソッド | 意味・仕様 | 計算量 |
| :--- | :--- | :--- |
| `HLD()` | デフォルトコンストラクタ（空） | $O(1)$ |
| `explicit HLD(int n)` | `n` 頂点の空グラフを準備（`build()` 必須） | $O(N)$ |
| `explicit HLD(const vector<vector<int>> &adj, int root = 0)` | 隣接リストから構築し、自動で `build(root)` | $O(N)$ |
| `add_edge(int u, int v)` | 無向辺 `(u, v)` を追加（`built_` が `false` になるため追加後に `build()` 必須） | $O(1)$ |
| `build(int root = 0)` | `root` を含む連結成分から非再帰で構築（未訪問成分も森として続けて構築） | $O(N)$ |
| `size() const` | 頂点数 `n` | $O(1)$ |

### 3.3 木クエリ・部分木・辺 ID

| メソッド | 意味・仕様 | 計算量 |
| :--- | :--- | :--- |
| `lca(int u, int v) const` | 最小共通祖先（異なる連結成分なら **`-1`**） | $O(\log N)$ |
| `dist(int u, int v) const` | 2 頂点間の辺数（異なる連結成分なら **`-1`**） | $O(\log N)$ |
| `is_ancestor(int anc, int v) const` | `anc` が `v` の祖先（`anc == v` を含む）なら `true` | $O(1)$ |
| `la(int v, int k) const` | `v` から `k` 個上の祖先（`k < 0` または `k > depth[v]` なら **`-1`**） | $O(\log N)$ |
| `jump(int u, int v, int k) const` | パス `u → v` 上で `u` から `k` 番目の頂点（0-indexed、範囲外/非連結は **`-1`**） | $O(\log N)$ |
| `subtree_range(int u, bool edge = false) const` | 半開区間 `[id[u] + edge, out[u])` を返す | $O(1)$ |
| `edge_id(int u, int v) const` | 隣接 2 頂点 `(u, v)` の辺に対応する HLD インデックス（深い側の `id`）。非隣接は `assert` | $O(1)$ |

### 3.4 パス分解系

| メソッド | 意味・仕様 | 計算量 |
| :--- | :--- | :--- |
| `for_each_path(u, v, f, edge = false)` | **可換専用**。パス `u–v` を覆う各半開区間 `[l, r)` (`l < r`) に対して `f(l, r)` を呼ぶ（非連結は `assert`） | $O(\log N)$ |
| `path_query_ranges(u, v, edge = false)` | **非可換用**。`{up_segs, down_segs}` を返す。詳細は [2.4](#24-path_query_rangesu-v-edge-の向き超重要)（非連結は `assert`） | $O(\log N)$ |
| `for_each_path_ordered(u, v, up_f, down_f, edge = false)` | `path_query_ranges` のコールバック版。`up_f` を `u → lca` 順、`down_f` を `lca → v` 順で呼ぶ | $O(\log N)$ |

---

## 4. 実践レシピ集（すべて動作確認済み）

### レシピ 1：頂点 1 点更新 ＋ パス和（`atcoder::segtree`）
可換演算なら `for_each_path` に渡すだけで完結します。

```cpp
long long op_sum(long long a, long long b) { return a + b; }
long long e_sum() { return 0; }

// 初期化
std::vector<long long> init(n);
for (int v = 0; v < n; ++v) init[hld.id[v]] = w[v];
atcoder::segtree<long long, op_sum, e_sum> seg(init);

// 1点更新: 頂点 v の値を x にする
seg.set(hld.id[v], x);

// パス和: u - v
long long ans = 0;
hld.for_each_path(u, v, [&](int l, int r) { ans += seg.prod(l, r); });
```

### レシピ 2：パス加算・パス和 ＆ 部分木加算・部分木和（`atcoder::lazy_segtree`）
パスと部分木のどちらも同じ `lazy_segtree` 1 本で処理できます。

```cpp
struct S { long long sum; int len; };
S op(S a, S b) { return {a.sum + b.sum, a.len + b.len}; }
S e() { return {0, 0}; }
S mapping(long long f, S x) { return {x.sum + f * x.len, x.len}; }
long long composition(long long f, long long g) { return f + g; }
long long id() { return 0; }

std::vector<S> init(n);
for (int v = 0; v < n; ++v) init[hld.id[v]] = {w[v], 1};
atcoder::lazy_segtree<S, op, e, long long, mapping, composition, id> seg(init);

// パス加算 / パス和
hld.for_each_path(u, v, [&](int l, int r) { seg.apply(l, r, x); });
long long psum = 0;
hld.for_each_path(u, v, [&](int l, int r) { psum += seg.prod(l, r).sum; });

// 部分木加算 / 部分木和
auto [sl, sr] = hld.subtree_range(u);
seg.apply(sl, sr, x);
long long ssum = seg.prod(sl, sr).sum;
```

### レシピ 3：辺属性のパス加算・パス和 ＆ 部分木加算・部分木和
`edge_id(u, v)` で初期値を配置し、`edge = true` を指定します。**部分木では葉で空区間になるため `if (l < r)` が必須**です。

```cpp
std::vector<S> init(n, {0, 1});
for (auto [u, v, weight] : edges) {
  init[hld.edge_id(u, v)] = {weight, 1};
}
atcoder::lazy_segtree<S, op, e, long long, mapping, composition, id> seg(init);

// パス辺加算 / パス辺和
hld.for_each_path(u, v, [&](int l, int r) { seg.apply(l, r, x); }, /*edge=*/true);
long long psum = 0;
hld.for_each_path(u, v, [&](int l, int r) { psum += seg.prod(l, r).sum; }, /*edge=*/true);

// 部分木内の全辺への加算 / 和 (葉では l == r になるためチェック)
auto [sl, sr] = hld.subtree_range(u, /*edge=*/true);
if (sl < sr) seg.apply(sl, sr, x);
long long ssum = (sl < sr) ? seg.prod(sl, sr).sum : 0;
```

### レシピ 4：非可換パス合成（`Algo/1.cpp` 型：単一 `segtree`）
各ノードに「上→下合成 `(a, b)`」と「下→上合成 `(c, d)`」の両方を持たせる定番テクニックです（例：アフィン関数 $f_v(x) = a_v x + b_v$ のパス合成、`Library Checker: Vertex Set Path Composite`）。

```cpp
using mint = atcoder::modint998244353;
struct Aff {
  mint a, b; // 上->下 (top -> bottom): x -> a*x + b
  mint c, d; // 下->上 (bottom -> top): x -> c*x + d
};
Aff op_aff(Aff l, Aff r) {
  // l が浅い側 (上)、r が深い側 (下)
  // 上->下: l の次に r を適用 => r.a * (l.a*x + l.b) + r.b
  // 下->上: r の次に l を適用 => l.c * (r.c*x + r.d) + l.d
  return {
      r.a * l.a, r.a * l.b + r.b,
      l.c * r.c, l.c * r.d + l.d
  };
}
Aff e_aff() { return {1, 0, 1, 0}; }

// 初期化 & 点更新
// init[hld.id[v]] = {a[v], b[v], a[v], b[v]};
// seg.set(hld.id[v], {na, nb, na, nb});

// パス u -> v に x を通した結果
auto [up, down] = hld.path_query_ranges(u, v);
mint cur = x;
for (auto [l, r] : up) {
  Aff s = seg.prod(l, r);
  cur = s.c * cur + s.d;
}
for (auto [l, r] : down) {
  Aff s = seg.prod(l, r);
  cur = s.a * cur + s.b;
}
```

### レシピ 5：一般の非可換モノイド（2 本の `segtree`）
順方向 `op_fwd(a, b) = mul(a, b)` と逆方向 `op_rev(a, b) = mul(b, a)` の 2 本を持てば、行列積・文字列結合などのあらゆる非可換モノイドをそのまま載せられます。

```cpp
using Mat = std::array<std::array<mint, 2>, 2>;
Mat op_fwd(Mat a, Mat b) { return mul_mat(a, b); } // 上->下: a * b
Mat op_rev(Mat a, Mat b) { return mul_mat(b, a); } // 下->上: b * a
Mat e_mat() { return {{{mint(1), mint(0)}, {mint(0), mint(1)}}}; }

atcoder::segtree<Mat, op_fwd, e_mat> seg_fwd(init);
atcoder::segtree<Mat, op_rev, e_mat> seg_rev(init);

// 点更新時は両方を更新
// seg_fwd.set(hld.id[v], m); seg_rev.set(hld.id[v], m);

// パス u -> v の順での行列積
Mat ans = e_mat();
hld.for_each_path_ordered(
    u, v,
    [&](int l, int r) { ans = mul_mat(ans, seg_rev.prod(l, r)); },
    [&](int l, int r) { ans = mul_mat(ans, seg_fwd.prod(l, r)); });
```

### レシピ 6：有向パス `u → v` 上の二分探索（最初の条件達成頂点）
`path_query_ranges(u, v)` と `segtree` の `min_left` / `max_right` で、パス `u → v` 上で最初に `val >= K` になる頂点を $O(\log N)$ で見つけます。

```cpp
const long long NEG_INF = -(1LL << 60);
long long op_max(long long a, long long b) { return std::max(a, b); }
long long e_max() { return NEG_INF; }

// 条件 f(mx) = (mx < K) とすると f(e_max()) == true (K > NEG_INF)
auto find_first_ge = [&](int u, int v, long long K) -> int {
  auto [up, down] = hld.path_query_ranges(u, v);
  // 1. up_segs は下->上順、各区間 [l, r) 内は上->下なので右端 r から min_left
  for (auto [l, r] : up) {
    if (seg.prod(l, r) < K) continue;
    int pos = seg.min_left(r, [&](long long mx) { return mx < K; });
    return hld.tour[pos - 1];
  }
  // 2. down_segs は上->下順、各区間 [l, r) 内も上->下なので左端 l から max_right
  for (auto [l, r] : down) {
    if (seg.prod(l, r) < K) continue;
    int pos = seg.max_right(l, [&](long long mx) { return mx < K; });
    return hld.tour[pos];
  }
  return -1; // 見つからなかった
};
```

### レシピ 7：`lca` / `dist` / `la` / `jump` / `is_ancestor`（森対応）
ダブリング配列を持たず空間 $O(N)$ で全操作できます。

```cpp
int l = hld.lca(u, v);      // 非連結なら -1
int d = hld.dist(u, v);     // 辺数。非連結なら -1
int p = hld.la(u, k);       // u から k 個上の祖先。範囲外なら -1
int w = hld.jump(u, v, k);  // パス u -> v 上で u から k 番目 (0-indexed)。範囲外/非連結なら -1
bool ok = hld.is_ancestor(anc, v); // anc == v を含む祖先判定 (O(1))
```

---

## 5. ハマりどころ・注意点チェックリスト

1. **`build()` の呼び忘れ**
   - `HLD(n)` を使った後や `add_edge()` を追加した後は、`built_` が `false` になります。クエリ前に必ず `hld.build(root)` を呼んでください（`HLD(adj, root)` なら自動呼び出し）。
2. **`id[v]` と頂点番号 `v` の取り違え**
   - セグ木に値を置く・更新する添字は **`hld.id[v]`**、セグ木上の位置 `pos` から元の頂点番号に戻すときは **`hld.tour[pos]`** です。
3. **辺属性の部分木クエリでの空区間**
   - `subtree_range(u, /*edge=*/true)` は葉 `u` で `{id[u] + 1, id[u] + 1}`（`l == r`）を返します。`if (l < r)` を付けずに処理しないよう注意してください。
4. **`up_segs` の「配列順」と「区間内の向き」の混同**
   - `up_segs` は **区間同士は下→上（`u → lca`）** ですが、**各区間 `[l, r)` の中は HLD 昇順（上→下）** です。逆向き `op_rev` や `min_left` を使ってください。
5. **非可換クエリに `for_each_path` を使わない**
   - `for_each_path` は `id[u]` と `id[v]` の大小で入れ替える**可換専用**です。順序に依存する演算は `path_query_ranges` または `for_each_path_ordered` を使います。
6. **非連結な森での戻り値・`assert`**
   - `lca` / `dist` / `jump` は別成分のペアに `-1` を返します。
   - `for_each_path` / `path_query_ranges` / `for_each_path_ordered` は同一連結成分であることを `assert` するため、森で呼ぶ可能性がある場合は事前に `hld.lca(u, v) != -1` で判定してください。
7. **`edge_id(u, v)` の前提**
   - `u` と `v` は木上で隣接している必要があります（`par[u] == v || par[v] == u` を `assert`）。
8. **`min_left` / `max_right` の単位元条件**
   - ACL の `segtree::min_left` / `max_right` は **`f(e()) == true`** が必須です。レシピ 6 の例で `K <= NEG_INF` が来うる場合は事前に例外処理するか、`NEG_INF` を十分小さくしてください。
9. **1-indexed 入力の変換・根の付け替え**
   - 問題文が 1-indexed なら `add_edge(u - 1, v - 1)` に変換します。別の根で作り直したい場合は `hld.build(new_root)` を再度呼べば全配列が再構築されます。
