# 🗂️ `mylib` データ構造 機能・使い分けリファレンス

`include/mylib/` に収録されている全データ構造の「**何ができるか / 何ができないか / 計算量 / 主なメソッド / 使い分け**」を、コンテスト中に即断できるようにまとめた早見表です。  
（※ 通常の 1 次元セグ木・遅延セグ木・BIT は ACL の `segtree` / `lazy_segtree` / `fenwick_tree` を前提としています）

---

## 1. クイック選び方ガイド（逆引き表）

| やりたいこと | 使うべきクラス | ヘッダー | 計算量（クエリ） |
| :--- | :--- | :--- | :--- |
| 巨大な 1D 座標 ($10^9$〜$10^{18}$) の 1 点更新・区間集約 | `DynamicSegTree` | `DynamicSegTree.hpp` | $O(\log X)$ |
| 巨大な 1D 座標の**区間更新**・区間集約 | `LazyDynamicSegTree` | `LazyDynamicSegTree.hpp` | $O(\log X)$ |
| 1D 配列の過去バージョン保持・ロールバック（1 点更新） | `PersistentSegTree` | `PersistentSegTree.hpp` | $O(\log N)$ |
| 1D 配列の過去バージョン保持・分岐・**区間更新 / 区間コピー** | `LazyPersistentSegTree` | `LazyPersistentSegTree.hpp` | $O(\log N)$ |
| 固定 $H \times W$ 盤面の 1 点更新・矩形和（加算のみ・超高速） | `BIT2D` | `BIT2D.hpp` | $O(\log H \log W)$ |
| 固定 $H \times W$ 盤面の矩形加算・1 点取得 | `DualBIT2D` | `BIT2D.hpp` | $O(\log H \log W)$ |
| 固定 $H \times W$ 盤面の矩形加算・矩形和 | `RangeAddBIT2D` | `BIT2D.hpp` | $O(\log H \log W)$ |
| 固定 $H \times W$ 盤面の 1 点更新・矩形 min / max / gcd 等 | `SegTree2D` | `SegTree2D.hpp` | $O(\log H \log W)$ |
| 巨大平面 ($10^9 \times 10^9$) の 1 点更新・矩形集約 | `DynamicSegTree2D` | `DynamicSegTree2D.hpp` | $O(\log X \log Y)$ |
| 巨大平面 ($10^9 \times 10^9$) の**矩形加算・矩形和** | `LazyDynamicAddSum2D` | `LazyDynamicSegTree2D.hpp` | $O(\log X \log Y)$ |
| 巨大平面での**矩形代入・矩形アフィン・矩形加算 min** 等 | `LazyDynamicSegTree2D` | `LazyDynamicSegTree2D.hpp` | 四分木依存（疎向け） |
| 2D の過去バージョン保持（1 点更新・矩形集約） | `PersistentSegTree2D` | `PersistentSegTree2D.hpp` | $O(\log X \log Y)$ |
| 2D の過去バージョン保持（矩形加算・矩形和） | `LazyPersistentAddSum2D` | `LazyPersistentSegTree2D.hpp` | $O(\log X \log Y)$ |
| 2D の過去バージョン保持（任意の矩形作用・矩形コピー） | `LazyPersistentSegTree2D` | `LazyPersistentSegTree2D.hpp` | 四分木依存（疎向け） |
| 1D 配列の区間 `chmin` / `chmax` / `add` / 代入 ＋ 区間和・min・max | `SegTreeBeats` | `SegTreeBeats.hpp` | ならし $O(\log N)$〜$O(\log^2 N)$ |
| 円環配列上の跨ぎ区間更新・区間取得・円環二分探索・$O(1)$ 回転シフト | `CircularLazySegTree` | `CircularLazySegTree.hpp` | 回転 $O(1)$ / クエリ $O(\log N)$ |
| 静的配列の区間 min / max / gcd を $O(1)$ で取得 | `SparseTable` | `SparseTable.hpp` | $O(1)$ |
| 静的配列の区間和・区間積（非可換も可）を $O(1)$ で取得 | `DisjointSparseTable` | `DisjointSparseTable.hpp` | $O(1)$ |
| 任意モノイド（非可換可）の区間積 $O(1)$ ＋ 1 点更新 $O(\sqrt{N})$ | `SqrtTree` | `SqrtTree.hpp` | 取得 $O(1)$ / 更新 $O(\sqrt{N})$ |
| 静的配列の区間 $k$ 番目・頻度・範囲和・下位/上位 $k$ 和 | `WaveletMatrix` | `WaveletMatrix.hpp` | $O(\log M)$ |
| 静的非負配列の区間 **XOR 最小 / 最大 / $k$ 番目** | `BitWaveletMatrix` | `WaveletMatrix.hpp` | $O(\log \max A)$ |
| 静的任意型 (`double` / `string` 等) の区間範囲カウント・前後値・和 | `MergeSortTree` | `MergeSortTree.hpp` | $O(\log^2 N)$ |
| 動的集合で $k$ 番目に小さい値・`lower_bound`・順位取得 | `OrderStatisticSet` (`OSS`) | `OrderStatisticSet.hpp` | 期待 $O(\log N)$ |
| 3 次元・$D$ 次元の静的矩形和 / 静的いもす法 | `PrefixSum3D` / `MultiDimensionalPrefixSum` / `Imos3D` / `MultiDimensionalImos` | `MultiDimensionalCumulativeSum.hpp` | $O(2^D)$ / $O(1)$ |
| ブロック処理が必要な複雑な区間クエリ・区間更新 | `SqrtDecomposition` / `LazySqrtDecomposition` | `SqrtDecomposition.hpp` / `LazySqrtDecomposition.hpp` | $O(\sqrt{N})$ |
| 更新なしオフライン区間クエリを区間伸縮で処理 | `MosAlgorithm` (`Mo`) | `MosAlgorithm.hpp` | 全体 $O(N\sqrt{Q})$ |
| 木上の静的オフラインパスクエリ（頂点/辺集合・色種類数等） | `TreeMo` | `TreeMo.hpp` | 全体 $O(N\sqrt{Q})$ |
| Heavy-Light Decomposition（木パス・部分木クエリ、非可換合成・辺属性対応） | `HLD` | `HLD.hpp` | 構築 $O(N)$<br>パス分解 $O(\log N)$ |
| Functional Graph のサイクル分解・距離・巨大 $k$ 回遷移・モノイド積 | `FunctionalGraph` / `MonoidFunctionalGraph` | `FunctionalGraph.hpp` | $O(\log N)$ / $O(\log k)$ |
| 連結判定・グループ管理 | `UnionFind` | `UnionFind.hpp` | $O(\alpha(N))$ |
| ポテンシャル差・重み付き連結成分管理 | `WeightedUnionFind` | `WeightedUnionFind.hpp` | $O(\alpha(N))$ |
| マージテク（グループ別列挙・木上部分木マージ DSU on Tree） | `SmallToLargeDSU` / `TreeMerge` | `MergeTechnique.hpp` | 全体 $O(N \log N)$ |
| 数直線上の区間の結合・削除・被覆長・mex / 区間色塗り | `IntervalSet` / `IntervalMap` | `IntervalSet.hpp` | ならし $O(\log N)$ |
| 座標圧縮（前計算バッチ / 配列一括変換） | `CoordinateCompression` / `compress` | `CoordinateCompression.hpp` | $O(\log N)$ / $O(N\log N)$ |
| 多重集合・区間一致・順列判定の高速ハッシュ | `ZobristHash` / `DynamicZobristHash` / `ZobristSet` / `ZobristMultiset` / `ZobristGrid` | `ZobristHash.hpp` | $O(1)$ / $O(\log N)$ |
| 一次関数群 $ax+b$ の最小 / 最大（傾きが単調） | `MonotoneCHT` | `CHT.hpp` | $O(\log N)$ / 償却 $O(1)$ |
| 一次関数群 $ax+b$ の最小 / 最大（傾き任意） | `DynamicCHT` | `CHT.hpp` | $O(\log N)$ |
| 文字列ハッシュ（一致・点更新・回文・LCP） | `DoubleRollingHash` | `DoubleRollingHash.hpp` | $O(1)$ / $O(\log N)$ |
| 文字列への任意位置挿入・削除・区間文字種数 | `DynamicStringTreap` | `DynamicStringTreap.hpp` | 期待 $O(\log N)$ |
| 複数文字列の禁止判定 (Aho-Corasick) / 汎用数列辞書 | `Trie` / `MapTrie` | `Trie.hpp` | $O(\|S\|)$ |
| 文字列・配列の全中心の最長回文・部分回文 $O(1)$ 判定・回文総数 | `Manacher` | `Manacher.hpp` | 構築 $O(N)$ / 判定 $O(1)$ |
| 文字列・配列の異なる部分文字列数・出現頻度・LCS・辞書順 $k$ 番目 | `SuffixAutomaton` / `MapSuffixAutomaton` | `SuffixAutomaton.hpp` | 構築 $O(N)$ / $O(N \log \|\Sigma\|)$ |

