# `HLD` (`mylib/HLD.hpp`) 内部実装の詳細解説

> 使い方・API 一覧・実践レシピ集は **[`hld.md`](hld.md)** を参照してください。  
> 本書は [`HLD.hpp`](HLD.hpp) の内部データ構造、非再帰 2 パス構築、スタックトレース、計算量 $O(\log N)$ の証明、各クエリ関数の正当性と設計トレードオフを掘り下げて解説します。

---

## 1. 設計方針（`Algo/1.cpp` からの継承と改善）

`mylib/HLD.hpp` は、`Algo/1.cpp` に書かれていた HLD の基本方針（`id / head / par / depth / sub` ＋ 訪問順配列）をベースに、ライブラリとして安全・汎用的に使えるよう次の点を再設計したものです。

| 観点 | `Algo/1.cpp` | `mylib/HLD.hpp` |
| :--- | :--- | :--- |
| スコープ・補完 | グローバル変数・関数（`vertex, id, head, ...`） | `struct HLD` にまとめ、内部用メンバは `private:` へ隠蔽 |
| 構築アルゴリズム | 再帰 `dfs1` + 再帰 `dfs2`（深い木でスタック危険） | **非再帰 2 パス**（BFS `order` + 逆順走査 ＋ 明示スタック DFS） |
| 訪問順・部分木終端 | `vertex`（`out` はなし） | `EulerTour.hpp` に合わせて **`tour`** に改名し、**`out`** を追加 |
| `head` の引き継ぎ | 葉で `root = -1` に戻すグローバル変数方式 | スタックに `{u, h}` ペアを積む純粋なローカル管理 |
| 配列の型 | `long long` | `int`（メモリ半分・キャッシュ効率向上） |
| 連結成分 | 単一の連結木を前提 | **非連結な森**に対応（`comp_root_`） |
| 辺属性・非可換 | 呼び出し側で毎回記述 | `edge_id` / `edge` 引数・`path_query_ranges` / `for_each_path_ordered` を内蔵 |

---

## 2. メンバ変数とメモリレイアウト

### 2.1 `private:` と `public:` の役割分担

| 可視性 | メンバ | 型 | 役割 |
| :--- | :--- | :--- | :--- |
| `private` | `n_` | `int` | 頂点数 |
| `private` | `built_` | `bool` | 現在の `g_` に対して `build()` 済みかどうか |
| `private` | `g_` | `std::vector<std::vector<int>>` | 無向グラフの隣接リスト |
| `private` | `heavy_` | `std::vector<int>` | 各頂点の heavy child（葉は `-1`）。構築・確認用の内部情報 |
| `private` | `comp_root_` | `std::vector<int>` | 各頂点が属する連結成分の根（未訪問時は `-1`）。森の非連結判定に使用 |
| `public` | `tour` | `std::vector<int>` | HLD 訪問順 `i` 番目の頂点番号（`tour[id[v]] == v`） |
| `public` | `id` | `std::vector<int>` | 頂点 `v` の HLD インデックス `[0, n)` |
| `public` | `out` | `std::vector<int>` | 部分木 `v` の半開区間終端（`out[v] = id[v] + sub[v]`） |
| `public` | `head` | `std::vector<int>` | 頂点 `v` が属する heavy path の最も浅い頂点 |
| `public` | `par` | `std::vector<int>` | 親頂点（各連結成分の根は `-1`） |
| `public` | `depth` | `std::vector<int>` | 根からの深さ（各連結成分の根は `0`） |
| `public` | `sub` | `std::vector<int>` | 部分木サイズ（葉は `1`） |

### 2.2 メモリ使用量の見積もり
- 頂点あたり `int` 配列が 9 本（`heavy_`, `comp_root_`, `tour`, `id`, `out`, `head`, `par`, `depth`, `sub`）なので、配列本体は **約 $36N$ バイト**です。
  - $N = 2 \times 10^5$ なら約 7.2 MB、$N = 5 \times 10^5$ でも約 18 MB。
- これに加えて無向木の隣接リスト `g_` が $2(N - 1)$ 個の `int`（要素分だけで約 $8N$ バイト）＋ `vector` ヘッダ（`24N` バイト）を使用します。
  - 一時配列 `order` と `st` は `build_component` 終了時に解放されます。