---

## 2. セグメント木ファミリー完全比較表

`mylib` の 10 個のセグ木ファイル + ACL の `segtree` / `lazy_segtree` を一覧比較します。

| クラス名 | 次元 | 巨大座標 ($10^9$〜$10^{18}$) | 区間更新 (遅延) | 永続化 (過去版保持) | `max_right` / `min_left` | `mapping` の引数 | 主な制約・注意点 |
| :--- | :---: | :---: | :---: | :---: | :---: | :--- | :--- |
| `atcoder::segtree` | 1D | ✗ | ✗ | ✗ | ○ | — | 固定サイズ $N$・非可換 OK |
| `atcoder::lazy_segtree` | 1D | ✗ | ○ | ✗ | ○ | `(F, S)` | 固定サイズ $N$・非可換 OK |
| `DynamicSegTree` | 1D | ○ | ✗ | ✗ | ○ | — | 点更新のみ・非可換 OK |
| `LazyDynamicSegTree` | 1D | ○ | ○ | ✗ | ○ | `(F, S, len)` | 第 8 引数 `init_node(l, r)` で 0 初期化可 |
| `PersistentSegTree` | 1D | ✗ | ✗ | ○ | ○ | — | 固定長・差分 `kth_element` あり |
| `LazyPersistentSegTree` | 1D | ✗ | ○ | ○ | ○ | `(F, S)` | `copy_range` あり・参照時ノード消費 0 |
| `SegTree2D` | 2D | ✗ | ✗ | ✗ | ✗ | — | $H \times W$・`op` は**可換**必須 |
| `DynamicSegTree2D` | 2D | ○ | ✗ | ✗ | ✗ | — | `op` は**可換**必須 |
| `LazyDynamicAddSum2D` | 2D | ○ | 矩形加算のみ | ✗ | ✗ | — (特化型) | 矩形和専用だが細長い矩形でも確実に $O(\log X \log Y)$ |
| `LazyDynamicSegTree2D` | 2D | ○ | 汎用矩形作用 | ✗ | ✗ | `(F, S, h, w)` | 四分木のため細長矩形連打に注意・`init_node` 対応 |
| `PersistentSegTree2D` | 2D | ○ | ✗ | ○ | ✗ | — | `op` は**可換**必須・参照時ノード消費 0 |
| `LazyPersistentAddSum2D` | 2D | ○ | 矩形加算のみ | ○ | ✗ | — (特化型) | 細長矩形でも $O(\log X \log Y)$・メモリ使用量やや大きめ |
| `LazyPersistentSegTree2D` | 2D | ○ | 汎用矩形作用 | ○ | ✗ | `(F, S, h, w)` | 永続四分木・`copy_rect` / `init_node` 対応 |
| `SegTreeBeats` | 1D | ✗ | `chmin`/`chmax`/`add`/`assign` | ✗ | ✗ | — (特化型) | 区間 min/max 制限変更 + 区間和をならし処理 |
| `CircularLazySegTree` | 1D (円環) | ✗ | ○ | ✗ | ○ (`_len`) | `(F, S)` | 非可換 OK・$l > r$ 自動跨ぎ・$O(1)$ 回転シフト |

---

## 3. カテゴリ別詳細リファレンス

### 3.1 セグメント木系

#### `DynamicSegTree` (`DynamicSegTree.hpp`)
- **できること**: `[L, R)`（負座標や $10^{18}$ 可）での 1 点代入 `set`、1 点作用 `apply`、区間積 `prod`、全区間 `all_prod`、二分探索 `max_right` / `min_left`。非可換モノイド対応。
- **できないこと**: 区間更新、過去バージョンの保持。
- **計算量**: 全操作 $O(\log(R - L))$、`all_prod` $O(1)$。

#### `LazyDynamicSegTree` (`LazyDynamicSegTree.hpp`)
- **できること**: `[L, R)` での区間作用 `apply(l, r, f)`、1 点代入/作用、区間積 `prod`、二分探索 `max_right` / `min_left`。第 8 引数 `init_node(l, r)` で未生成区間の初期値（例: Range Add + Min の `0`）を指定可。
- **できないこと**: 過去バージョンの保持。
- **注意**: `mapping(F f, S s, long long len)` に区間長 `len` が渡される。

#### `PersistentSegTree` (`PersistentSegTree.hpp`)
- **できること**: `build` / `build_empty` 後に過去バージョン `root` を壊さず `set` / `apply` で新しい `root` を発行。`get` / `prod` / `max_right` / `min_left` に加え、2 バージョンの差分で区間 $k$ 番目要素の添字を取る `kth_element(root_l, root_r, k)` を搭載。
- **できないこと**: 区間更新（→ `LazyPersistentSegTree`）、動的巨大座標。
- **計算量**: 構築 $O(N)$、各操作 $O(\log N)$。

#### `LazyPersistentSegTree` (`LazyPersistentSegTree.hpp`)
- **できること**: ACL `lazy_segtree` と同一の型引数で、過去バージョンを保ったまま `apply(root, l, r, f)`・`set`・別バージョン区間コピー `copy_range(dst_root, src_root, l, r)` が可能。参照 (`get`, `prod`, `max_right`, `min_left`) は `const` でノード消費 0。
- **できないこと**: 巨大座標（配列サイズ $N$ 固定）。メモリを多く使うため大量更新時は `reserve(2 * N + Q * 80)` 推奨。
- **計算量**: 構築 $O(N)$、各操作 $O(\log N)$。

#### `SegTree2D` (`SegTree2D.hpp`)
- **できること**: 固定 $H \times W$ の `build(grid)`, `set(r, c, val)`, `get(r, c)`, `prod(r1, c1, r2, c2)`。メモリ $4HW$ 要素で非再帰実装のため非常に高速。
- **できないこと**: 可換でない演算（`op(a, b) == op(b, a)` 必須）、矩形更新、巨大座標。
- **計算量**: 構築 $O(HW)$、更新・矩形取得 $O(\log H \log W)$、`get` $O(1)$。

#### `DynamicSegTree2D` (`DynamicSegTree2D.hpp`)
- **できること**: 座標 `[XL, XR) × [YL, YR)` 上で 1 点置き換え `set`・1 点作用 `apply`・矩形取得 `prod`・`get`・`all_prod`。`min` / `max` / `gcd` のように逆元がない可換モノイドでも `set` が正しく動く。
- **できないこと**: 矩形更新、過去バージョン保持、非可換演算。
- **計算量**: 1 点操作・矩形クエリ $O(\log X \log Y)$、`all_prod` $O(1)$。

#### `LazyDynamicSegTree2D` / `LazyDynamicAddSum2D` (`LazyDynamicSegTree2D.hpp`)
- **`LazyDynamicSegTree2D`（四分木）**: 矩形 Assign / Affine / Add + Min などの**汎用遅延作用素**に対応 (`mapping(f, s, h, w)`、`init_node` 省略可)。ただし最悪計算量は矩形周囲長に比例するため、$H, W$ が大きく細長い矩形更新が多い場合は不向き。
- **`LazyDynamicAddSum2D`（タグ永続 2D 木）**: **矩形加算 (`add`) と矩形総和 (`sum`) のみ**に対応。$10^9 \times 10^9$ の細長い矩形でも**確実に 1 クエリ $O(\log X \log Y)$**、ただし汎用作用素 (`min`, 代入など) は不可。

#### `PersistentSegTree2D` (`PersistentSegTree2D.hpp`)
- **できること**: 2D 配列 `build` または `empty_root()` から過去バージョンを保ったまま `set` / `apply` / `get` / `prod` / `all_prod`。参照系はノード消費 0。可換モノイド対応。
- **できないこと**: 矩形更新、非可換演算。
- **計算量**: `build` $O(HW \log H)$、更新・取得 $O(\log X \log Y)$。