### 2.3 `built_` フラグの管理
- コンストラクタ `HLD(int n)` 時点では `built_ = false` です。
- **`add_edge(u, v)` を呼ぶと `built_ = false` にリセット**されます。これにより、「`build()` した後にうっかり辺を追加して古い配列のままクエリする」バグを `assert(built_)` で即座に検出できます。
- `HLD(adj, root)` は内部で `build(root)` まで実行し、`n_ == 0` の場合も `built_ = true` にして安全に抜けます。

---

## 3. 非再帰 2 パス構築 `build()` / `build_component()` の完全解説

### 3.1 なぜ再帰 DFS を使わないか
再帰版 DFS では、一直線グラフ（パス木）$N = 3 \times 10^5$〜$5 \times 10^5$ で再帰深度が $N$ に達し、デフォルトのスタック上限（環境によって 8 MB 程度など）でスタックオーバーフローを起こす恐れがあります。  
`HLD.hpp` では、ヒープ上の `std::vector` だけを使う**反復（非再帰）2 パス**にすることで、深さ $O(N)$ の木でも安全に $O(N)$ で構築します。

### 3.2 Pass 1：BFS `order` 構築 ＋ 逆順ボトムアップ集約

```cpp
// 前半: 幅優先で order を作る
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

// 後半: 逆順走査で sub と heavy_ を確定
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
```

**なぜ逆順走査が帰りがけ DFS と等価なのか？**  
前半のループでは、`u` の子 `v` を必ず `u` より後の `order` 末尾に追加します。したがって任意の辺 `(親 u, 子 v)` について
$$\text{pos}(u) < \text{pos}(v)$$
が必ず成り立ちます。よって `idx` を末尾から `0` まで逆に回すと、`u` を処理する時点では **すべての子の `sub[v]` が確定済み** になっており、再帰の帰りがけと同じ結果が得られます。

- なお `std::queue` を使わず `std::vector` + インデックス `idx` で BFS しているため、アロケーションが最小限で高速です。
- 親 `u` の `par[v]` チェックだけで再訪問を防げるのは、各連結成分が木（閉路なし）であることが前提です。

### 3.3 Pass 2：明示的スタックによる heavy-first DFS

```cpp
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
    st.push_back({v, v}); // light child は新しい heavy path の先頭になる
  }
  if (heavy_[u] != -1) {
    st.push_back({heavy_[u], h}); // heavy child は同じ h を引き継ぐ
  }
}
```

ここでの要点は 2 つです。

1. **push の順序（LIFO の利用）**
   - スタックは最後に入れた要素から取り出されます。
   - そのため、**light child を先に `{v, v}` で積み、`heavy_[u]` を最後に `{heavy_[u], h}` で積む** ことで、次の反復で必ず `heavy_[u]` が pop されます。
   - `heavy_[u]` の部分木を丸ごと訪問し終えるまで light child はスタックの奥で待っているため、1 本の heavy path が `id` 上で途切れずに連続します。
2. **`out[u] = timer + sub[u]` を即確定できる理由**
   - DFS では頂点 `u` に到達した直後、その部分木内の全 `sub[u]` 個の頂点を**連続して**訪問してから `u` の外へ抜けます。
   - Pass 1 で `sub[u]` が既に確定しているため、帰りがけのタイミングを待たずに行きがけで `out[u] = timer + sub[u]` を書き込めます。

### 3.4 7 頂点木の完全トレース（実測検証済み）

[`hld.md`](hld.md) と同じ 7 頂点木（`root = 0`、辺 `(0,1), (1,2), (1,3), (2,4), (0,5), (5,6)`）で `build_component(0, timer)` を実行した実際のトレースです。

```mermaid
flowchart TD
  0["0 (id=0, head=0, sub=7)"] === 1["1 (id=1, head=0, sub=4)"]
  1 === 2["2 (id=2, head=0, sub=2)"]
  2 === 4["4 (id=3, head=0, sub=1)"]
  1 -.-> 3["3 (id=4, head=3, sub=1)"]
  0 -.-> 5["5 (id=5, head=5, sub=2)"]
  5 === 6["6 (id=6, head=5, sub=1)"]
```

#### Pass 1（BFS `order` と逆順走査）
- **`order`**: `[0, 1, 5, 2, 3, 6, 4]`

| `idx` | 処理頂点 `u` | 確定 `sub[u]` | 確定 `heavy_[u]` |
| :---: | :---: | :---: | :---: |
| `6` | `4` | `1` | `-1` |
| `5` | `6` | `1` | `-1` |
| `4` | `3` | `1` | `-1` |
| `3` | `2` | `2` | `4` |
| `2` | `5` | `2` | `6` |
| `1` | `1` | `4` | `2` |
| `0` | `0` | `7` | `1` |