#### `LazyPersistentSegTree2D` / `LazyPersistentAddSum2D` (`LazyPersistentSegTree2D.hpp`)
- **`LazyPersistentSegTree2D`**: 汎用矩形作用 + `copy_rect(dst_root, src_root, ...)` + 過去バージョン保持（四分木）。
- **`LazyPersistentAddSum2D`**: 矩形加算 + 矩形和 + 過去バージョン保持（確実に $O(\log X \log Y)$、更新 $Q$ が多いときは座標圧縮併用推奨）。

#### `SegTreeBeats` (`SegTreeBeats.hpp`)
- **できること**: 区間 `range_chmin(l, r, x)`・`range_chmax(l, r, x)`・`range_add(l, r, x)`・`range_update(l, r, x)`・1 点 `set(p, x)` と、区間 `range_sum`・`range_min`・`range_max`・`get(p)`・`all_sum` / `all_min` / `all_max`。
- **できないこと**: 任意モノイドの抽象化、`max_right` / `min_left`、永続化。
- **計算量**: 構築 $O(N)$、各更新 ならし $O(\log N)$（`chmin`/`chmax` + `add` 混在時は最悪ならし $O(\log^2 N)$）、取得 $O(\log N)$。

#### `CircularLazySegTree` (`CircularLazySegTree.hpp`)
- **できること**: ACL `lazy_segtree` と同一テンプレート引数で、$l > r$ の跨ぎ区間を含む半開 `[l, r)`・閉 `[l, r]`・長さ指定 (`prod_len` / `apply_len`)・`apply_all`・`max_right_len` / `min_left_len`（長さ 0〜$N$ の円環二分探索）・`rotate_left(k)` / `rotate_right(k)`（$O(1)$ 回転シフト）・`to_vector()` に対応。非可換モノイド対応、負数や $N$ 以上の添字も自動正規化。
- **できないこと**: 永続化・巨大座標・$2$ 周以上の二重ラップ加算（`len >= N` は全周 $1$ 回分に丸められる）。
- **計算量**: 構築・`to_vector` $O(N)$、回転シフト $O(1)$、各点/区間更新・取得・円環二分探索 $O(\log N)$。

---

### 3.2 静的配列・値域クエリ・多次元累積和

#### `SparseTable` (`SparseTable.hpp`)
- **できること**: 更新のない静的配列に対し `min`, `max`, `gcd`, `and`, `or` などの**冪等 (`op(x, x) == x`) な結合律演算**の区間 `[l, r)` クエリを `query(l, r)` で処理。
- **できないこと**: 更新、区間和・行列積（冪等でない演算 → `DisjointSparseTable`）。
- **計算量**: `build` $O(N \log N)$、クエリ **$O(1)$**。

#### `DisjointSparseTable` (`DisjointSparseTable.hpp`)
- **できること**: 更新のない静的配列に対し、冪等性が不要な**任意の半群演算**（区間和、区間積、非可換な行列積やアフィン変換合成）を `prod(l, r)` で処理。1 点取得 `get(p)` も可。
- **できないこと**: 要素の更新。
- **計算量**: 構築 $O(N \log N)$、クエリ **$O(1)$**。

#### `SqrtTree` (`SqrtTree.hpp`)
- **できること**: ACL `segtree` 互換 (`<S, op, e>`) で非可換モノイドの区間積 `prod(l, r)` を **$O(1)$**、1 点更新 `set(p, x)` を **$O(\sqrt{N})$** で処理（`build`, `get`, `all_prod` も搭載）。
- **使い分け**: 更新が一切ないなら `DisjointSparseTable` が軽量・高速。通常の点更新 + 同程度の区間クエリ数なら ACL `segtree` ($O(\log N)$)。**更新が少なく区間クエリが極端に多いとき**に `SqrtTree` が有利。
- **計算量**: 構築 $O(N \log \log N)$、取得 **$O(1)$**、1 点更新 **$O(\sqrt{N})$**。

#### `MergeSortTree` (`MergeSortTree.hpp`)
- **できること**: 算術型だけでなく `double`, `string`, `pair` 等を含む任意の静的配列に対し、区間 `[l, r)` の
  - 範囲カウント: `count_less`, `count_less_equal`, `count_greater`, `count_greater_equal`, `count_equal`, `count_range`, `count_range_closed`
  - 範囲総和（算術型 `T`）: `sum_all`, `sum_less`, `sum_less_equal`, `sum_greater`, `sum_greater_equal`, `sum_range`, `sum_range_closed`, `count_and_sum_*`
  - 極値・前後値: `min_value`, `max_value`, `prev_value`, `prev_or_equal`, `next_value`, `next_or_equal`
  - $k$ 番目: `kth_smallest`, `kth_largest`
- **できないこと**: 要素の更新、$k$ 番目クエリの高速連打（$O(\log^3 N)$ のため `WaveletMatrix` が速い）、頻度上位 $k$ 個、XOR 最適化。
- **計算量**: 構築 $O(N \log N)$、カウント・和・前後値 $O(\log^2 N)$、全体最小/最大/総和 $O(\log N)$、$k$ 番目 $O(\log^3 N)$。

#### `WaveletMatrix` / `BitWaveletMatrix` (`WaveletMatrix.hpp`)
- **`WaveletMatrix<T, SumT, EnableSum>`**（座標圧縮版・負値/$10^{18}$/非数値型可）:
  - **できること**: `access`, `rank` / `count_equal`, `kth_smallest` / `kth_largest`, `min_value` / `max_value`, `count_less` / `count_less_equal` / `count_greater` / `count_greater_equal` / `range_freq` / `count_range_closed`, `prev_*` / `next_*`, 出現回数上位 $k$ 個 `top_k_freq(l, r, k)`, 範囲和 `sum_*` / `count_and_sum_*`, 下位/上位 $k$ 個和 `kth_smallest_sum` / `kth_largest_sum`。
  - **できないこと**: 配列の更新、区間 XOR クエリ（→ `BitWaveletMatrix`）。
  - **計算量**: 構築 $O(N \log M)$、各クエリ **$O(\log M)$**（`top_k_freq` は $O(k \log M)$、`sum_all` は $O(1)$、$M \le N$ は値の種類数）。
- **`BitWaveletMatrix<Int>`**（非負整数特化・生ビット版）:
  - **できること**: 上記の `kth_smallest` / `kth_largest` / `count_equal` / `count_less` / `range_freq` に加え、区間内の最小/最大/$k$ 番目 XOR **`min_xor(l, r, xor_val)` / `max_xor` / `kth_xor`**。
  - **できないこと**: 負の値、範囲和や `top_k_freq`（必要なら `WaveletMatrix`）。
  - **計算量**: 構築・各クエリ $O(\log \max A)$。

#### `MultiDimensionalCumulativeSum.hpp`
- **収録クラス**: `MultiDimensionalPrefixSum<T, D>`, `MultiDimensionalImos<T, D>`, `DynamicPrefixSumND<T>`, `DynamicImosND<T>`, `PrefixSum3D<T>`, `Imos3D<T>`。
- **できること**: $D$ 次元グリッド（または 3D）に対する前計算累積和・矩形加算いもす法。すべて `set`/`add` → `build()` → クエリ の流れで使う。
- **できないこと**: `build()` 後の動的更新（2D で更新が必要なら `BIT2D`）。
- **計算量**: 構築 $O(D \prod N_k)$、多次元累積和クエリ $O(2^D)$（3D は定数 $O(1)$）、いもす `add` $O(2^D)$ / `get` $O(1)$。

---

### 3.3 2次元 BIT・平方分割・オフラインクエリ

#### `BIT2D` / `DualBIT2D` / `RangeAddBIT2D` (`BIT2D.hpp`)
- **`BIT2D<T>`**: 1 点加算 `add(r, c, val)` ＋ 矩形和 `sum(r1, c1, r2, c2)` / `prefix_sum` / `get`。
- **`DualBIT2D<T>`**: 矩形加算 `add(r1, c1, r2, c2, val)` ＋ 1 点取得 `get(r, c)`。
- **`RangeAddBIT2D<T>`**: 矩形加算 `add(r1, c1, r2, c2, val)` ＋ 矩形和 `sum(r1, c1, r2, c2)`（内部で 4 本の BIT を使用、`__int128_t` 中間計算対応）。
- **できないこと**: `min` / `max` / `gcd` など逆元のない演算（→ `SegTree2D` / `LazyDynamicSegTree2D`）、巨大座標 $10^9$（→ `LazyDynamicAddSum2D`）。
- **計算量**: すべて $O(\log H \log W)$、定数倍が極めて軽い。

#### `SqrtDecomposition` / `LazySqrtDecomposition` (`SqrtDecomposition.hpp` / `LazySqrtDecomposition.hpp`)
- **できること**: ACL の `segtree` / `lazy_segtree` と同一インターフェースの平方分割 (`set`, `get`, `apply`, `prod`, `all_prod`, `max_right`, `min_left`)。ブロック内で特殊な管理をしたいときの手書きベースとしても利用可。
- **計算量**: 更新・クエリ $O(\sqrt{N})$（通常のモノイドなら ACL のセグ木の方が $O(\log N)$ で高速）。

#### `MosAlgorithm` (`MosAlgorithm.hpp` / エイリアス `Mo`)
- **できること**: 配列への更新がないオフラインの区間 `[l, r)` クエリ群に対し、区間の左右端を 1 ずつ伸縮する関数（`run(add, del, out)` または左右別版 `run(add_l, add_r, del_l, del_r, out)`）だけで全クエリを処理（Hilbert 曲線風の奇偶ソート付き）。
- **できないこと**: オンラインクエリ、配列要素の更新。
- **計算量**: 全体 $O(N \sqrt{Q} \times \text{1回伸縮コスト})$。

#### `TreeMo` (`TreeMo.hpp`)
- **できること**: 木上の静的オフラインパスクエリに対し、入出オイラーツアー + HLD LCA + 出現トグル管理を自動処理し、パス上頂点クエリ `run_vertex(add_v, del_v, out)` とパス上辺クエリ `run_edge(add_eid, del_eid, out)` を処理（`add_edge(u, v)` が返した辺 ID がそのまま渡される）。非再帰 DFS のため深い木でも安全。
- **できないこと**: オンライン更新、パス順序に依存する非可換クエリ（部分木クエリのみなら `TreeMerge` が高速）。
- **計算量**: 構築 $O(N)$、LCA $O(\log N)$、クエリ処理 全体 $O(N \sqrt{Q} \times \text{1回伸縮コスト})$。

#### `HLD` (`HLD.hpp` / 詳細: `hld.md`, 内部実装: `hld_internals.md`)
- **できること**: `Algo/1.cpp` と同じ `id / head / par / depth / sub` ＋ 訪問順配列 `tour` (`tour[id[v]] == v`) ＋ `out` (`[id[v], out[v])`) を非再帰構築。`lca`, `dist`, `is_ancestor`, `la`, `jump`, `subtree_range(u, edge)`, `edge_id(u, v)`、可換パス分解 `for_each_path`、非可換パス分解 `path_query_ranges` / `for_each_path_ordered`（`up_segs` が $u \to \text{lca}$ 順、`down_segs` が $\text{lca} \to v$ 順）に対応。森（非連結）対応。
- **計算量**: 構築 $O(N)$、`lca` / `dist` / `la` / `jump` / パス分解 $O(\log N)$、`is_ancestor` / `subtree_range` $O(1)$。