#### Pass 2（明示的スタックの推移）

| `step` | pop 直前の `st`（左が底、右が先頭） | pop `(u, h)` | `id[u]` | `out[u]` | `head[u]` | push した要素（積んだ順） |
| :---: | :--- | :---: | :---: | :---: | :---: | :--- |
| `1` | `[(0,0)]` | `(0,0)` | `0` | `7` | `0` | `[(5,5), (1,0)]` |
| `2` | `[(5,5), (1,0)]` | `(1,0)` | `1` | `5` | `0` | `[(3,3), (2,0)]` |
| `3` | `[(5,5), (3,3), (2,0)]` | `(2,0)` | `2` | `4` | `0` | `[(4,0)]` |
| `4` | `[(5,5), (3,3), (4,0)]` | `(4,0)` | `3` | `4` | `0` | （なし） |
| `5` | `[(5,5), (3,3)]` | `(3,3)` | `4` | `5` | `3` | （なし） |
| `6` | `[(5,5)]` | `(5,5)` | `5` | `7` | `5` | `[(6,5)]` |
| `7` | `[(6,5)]` | `(6,5)` | `6` | `7` | `5` | （なし） |

最終的に `tour = {0, 1, 2, 4, 3, 5, 6}` が得られます。`step 1` で light child `5` より後に heavy child `1` が積まれ、heavy path `0 → 1 → 2 → 4` が先に `id = 0, 1, 2, 3` を連続確保していることがわかります。

### 3.5 非連結な森への対応

```cpp
int timer = 0;
build_component(root, timer);
for (int v = 0; v < n_; ++v) {
  if (comp_root_[v] == -1) {
    build_component(v, timer);
  }
}
```

- 最初に指定された `root` の連結成分を処理し、その後まだ `comp_root_[v] == -1` の未訪問頂点を順に新しい成分の根として処理します。
- **`timer` を参照渡しで全成分に共通して使い回す** ため、各連結成分は `[0, n)` 上で互いに素な連続区間を占め、`id` と `tour` は森全体でも全単射になります。

---

## 4. 計算量 $O(\log N)$ の証明と 5 つの不変条件

### 4.1 なぜ heavy path の切り替えは高々 $O(\log N)$ 回か
ある頂点 `u` の light child を `v`、heavy child を `w` とします。`w` が heavy に選ばれたということは
$$\text{sub}[v] \le \text{sub}[w]$$
が成り立ちます。また `v` と `w` の部分木は互いに素なので
$$\text{sub}[u] \ge 1 + \text{sub}[v] + \text{sub}[w] > 2\,\text{sub}[v]$$
です。つまり **light edge を 1 本上るたびに部分木サイズが必ず 2 倍より大きく** なります。根の部分木サイズは高々 $N$ なので、任意の頂点から根までに経由する light edge の本数は最大でも $\lfloor \log_2 N \rfloor$ 本、heavy path の本数は最大 $\lfloor \log_2 N \rfloor + 1$ 本になります。

### 4.2 アルゴリズムの正当性を支える 5 つの不変条件（Invariants）

1. **全単射**: すべての `v`（`0 <= v < n_`）について `tour[id[v]] == v` が成り立つ。
2. **同一 heavy path 上の連続性**: `head[u] == head[v]` かつ `depth[u] <= depth[v]` のとき、パス `u → v` は heavy edge のみから成り、
   $$\text{id}[v] - \text{id}[u] = \text{depth}[v] - \text{depth}[u]$$
   かつ区間 `[id[u], id[v] + 1)` がちょうどパス `u → v` の全頂点と一致する。
3. **部分木連続性**: 森全体でも別成分の `[id[r], out[r])` が互いに素なため、
   $$\text{anc が } v \text{ の祖先（同値含む）} \iff \text{id}[\text{anc}] \le \text{id}[v] < \text{out}[\text{anc}]$$
   が常に成り立つ。
4. **`id` 大小による祖先非判定（`lca` / `for_each_path` の核心）**: 同一連結成分で `head[u] != head[v]` かつ `id[u] < id[v]` のとき、**`head[v]` は `u` の祖先ではない**。
   - **証明（背理法）**: もし `head[v]` が `u` の祖先だと仮定すると、`head[u] != head[v]` より、パス `head[v] → u` が `head[v]` の heavy path から最初に light edge で離れる分岐点 `x` とその light child `c`（`u` の祖先、`c == u` 含む）が存在する。
     - `v` が `x` 以下（`depth[v] <= depth[x]`）なら、Pass 2 は `x` に到達する前か到達時に `v` を採番し、その後で `c` 側へ入るため $\text{id}[v] < \text{id}[u]$。
     - `v` が `x` より深い（`depth[v] > depth[x]`）なら、`v` は `heavy_[x]` の部分木に含まれる。Pass 2 の LIFO 順で `heavy_[x]` の部分木全体を訪問し終えるまで `c` は pop されないため、やはり $\text{id}[v] < \text{id}[u]$。
     - いずれの場合も仮定 $\text{id}[u] < \text{id}[v]$ に矛盾する。$\square$