#### `FunctionalGraph` / `MonoidFunctionalGraph<S, op, e>` (`FunctionalGraph.hpp`)
- **`FunctionalGraph`（空間 $O(N)$ 軽量版）**: 非再帰 Kahn 剥ぎ取り + HLD により、サイクル分解 (`cycles`, `in_cycle`, `cycle_id`, `cycle_len`, `cycle_pos`, `cycle_entry`, `dist_to_cycle`, 逆木 `children`)・巨大 $k$ 回遷移 `jump(v, k)` ($O(\log N)$)・到達距離 `dist(u, v)` ($O(1)$) を提供。
- **`MonoidFunctionalGraph<S, op, e>`（遅延ダブリング版）**: 非可換モノイド積付きの `jump_prod(v, k)`・`prod(v, k)` とダブリング上二分探索 `max_steps(v, pred, max_k)` を $O(\log k)$ で提供。

---

### 3.4 連結・集合・区間・順序・ハッシュ

#### `UnionFind` (`UnionFind.hpp`)
- **できること**: 連結判定 `same`, 併合 `merge`, 代表元 `root`, サイズ `size`, 全連結成分列挙 `groups`。
- **できないこと**: 辺の削除（オフラインなら Time-Travel / Undo が別途必要）、ポテンシャル管理。

#### `WeightedUnionFind` (`WeightedUnionFind.hpp`)
- **できること**: 要素間のポテンシャル差 `weight(y) - weight(x) = w` を保ちながら `merge(x, y, w)`（矛盾時 `false` を返す）、`same`, 差分取得 `diff(x, y)`、`groups`。
- **できないこと**: 非可換な関係や一般の不等式制約（`<=` の不等式なら `DifferenceConstraints.hpp` を使用）。

#### `OrderStatisticSet` (`OrderStatisticSet.hpp` / エイリアス `OSS`)
- **できること**: Treap ベースの動的順序付き集合 (`insert`, `erase`, `get_index`, `get_from_bottom(k)`, `get_from_top(k)`, `lower_bound`, `upper_bound`)。C++ 標準 `std::set` ではできない「今入っている要素の中で $k$ 番目」「値が何番目か」を動的処理。
- **注意**: 多重集合 (multiset) ではなく重複要素は 1 つのみ保持。`get_from_bottom` / `lower_bound` 等の戻り値は `const T*`（存在しない場合は `nullptr`）。
- **計算量**: 各操作 期待 $O(\log N)$。

#### `IntervalSet` / `IntervalMap` (`IntervalSet.hpp`)
- **`IntervalSet<T>`**: 半開区間 `[l, r)` の和集合を管理 (`insert`, `erase`, `contains`, `intersects`, `covered_length`, `mex(x)`, `prev_absent(x)`)。追加/削除された差分区間をコールバックで受け取る `erase` や `erase_strictly_removed` も搭載。
- **`IntervalMap<T, V>`**: 区間 `[l, r)` に値（色）を塗り替える Chtholly Tree 風の `assign(l, r, val)` と、範囲走査 `for_each(l, r, fn)`。
- **計算量**: ならし $O(\log N)$（`for_each` は範囲内区間数に比例）。

#### `CoordinateCompression` (`CoordinateCompression.hpp`)
- **できること**: 値の範囲が巨大な配列を `0..M-1` の連番添字に変換・逆引き (`add`, `build`, `operator()(x)`, `size`、`vals[idx]` で元値復元)、および 1 行で配列ごと変換する `compress(vec)`。

#### `ZobristHash` ファミリー (`ZobristHash.hpp`)
- **`ZobristHash<T>`**（静的配列）: 任意の区間の**多重集合一致** `same_multiset`・**奇数回集合一致** `same_xor`・**すべて偶数個か** `is_all_even`・**順列か** `is_permutation` を $O(1)$ 判定。
- **`DynamicZobristHash<T>`**（点更新対応・内部 BIT）: 上記を 1 点変更 `set(idx, val)` 付きで $O(\log N)$ 処理。
- **`ZobristSet<T>` / `ZobristMultiset<T>`**: 動的な集合・多重集合の現在状態の 128bit ハッシュ (`insert`, `erase`, `toggle`, `get_hash`, `get64`)。
- **`ZobristGrid`**: 2D 盤面（スライドパズルや状態同一判定）の点変更 `set`・セル交換 `swap_cells` 対応ハッシュ。

#### `MergeTechnique` (`MergeTechnique.hpp`)
- **`merge_small_to_large(a, b)`**: 任意の STL コンテナ (`set`, `vector`, `unordered_map` 等) 2 つを小さい方から大きい方へマージ。
- **`SmallToLargeDSU`**: グループごとの全要素 `vector` を保持し、マージ時に要素移動コールバック `on_move` を呼ぶ DSU。
- **`TreeMerge`**: Euler Tour ベースの **DSU on Tree (Sack)** で、木上の全頂点の部分木クエリを全体 $O(N \log N)$ で処理 (`add`, `remove`, `answer`)。

---

### 3.5 CHT・文字列

#### `MonotoneCHT` / `DynamicCHT` (`CHT.hpp`)
- **`MonotoneCHT<T, isMin>`** (`deque`): 直線の傾きが**広義単調**（昇順/降順両対応、違反時 `assert`）なら、`add` 償却 $O(1)$、任意 `query(x)` $O(\log N)$、単調クエリ `query_monotone_inc` / `query_monotone_dec` 償却 $O(1)$。`__int128_t` で交点オーバーフロー防止。
- **`DynamicCHT<T, isMin>`** (`multiset` / LineContainer): 傾き・クエリ順ともに任意。`add`, `query` ともに $O(\log N)$。負数安全な `div_floor` と `__int128_t` 演算対応。

#### `MinPlusConvolution` (`MPC`) (`MinPlusConvolution.hpp`)
- **`convex_convex(a, b)`**: 下に凸な数列同士の $(\min, +)$ 畳み込みを $O(N + M)$（Minkowski sum）で計算。
- **`convex_arbitrary(a, b)` / `arbitrary_convex(a, b)`**: 凸数列 × 任意数列の $(\min, +)$ 畳み込みを **SMAWK アルゴリズム** で完全線形 $O(N + M)$ 計算。
- **`convolve_all(seqs)`**: 複数の凸数列を長さ昇順に一括畳み込み $O((\sum |a_i|)\log K)$。整数型は `__int128_t` で差分・比較オーバーフローを防止。

#### `TwelvefoldWay<mint>` (`TW<mint>`) (`TwelvefoldWay.hpp`)
- **基礎・全射**: 自動拡張 `ensure` 付き `fact` / `inv_fact` / `inv` / `P` / `C` / `H`、および線形篩 $O(k)$ の `surjection(n, k)`。
- **第二種 / 第一種スターリング数**: 1 点 `stirling2(n, k)`（$O(k)$）、行 `stirling2_row` / `stirling1_row`、列 `stirling2_col` / `stirling1_col`（以上 $O(N \log N)$、`taylor_shift` 内蔵）、`stirling2_table` / `stirling1_table`（$O(NK)$）。第一種は `signed_stirling = true` で符号付き。
- **ベル数 / 分割数**: `bell(n, k)`（$O(\min(n, k))$、`n <= 10^{18}`）、`bell_all` / `bell_row`（$O(N \log N)$）、`partition_all`（五角数 + `FPS::inv`, $O(N \log N)$）、`partition_all_sqrt`（$O(N\sqrt{N})$）、`partition_col`（$O(N \log N)$）、`partition_table` / `partition_bounded_table`（$O(NK)$）。
- **対応 mod**: `modint998244353`（Radix-4 NTT）・`modint1000000007`・動的 `modint`（3-mod NTT + Garner）すべてでそのまま動作（`#include "FPS.hpp"`）。

#### `DoubleRollingHash` (`DoubleRollingHash.hpp`)
- **できること**: $2^{61}-1$ ダブルローリングハッシュ（実行時ランダム基数）により、区間ハッシュ `get(l, r)`・連結 `concat`・最長共通接頭辞 `lcp`・回文判定 `is_palindrome`・1 文字仮想変更 `get_with_change` に加え、点更新 **`set(idx, val)`** にも対応（未更新時 $O(1)$、更新後 $O(\log N)$）。

#### `DynamicStringTreap` (`DynamicStringTreap.hpp`)
- **できること**: 文字列の任意位置への文字挿入 `insert(i, c)` / `push_back(c)`・削除 `erase(i)`・書き換え `set(i, c)` と、任意区間 `[l, r)` に含まれるアルファベットの種類数取得 **`count_distinct(l, r)`** を期待 $O(\log N)$ で実行。

#### `Trie` / `MapTrie` (`Trie.hpp`)
- **`Trie`**: 英小文字 26 文字の Aho-Corasick 法（`add`, `build`, `contains_any(text)` で NG ワード集合のどれを含むか $O(|S|)$ で判定）。
- **`MapTrie<T>`**: 任意の数値・文字列列を `std::map` 遷移で管理する汎用 Trie (`insert`, `get_lexicographical_order`)。

#### `Manacher` (`Manacher.hpp`)
- **できること**: `string` / `vector<T>` を対象に偶数長・奇数長を含む全中心の最長回文半径 (`odd_radius`, `even_radius`, `odd_range`, `even_range`) を $O(N)$ 構築し、任意区間 `[l, r)` の `is_palindrome(l, r)` を $O(1)$ で判定。`longest_palindrome`, `count_palindromes`, `max_len_starting_at`, `max_len_ending_at` も搭載。
- **できないこと**: 動的な文字変更（点更新が必要なら `DoubleRollingHash`）。

#### `SuffixAutomaton<SIGMA, BASE>` / `MapSuffixAutomaton<T>` (`SuffixAutomaton.hpp` / 詳細: `suffix_automaton.md`)
- **`SuffixAutomaton<SIGMA = 26, BASE = 'a'>`**: 固定長配列 (`std::array<int, SIGMA>`) を用いる高速版。英小文字 (`'a'`〜`'z'`) などを $O(1)$ 遷移・構築 $O(N)$ で処理（`SuffixAutomaton<26, 'A'>` や `SuffixAutomaton<10, '0'>` 等も指定可）。範囲外文字は構築時のみ `assert` 対象、`contains` / `count_occurrences` / `first_occurrence` / `longest_common_substring` / `state_next` では安全に不一致扱い。
- **`MapSuffixAutomaton<T = char>`**: `std::map<T, int>` 遷移による汎用版。任意の文字種混在 `string` や数値列 `vector<T>` に対応。
- **できること**: オンラインでの異なる部分文字列数 `distinct_substrings()` ($O(1)$)、部分文字列検索 `contains`、出現回数 `count_occurrences`（空列 `n+1`）、初回出現位置 `first_occurrence`（0-indexed 開始位置）、最長共通部分文字列 `longest_common_substring`、辞書順 $k$ 番目部分文字列 `kth_distinct_substring` / `kth_distinct_substring_vec`。
- **DP・構造アクセサ**: `topo_order()`（`len` 昇順・逆順で DAG DP と Link 集約の両用）、`suffix_link_tree()`、`state_len`、`state_min_len`、`state_link`、`state_occ`（`v==0` は `n`）、`state_first_pos`（終了位置）、`state_next`、`state_transitions`。
- **注意点 / できないこと**: `extend()` 時は内部キャッシュが無効化されるため、`count_occurrences` / `state_occ` / `kth_distinct_substring` の逐次呼び出しは $O(N^2)$。動的な文字の削除・途中挿入は不可。