5. **辺と頂点の 1 対 1 対応**: 各連結成分の根を除く頂点 `v` と親辺 `(par[v], v)` は 1 対 1 に対応し、`edge_id(par[v], v) == id[v]` となる。

---

## 5. 各クエリ関数の内部実装と動作原理

### 5.1 `lca(u, v)`
```cpp
if (comp_root_[u] != comp_root_[v]) return -1;
while (head[u] != head[v]) {
  if (id[u] < id[v]) {
    v = par[head[v]];
  } else {
    u = par[head[u]];
  }
}
return (id[u] < id[v]) ? u : v;
```
- 多くの HLD 実装は `depth[head[u]] > depth[head[v]]` で比較しますが、`HLD.hpp`（および `Algo/1.cpp`）では **`id[u] < id[v]`** で比較します。
- 不変条件 4 より、`id[u] < id[v]` なら `head[v]` は `u` の祖先ではないため、`v` を `par[head[v]]` まで一気に引き上げても **`lca(u, v)` を通り過ぎることは絶対にありません**。
- ループ終了時は `head[u] == head[v]`（同じ heavy path 上）なので、`id` が小さい方（浅い方）がそのまま `lca` です。

### 5.2 `dist(u, v)` と `is_ancestor(anc, v)`
- `dist(u, v)`: `l = lca(u, v)` を求め、`l == -1` なら `-1`、そうでなければ `depth[u] + depth[v] - 2 * depth[l]`（$O(\log N)$）。
- `is_ancestor(anc, v)`: 不変条件 3 そのもので `id[anc] <= id[v] && id[v] < out[anc]`（$O(1)$、非連結でも別成分の区間が互いに素なので正しく `false`）。

### 5.3 `la(v, k)`（Level Ancestor）
```cpp
if (k < 0 || k > depth[v]) return -1;
while (v != -1) {
  int h = head[v];
  int step = id[v] - id[h];
  if (k <= step) return tour[id[v] - k];
  k -= step + 1;
  v = par[h];
}
return -1;
```
- `step = id[v] - id[h]` は、`v` と同じ heavy path 上で上れる最大距離です（不変条件 2）。
- `k <= step` なら、目的の祖先はこの heavy path 上にあるので **`tour[id[v] - k]`** を $O(1)$ で返します。
- 足りなければ、`h` の親 `par[h]` へ 1 本 light edge を跨いで移るため、消費距離は **`step + 1`** です。

### 5.4 `jump(u, v, k)`
- `l = lca(u, v)` が `-1` または `k < 0` なら `-1`。
- 上り区間長 `d1 = depth[u] - depth[l]` に対し `k <= d1` なら `la(u, k)`。
- 下り区間長 `d2 = depth[v] - depth[l]` に対し `k <= d1 + d2` なら、`v` から逆に **`d1 + d2 - k`** 個上った `la(v, d1 + d2 - k)`。
- それ以外はパス長超過のため `-1`。

### 5.5 `subtree_range(u, edge)` と `edge_id(u, v)`
- `subtree_range(u, edge)`: `{id[u] + (edge ? 1 : 0), out[u]}`。
  - `edge = true` のとき `u` 自身の位置 `id[u]`（＝ `u` の親辺に対応）をスキップするため、葉 `u`（`out[u] == id[u] + 1`）では空区間 `{id[u] + 1, id[u] + 1}` を返します。
- `edge_id(u, v)`: `assert(par[u] == v || par[v] == u)` で隣接を確認し、深い側（`(par[u] == v) ? u : v`）の `id` を返します。

### 5.6 `for_each_path(u, v, f, edge)`（可換専用）
```cpp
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
```
- `lca` と同じ不変条件 4 に基づき、`u` 側と `v` 側の区間を交互に引き上げて処理します。そのため呼び出し順は `u → v` 順ではなく、**可換（かつ結合的）な演算専用**です。
- 最後の `if (l < r)` ガードは、`u == v` かつ `edge == true` のときに `l == id[u] + 1 == r` となる空区間で `f` を呼ばないようにするためのものです。