---

### 3.6 Cartesian Tree・小粒ユーティリティ

#### `CartesianTree` (`CartesianTree.hpp`)
- **できること**: `cartesian_tree(a, is_min = true)` / `cartesian_tree_max(a)`（非再帰単調スタック $O(N)$、タイブレークは小さい添字が上）。`root`, `parent`, `left`, `right`, `range`（各頂点の部分木が覆う半開区間 `[l, r)`）を同時返却。

#### `Util` ファミリー (`Util.hpp`)
- **ハッシュ・上位 2 つ管理**: `SplitMix64`（実行時ランダムソルト）、`PairHash`（`pair` / `tuple` / ネスト対応）、`Top2<T, IS_MAX>`、`Top2WithId<T, Id, IS_MAX>`（別 ID の上位 2 値管理・`best_except`）。
- **グリッド操作**: `rotate90` / `rotate90_ccw` / `rotate180` / `flip_h` / `flip_v` / `transpose` / `trim_grid` / `in_grid`（`vector<string>`・`vector<vector<T>>`・長方形・空グリッド両対応）。
- **整数・オーバーフロー安全演算**: `floor_div` / `ceil_div` / `safe_mod`（負数安全）、`isqrt` / `icbrt`（`__int128_t` 補正で `LLONG_MAX` まで厳密）、`sat_add` / `sat_mul` / `sat_pow`（上限クリップ飽和演算）。
- **配列・文字列加工 / ビット・DP 補助**: `rle`、`argsort`、`inv_perm`、`unique_sorted`、`count_in_range`、`make_vec`、`for_submasks`、`next_combination`、`to_base`、`from_base`。

---

## 4. よく迷うデータ構造の使い分けガイド

### Q1. 静的配列の区間 $[l, r)$ に「$x$ 未満の個数 / $k$ 番目 / 値域和」を聞かれたとき
- **基本の第 1 選択は `WaveletMatrix`**: $k$ 番目も範囲和もすべて $O(\log M)$ で最速。`kth_smallest_sum` や `top_k_freq` もこれだけ。
- **XOR が絡むなら `BitWaveletMatrix`**: `min_xor` / `max_xor` はこちら。
- **実装を軽くしたい / `MergeSortTree` しか思いつかない / `pair` や浮動小数に雑に使いたいとき**: `MergeSortTree`（ただし $k$ 番目が $O(\log^3 N)$ なので注意）。
- **1 点更新もしたいとき**: `WaveletMatrix` も `MergeSortTree` も更新不可 → 「座標圧縮 + 値域上の `PersistentSegTree`」ではなく、**2D 問題として `DynamicSegTree2D` や `BIT2D` + 座標圧縮、あるいは平方分割**を検討。

### Q2. 2 次元クエリが来たときの 6 択
1. **更新なし** → `MultiDimensionalPrefixSum` / `BIT2D`（あるいはオフライン平面走査＋1D セグ木が一番軽いことも多い）
2. **1 点加算＋矩形和（固定 $H \times W$）** → `BIT2D`（圧倒的に軽量）
3. **矩形加算＋矩形和（固定 $H \times W$）** → `RangeAddBIT2D`（or 1 点のみなら `DualBIT2D`）
4. **1 点更新＋矩形 min / max（固定 $H \times W$）** → `SegTree2D`
5. **座標が $10^9 \times 10^9$** →
   - 点更新なら **`DynamicSegTree2D`**
   - 矩形加算＋矩形和なら **`LazyDynamicAddSum2D`**（可能ならオフライン座標圧縮＋`RangeAddBIT2D` の方がさらに数倍高速・省メモリ）
   - 矩形代入・矩形 min 等なら **`LazyDynamicSegTree2D`**
6. **「過去の盤面も参照したい」** → `PersistentSegTree2D` / `LazyPersistentAddSum2D` / `LazyPersistentSegTree2D`

### Q3. 巨大座標 ($10^9$) は `DynamicSegTree` と「座標圧縮 + ACL `segtree`」のどちらを使うべき？
- **オフライン（先に使う座標・区間がすべて分かっている）**: 「`CoordinateCompression` + ACL `segtree`/`lazy_segtree`」の方がメモリ・速度ともに圧倒的に有利（特に 2D はこの差が大きい）。
- **オンライン（クエリの答えで次の座標が決まる）**: **`DynamicSegTree` / `LazyDynamicSegTree`** 一択。

### Q4. `SparseTable` と `DisjointSparseTable` の違いは？
- `min`, `max`, `gcd`（同じ要素を重ねても変わらない演算）→ **`SparseTable`**（構築定数倍・クエリ定数倍ともわずかに軽いが、`min`/`max`/`gcd` しかできない）
- 区間和、区間積、XOR、行列積など**一般の演算** → **`DisjointSparseTable`**