### 5.7 `path_query_ranges(u, v, edge)` と `for_each_path_ordered`（非可換対応）
```cpp
int l = lca(u, v);
assert(l != -1);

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
  if (v != l) down_segs.push_back({id[l] + 1, id[v] + 1});
} else {
  down_segs.push_back({id[l], id[v] + 1});
}
std::reverse(down_segs.begin(), down_segs.end());
```

- **なぜ `while (depth[head[u]] > depth[l])` が必ず `l` と同じ heavy path で止まるか？**  
  ループ中、`u` は常に `l` の子孫です。`u` が `l` と別の heavy path にいる間は、`head[u]` は必ず `l` の真の子孫（`depth[head[u]] > depth[l]`）になります。逆に `head[u]` が `l` と同じ heavy path に入った瞬間、`head[u] == head[l]` となり `depth[head[u]] == depth[head[l]] <= depth[l]` で確実に抜けます。
- **なぜ `up_segs` の最後の区間が `id[l] + 1` から始まるか？**  
  `l` 自体は `down_segs` 側で 1 回だけ含める（`edge = true` ならどちらにも含めない）ことで、二重カウントを防いでいます。
- **なぜ `down_segs` だけ `std::reverse` し、各区間 `[l, r)` は反転しないのか？**  
  - `v` 側から `l` 側へ遡りながら push するため、`down_segs` は最初「下→上」順になっています。これを `std::reverse` することで、`lca → v`（上→下）順に整えます。
  - 各区間 `[l, r)` 自体は常に **`l < r`（HLD 昇順＝上→下）** のまま返すため、ACL の `segtree::prod(l, r)` / `lazy_segtree::apply(l, r, f)` に加工なしで渡せます。
- **`for_each_path_ordered`** は `path_query_ranges(u, v, edge)` を呼び、`up_segs` を `up_f` に、`down_segs` を `down_f` に順に渡す薄いラッパーです。

#### コーナーケースの実測結果（7 頂点木）

| 呼び出し `(u, v, edge)` | `lca` | `up_segs` | `down_segs` |
| :--- | :---: | :--- | :--- |
| `(2, 2, false)` | `2` | （空） | `[2, 3)` |
| `(2, 2, true)` | `2` | （空） | （空） |
| `(1, 4, false)` | `1` | （空） | `[1, 4)` |
| `(1, 4, true)` | `1` | （空） | `[2, 4)` |
| `(4, 1, false)` | `1` | `[2, 4)` | `[1, 2)` |
| `(4, 1, true)` | `1` | `[2, 4)` | （空） |
| `(3, 6, false)` | `0` | `[4, 5), [1, 2)` | `[0, 1), [5, 7)` |
| `(3, 6, true)` | `0` | `[4, 5), [1, 2)` | `[5, 7)` |

---

## 6. 設計上のトレードオフ・拡張ポイント

1. **`path_query_ranges` が `std::vector` を返す理由**
   - 1 クエリあたりの区間数は $N = 2 \times 10^5$ でも高々 20 個前後（`up_segs` と `down_segs` 合計）と非常に小さく、構造化束縛 `auto [up, down] = hld.path_query_ranges(u, v);` の書きやすさを優先しています。
   - 極端に定数倍が厳しい問題では、`for_each_path` の方がヒープ確保ゼロで若干有利です（可換クエリの場合）。
2. **データ構造（セグ木）を HLD から分離している理由**
   - HLD 自体は「頂点/辺 ↔ インデックス `[0, n)` の対応と区間分解」だけに責務を絞る疎結合設計です。
   - これにより、通常の `segtree`・`lazy_segtree`・BIT・2 本持ちの非可換セグ木・`SegTreeBeats` など、問題ごとに任意の配列型データ構造と自由に組み合わせられます。
3. **重み付き木などへの拡張**
   - 辺重みの合計距離が必要なら、`HLD` 内に重みを埋め込むのではなく、`edge_id(u, v)` を使って累積和（または BIT / セグ木）を外側に 1 本持つだけで、更新あり・なし両方に対応できます。
   - `tour` / `id` / `out` が公開されているため、重み配列 `dist_root[v]` を自分で DFS せず `for (int i = 1; i < n; ++i) { int v = hld.tour[i]; if (hld.par[v] == -1) continue; ... }` のように HLD 訪問順（必ず親が先）で 1 パス計算する書き方も可能です。
