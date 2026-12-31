# C++ Competitive Programming Library (`mylib`)

競技プログラミング（AtCoder / Codeforces / ICPC 等）向けの C++17 アルゴリズム・データ構造ライブラリ集です。  
AtCoder Library (ACL) の設計思想を踏襲しつつ、ACL に含まれない高度なデータ構造や典型アルゴリズムを幅広く網羅しています。

> **💡 各ライブラリのソースコード全文は折りたたまれています。「ソースコードを展開」をクリックすることで全文を閲覧・コピーできます。**

---

## 目次

- [特徴](#特徴)
- [クイック逆引きチートシート（コンテスト用）](#クイック逆引きチートシートコンテスト用)
- [ライブラリ詳細リファレンス](#ライブラリ詳細リファレンス)
  - [1. データ構造 (Data Structures)](#1-データ構造-data-structures)
    - [UnionFind](#unionfind)
    - [WeightedUnionFind (重み付きUF)](#weightedunionfind-重み付きuf)
    - [SparseTable](#sparsetable)
    - [DisjointSparseTable](#disjointsparsetable)
    - [SegTree2D (2次元セグ木)](#segtree2d-2次元セグ木)
    - [BIT2D (動的2次元BIT・双対BIT・領域加算和)](#bit2d-動的2次元bit双対bit領域加算和)
    - [DynamicSegTree (動的セグ木)](#dynamicsegtree-動的セグ木)
    - [PersistentSegTree (永続セグ木)](#persistentsegtree-永続セグ木)
    - [SqrtDecomposition (平方分割)](#sqrtdecomposition-平方分割)
    - [LazySqrtDecomposition (遅延平方分割)](#lazysqrtdecomposition-遅延平方分割)
    - [OrderStatisticSet (順序付き集合)](#orderstatisticset-順序付き集合)
    - [CoordinateCompression (座標圧縮)](#coordinatecompression-座標圧縮)
    - [MosAlgorithm (Mo's algorithm)](#mosalgorithm)
    - [TwoPointers (尺取り法)](#twopointers-尺取り法)
    - [ZobristHash (多重集合・区間一致・順列判定・動的ハッシュ)](#zobristhash-多重集合区間一致順列判定動的ハッシュ)
    - [IntervalSet / IntervalMap (区間を set で管理するテク・mex・Chtholly Tree)](#intervalset--intervalmap-区間を-set-で管理するテクmexchtholly-tree)
    - [MultiDimensionalCumulativeSum (3次元以上の多次元累積和・多次元いもす法)](#multidimensionalcumulativesum-3次元以上の多次元累積和多次元いもす法)
    - [MergeTechnique (マージテク・Small to Large・DSU on Tree)](#mergetechnique-マージテクsmall-to-largedsu-on-tree)
    - [MergeSortTree (マージソート木)](#mergesorttree-マージソート木)
    - [WaveletMatrix / BitWaveletMatrix (ウェーブレット行列)](#waveletmatrix--bitwaveletmatrix-ウェーブレット行列)
    - [CHT (Convex Hull Trick: MonotoneCHT / DynamicCHT)](#cht-convex-hull-trick-monotonecht--dynamiccht)
    - [DynamicSegTree2D (動的2次元セグ木)](#dynamicsegtree2d-動的2次元セグ木)
    - [LazyDynamicSegTree (遅延評価動的セグ木)](#lazydynamicsegtree-遅延評価動的セグ木)
    - [LazyDynamicSegTree2D / LazyDynamicAddSum2D (遅延評価動的2次元セグ木)](#lazydynamicsegtree2d--lazydynamicaddsum2d-遅延評価動的2次元セグ木)
    - [LazyPersistentSegTree (完全永続遅延セグ木)](#lazypersistentsegtree-完全永続遅延セグ木)
    - [PersistentSegTree2D (完全永続2次元セグ木)](#persistentsegtree2d-完全永続2次元セグ木)
    - [LazyPersistentSegTree2D / LazyPersistentAddSum2D (完全永続遅延2次元セグ木)](#lazypersistentsegtree2d--lazypersistentaddsum2d-完全永続遅延2次元セグ木)
    - [SegTreeBeats (Segment Tree Beats・区間chmin/chmax/add/update + min/max/sum)](#segtreebeats-segment-tree-beats区間chminchmaxaddupdate--minmaxsum)
    - [SqrtTree (O(1) クエリ・O(√N) 点更新モノイド木)](#sqrttree-o1-クエリo%E2%88%9An-点更新モノイド木)
    - [CircularLazySegTree (円環遅延セグ木・O(1)回転シフト対応)](#circularlazysegtree-円環遅延セグ木o1回転シフト対応)
  - [2. 文字列 (Strings)](#2-文字列-strings)
    - [DoubleRollingHash (安全なダブルローリングハッシュ・点更新対応)](#doublerollinghash-安全なダブルローリングハッシュ点更新対応)
    - [DynamicStringTreap (動的文字列平衡二分木)](#dynamicstringtreap-動的文字列平衡二分木)
    - [Trie / MapTrie](#trie--maptrie)
    - [Manacher (最長回文半径・部分回文 $O(1)$ 判定)](#manacher-最長回文半径部分回文-o1-判定)
    - [SuffixAutomaton / MapSuffixAutomaton (接尾辞オートマトン・SAM)](#suffixautomaton--mapsuffixautomaton-接尾辞オートマトンsam)
  - [3. グラフ・木 (Graphs & Trees)](#3-グラフ木-graphs--trees)
    - [Dijkstra (単一始点最短経路)](#dijkstra-単一始点最短経路)
    - [ZeroOneBFS (01-BFS・重み0/1最短経路)](#zeroonebfs-01-bfs重み01最短経路)
    - [BellmanFord (多機能ベルマンフォード法)](#bellmanford-多機能ベルマンフォード法)
    - [DifferenceConstraints (差分制約系・牛ゲー)](#differenceconstraints-差分制約系牛ゲー)
    - [TopologicalSort (トポロジカルソート)](#topologicalsort-トポロジカルソート)
    - [Rerooting (全方位木DP)](#rerooting-全方位木dp)
    - [EulerTour (オイラーツアー・LCA)](#eulertour)
    - [LowestCommonAncestor (LCA・木上の重み付き最短距離・パスJump)](#lowestcommonancestor)
    - [TreeDiameter (木の直径・パス復元・中心・最遠点距離)](#treediameter-木の直径パス復元中心最遠点距離)
    - [TreeMo (木上のMo's・静的パス上頂点/辺クエリ)](#treemo-木上のmos静的パス上頂点辺クエリ)
    - [HLD (Heavy-Light Decomposition・パス/部分木クエリ・非可換合成対応)](#hld-heavy-light-decompositionパス部分木クエリ非可換合成対応)
    - [FunctionalGraph / MonoidFunctionalGraph (有向出次数1グラフ・サイクル分解・モノイド付きダブリング)](#functionalgraph--monoidfunctionalgraph-有向出次数1グラフサイクル分解モノイド付きダブリング)
    - [CartesianTree (非再帰単調スタック・極大区間対応)](#cartesiantree-非再帰単調スタック極大区間対応)
  - [4. 数学・数論 (Math & Number Theory)](#4-数学数論-math--number-theory)
    - [NumberTheory (高速数論・素因数分解・CRT・一次不定方程式)](#numbertheory-高速数論素因数分解crt一次不定方程式)
    - [Prime (巨大素数判定・素因数分解・線形篩・区間篩)](#prime)
    - [OsakSieve (osa_k法・最小素因数SPF高速素因数分解)](#osaksieve-osa_k法最小素因数spf高速素因数分解)
    - [BiCoef (二項係数・順列・重複組合せ)](#bicoef-二項係数順列重複組合せ)
    - [Matrix (半環対応汎用行列累乗)](#matrix-半環対応汎用行列累乗)
    - [FPS (形式的冪級数・高速NTT / 疎FPS / Bostan-Mori)](#fps-形式的冪級数高速ntt--疎fps--bostan-mori)
    - [MinPlusConvolution (凸数列の (min, +) 畳み込み・SMAWK)](#minplusconvolution-凸数列の-min--畳み込みsmawk)
    - [TwelvefoldWay (写像12相・スターリング数・ベル数・分割数・全射)](#twelvefoldway-写像12相スターリング数ベル数分割数全射)
  - [5. 幾何 (Geometry)](#5-幾何-geometry)
    - [Geometry (2次元計算幾何)](#geometry-2次元計算幾何)
  - [6. 探索・最適化 (Search & Optimization)](#6-探索最適化-search--optimization)
    - [TernarySearch (三分探索)](#ternarysearch-三分探索)
    - [GoldenSectionSearch (黄金分割探索・フィボナッチ探索)](#goldensectionsearch-黄金分割探索フィボナッチ探索)
  - [7. ユーティリティ (Utilities)](#7-ユーティリティ-utilities)
    - [Util (ハッシュ・Top2・グリッド操作・整数安全演算・配列加工・ビット補助)](#util-ハッシュtop2グリッド操作整数安全演算配列加工ビット補助)
- [一括インクルード (All.hpp)](#一括インクルード-allhpp)
- [使い方と環境設定](#使い方と環境設定)

---

## 特徴

1. **ACL (AtCoder Library) 完全互換・高親和性**
   - 平方分割 (`SqrtDecomposition`)、遅延平方分割 (`LazySqrtDecomposition`) は ACL の `segtree` / `lazy_segtree` と同一の関数シグネチャ・二分探索メソッド (`max_right`, `min_left`) を実装しています。
   - 二項係数 (`BiCoef`) は `atcoder::modint` とシームレスに連携します。
2. **名前空間フリーで即戦力利用可能**
   - `namespace mylib` は除去されており、ファイルをインクルードまたはコードを提出用テンプレートに直接貼り付けてすぐ使えます。
3. **統一された PascalCase ファイル命名規則**
   - すべてのファイル名が `MyFavoriteClass.hpp` 形式に統一されており、クラス名からヘッダーファイルを直感的に特定できます。
4. **一括インクルード対応**
   - `#include "mylib/All.hpp"` または `#include "mylib.hpp"` を記述するだけで全ライブラリが利用可能になります。

---

## クイック逆引きチートシート（コンテスト用）

| やりたいこと / 典型シチュエーション | 推奨ライブラリ | 主な計算量 | ファイル |
| :--- | :--- | :--- | :--- |
| グループ分け・連結判定・成分サイズ | `UnionFind` | $O(\alpha(N))$ | `UnionFind.hpp` |
| $x - y = \text{diff}$ の差分制約・ポテンシャル差 | `WeightedUnionFind<T>` | $O(\alpha(N))$ | `WeightedUnionFind.hpp` |
| 静的配列の区間最小値・最大値・gcd (更新なし) | `SparseTable<S, op>` | 構築 $O(N \log N)$<br>クエリ $O(1)$ | `SparseTable.hpp` |
| 静的配列の区間積・区間和 (非可換・モノイド) | `DisjointSparseTable<S, op>` | 構築 $O(N \log N)$<br>クエリ $O(1)$ | `DisjointSparseTable.hpp` |
| グリッド・2次元平面の矩形領域クエリ | `SegTree2D<S, op, e>` | クエリ $O(\log H \log W)$ | `SegTree2D.hpp` |
| 動的2次元BIT・双対2次元BIT・領域加算和 (RAQ) | `BIT2D` / `DualBIT2D` / `RangeAddBIT2D` | クエリ $O(\log H \log W)$ | `BIT2D.hpp` |
| 座標が $10^9$ や $10^{18}$ と巨大なセグ木 | `DynamicSegTree<S, op, e>` | クエリ $O(\log C)$ | `DynamicSegTree.hpp` |
| 過去の状態へのクエリ・ロールバック・復元 | `PersistentSegTree<S, op, e>` | 点更新 $O(\log N)$<br>クエリ $O(\log N)$ | `PersistentSegTree.hpp` |
| ブロック単位の平方分割（ACL segtree 互換） | `SqrtDecomposition<S, op, e>` | クエリ $O(\sqrt{N})$ | `SqrtDecomposition.hpp` |
| 区間加算・区間変更・区間クエリ（遅延評価） | `LazySqrtDecomposition<...>` | クエリ $O(\sqrt{N})$ | `LazySqrtDecomposition.hpp` |
| $k$ 番目に小さい値 / 値 $x$ 未満の要素数 | `OrderStatisticSet<T>` (`OSS`) | $O(\log N)$ | `OrderStatisticSet.hpp` |
| 座標圧縮・添字変換・復元 | `CoordinateCompression<T>` | 構築 $O(N \log N)$<br>取得 $O(\log N)$ / $O(1)$ | `CoordinateCompression.hpp` |
| オフライン区間クエリ・伸縮更新 (Mo's algorithm) | `MosAlgorithm` (`Mo`) | $O(N \sqrt{Q})$ | `MosAlgorithm.hpp` |
| 尺取り法（単調性のある区間条件の極大区間列挙） | `two_pointers` | $O(N)$ | `TwoPointers.hpp` |
| マージテク・Small to Large・DSU on Tree (Sack) | `SmallToLargeDSU`, `TreeMerge`, `merge_small_to_large` | 全体 $O(N \log N)$ | `MergeTechnique.hpp` |
| 区間多重集合一致・区間順列判定・状態ハッシュ | `ZobristHash` / `DynamicZobristHash` | 構築 $O(N)$<br>クエリ $O(1)$ / $O(\log N)$ | `ZobristHash.hpp` |
| 区間の集合管理・マージ・被覆長・mex・区間色塗り | `IntervalSet` / `IntervalMap` | ならし $O(\log N)$ / クエリ $O(\log N)$ | `IntervalSet.hpp` |
| 3次元以上の多次元累積和・多次元いもす法 | `MultiDimensionalPrefixSum` / `MultiDimensionalImos` / `PrefixSum3D` | 構築 $O(D \cdot \prod N_k)$<br>クエリ $O(2^D)$ / $O(1)$ | `MultiDimensionalCumulativeSum.hpp` |
| 静的配列の区間範囲カウント・範囲総和・前後値・k番目 | `MergeSortTree<T, SumT>` | 構築 $O(N \log N)$<br>クエリ $O(\log^2 N)$ | `MergeSortTree.hpp` |
| 静的配列の区間 k番目・頻度・範囲和・下位/上位k和・XOR極値 | `WaveletMatrix<T, SumT>` / `BitWaveletMatrix<Int>` | 構築 $O(N \log M)$<br>クエリ $O(\log M)$ | `WaveletMatrix.hpp` |
| 傾きが単調な一次関数群 $ax+b$ の最小値・最大値 (CHT) | `MonotoneCHT<T, isMin>` | 追加 償却 $O(1)$<br>クエリ $O(\log N)$ / 償却 $O(1)$ | `CHT.hpp` |
| 傾き任意・クエリ任意の一次関数群 $ax+b$ の最小値・最大値 | `DynamicCHT<T, isMin>` | 追加・クエリ $O(\log N)$ | `CHT.hpp` |
| 巨大平面 $10^9 \times 10^9$ の点更新・矩形領域クエリ | `DynamicSegTree2D<S, op, e>` | クエリ $O(\log X \log Y)$ | `DynamicSegTree2D.hpp` |
| 巨大座標 $10^9$ での区間作用・区間集約・二分探索 | `LazyDynamicSegTree<...>` | クエリ $O(\log X)$ | `LazyDynamicSegTree.hpp` |
| 巨大平面での矩形作用・矩形集約 / 矩形加算和 | `LazyDynamicSegTree2D` / `LazyDynamicAddSum2D` | 矩形加算和 $O(\log X \log Y)$ | `LazyDynamicSegTree2D.hpp` |
| 過去バージョンの保持・分岐と区間作用・区間コピー | `LazyPersistentSegTree<...>` | 更新・取得・区間コピー $O(\log N)$ | `LazyPersistentSegTree.hpp` |
| 2D 過去バージョン保持・1点更新・矩形領域クエリ | `PersistentSegTree2D<S, op, e>` | 更新・取得 $O(\log X \log Y)$ | `PersistentSegTree2D.hpp` |
| 2D 過去バージョン保持・矩形作用・矩形加算和 | `LazyPersistentSegTree2D` / `LazyPersistentAddSum2D` | 矩形加算和 $O(\log X \log Y)$ | `LazyPersistentSegTree2D.hpp` |
| 区間 chmin / chmax / add / update と区間 min / max / sum | `SegTreeBeats` | ならし $O(\log N)$ 〜 $O(\log^2 N)$ | `SegTreeBeats.hpp` |
| 任意モノイド（非可換可）の区間クエリ $O(1)$ ＋ 1 点更新 $O(\sqrt{N})$ | `SqrtTree<S, op, e>` | 構築 $O(N \log \log N)$<br>取得 $O(1)$ / 更新 $O(\sqrt{N})$ | `SqrtTree.hpp` |
| 円環配列上の跨ぎ区間作用・区間取得・円環二分探索・$O(1)$ 回転シフト | `CircularLazySegTree<...>` | 回転 $O(1)$ / 更新・取得・二分探索 $O(\log N)$ | `CircularLazySegTree.hpp` |
| 文字列一致判定・点更新クエリ・回文判定 | `DoubleRollingHash` | ハッシュ取得 $O(1)$ / 更新 $O(\log N)$<br>LCP $O(\log N)$ | `DoubleRollingHash.hpp` |
| 文字列の任意位置挿入・削除・区間文字種数 | `DynamicStringTreap` | 各種操作 $O(\log N)$ | `DynamicStringTreap.hpp` |
| 複数文字列のプレフィックス検索・辞書 | `Trie` / `MapTrie<T>` | 挿入・検索 $O(|S|)$ | `Trie.hpp` |
| 文字列・配列の全中心の最長回文半径・任意区間回文判定・回文総数 | `Manacher` | 構築 $O(N)$<br>判定 $O(1)$ | `Manacher.hpp` |
| 異なる部分文字列数・出現回数・初回位置・LCS・辞書順 k 番目 | `SuffixAutomaton<SIGMA, BASE>` / `MapSuffixAutomaton<T>` | 構築 $O(N)$ / $O(N \log |\Sigma|)$<br>検索 $O(|P|)$ / $O(|P| \log |\Sigma|)$ | `SuffixAutomaton.hpp` |
| 単一始点・多始点・グリッド最短経路・経路復元 | `dijkstra`, `Dijkstra<T>`, `dijkstra_grid` | $O((V + E) \log V)$ | `Dijkstra.hpp` |
| 重み 0 / 1 のグラフ・グリッド最短経路 | `zero_one_bfs`, `ZeroOneBFS<T>`, `zero_one_bfs_grid` | $O(V + E)$ | `ZeroOneBFS.hpp` |
| 負辺・最長路・SPFA・最小平均閉路・Johnson APSP | `BellmanFord` | $O(VE)$ / $O(VE \log V)$ | `BellmanFord.hpp` |
| 差分制約系（牛ゲー）・構成解・生距離配列/パス取得 | `DifferenceConstraints` | 非負辺 $O((V+E)\log V)$<br>負辺 $O(VE)$ | `DifferenceConstraints.hpp` |
| 依存関係の順序付け・閉路検出・DAG判定 | `topological_sort` | $O(V + E)$ | `TopologicalSort.hpp` |
| 木のすべての頂点を根としたときの木DP | `Rerooting<...>` | $O(N)$ | `Rerooting.hpp` |
| 木の部分木クエリ・LCA・頂点間距離 | `EulerTour` | 構築 $O(N \log N)$<br>LCA $O(1)$ | `EulerTour.hpp` |
| 木の2点間LCA・重み付き距離・パスJump | `LowestCommonAncestor<T>` (`LCA`) | 構築 $O(N \log N)$<br>クエリ $O(\log N)$ | `LowestCommonAncestor.hpp` |
| 木の直径・両端点・パス復元・木の中心・最遠点距離 | `TreeDiameter<T>` | $O(N)$ | `TreeDiameter.hpp` |
| 木上のオフラインパスクエリ（頂点/辺の色の種類数・頻度等） | `TreeMo` | 構築 $O(N)$<br>クエリ処理 全体 $O(N\sqrt{Q})$ | `TreeMo.hpp` |
| 木パス・部分木クエリ（頂点/辺属性・非可換パス合成・LCA/LA/Jump） | `HLD` | 構築 $O(N)$<br>パス分解 $O(\log N)$ | `HLD.hpp` |
| Cartesian Tree（非再帰・極大区間 `[l, r)`） | `CartesianTree` (`cartesian_tree`, `cartesian_tree_max`) | $O(N)$ | `CartesianTree.hpp` |
| グリッド回転/反転/トリミング・耐衝突ハッシュ・`Top2`・整数安全演算・`rle`/`argsort`/`make_vec` 等 | `Util` (`rotate90`, `SplitMix64`, `Top2`, `floor_div`, ...) | $O(1)$〜$O(HW)$ | `Util.hpp` |
| Functional Graph のサイクル分解・到達距離・巨大 $k$ 回遷移・モノイド集約ジャンプ | `FunctionalGraph` / `MonoidFunctionalGraph` | 構築 $O(N)$ / $O(N \log K)$<br>遷移 $O(\log N)$ / $O(\log k)$ | `FunctionalGraph.hpp` |
| 高速素数判定 ($N \le 10^{18}$) | `miller_rabin(n)` | $O(k \log^3 n)$ | `NumberTheory.hpp` |
| 素数判定・素因数分解・線形篩・区間篩 | `Prime` / `PrimeSieve` | クエリ $O(\log X)$ / $O(N^{1/4})$ | `Prime.hpp` |
| osa_k法（最小素因数 SPF による高速素因数分解・約数列挙） | `OsakSieve` | 前計算 $O(N)$<br>クエリ $O(\log X)$ | `OsakSieve.hpp` |
| 高速素因数分解 ($N \le 10^{18}$) | `pollard_rho(n)` / `factorize(n)` | $O(N^{1/4})$ | `NumberTheory.hpp` |
| 拡張ユークリッド互除法・中国剰余定理 | `NumberTheory::extgcd`, `mod_inv`, `crt` | $O(\log(\min(a, b)))$ | `NumberTheory.hpp` |
| 順列・組合せ ($nPr, nCr, nHr$) の高速計算 | `BiCoef<mint>` | 前計算 $O(N)$<br>クエリ $O(1)$ | `BiCoef.hpp` |
| 一次不定方程式 $ax + by = c$ の整数解 | `NumberTheory::LinearDiophantine` | $O(\log(\min(a, b)))$ | `NumberTheory.hpp` |
| 遷移の高速化・グリッドパス数・最短路DP | `Matrix<T, Semiring>` | $O(K^3 \log N)$ | `Matrix.hpp` |
| 多項式積・逆元・$\log$/$\exp$/累乗・$\sqrt{}$・疎FPS・線形漸化式第 $K$ 項 | `FPS<mint>` | $O(N \log N)$ / 疎 $O(NK)$ / BM $O(d \log d \log K)$ | `FPS.hpp` |
| 凸数列の $(\min, +)$ 畳み込み（凸×凸 / 凸×任意 / 複数一括） | `MinPlusConvolution` (`MPC`) | $O(N + M)$ / 一括 $O((\sum \|a_i\|)\log K)$ | `MinPlusConvolution.hpp` |
| 写像12相（第二種・第一種スターリング数・ベル数・分割数・全射・重複組合せ） | `TwelvefoldWay<mint>` (`TW<mint>`) | 1点 $O(k)$ / 行・列・全列挙 $O(N \log N)$ / 表 $O(NK)$ | `TwelvefoldWay.hpp` |
| 幾何交差判定・凸包・点内外判定・円交差 | `Geometry` | 凸包 $O(N \log N)$ ほか | `Geometry.hpp` |
| 単峰性関数の極値探索（実数・整数） | `ternary_search_real` / `ternary_search_int` | 実数 $O(\text{iter})$ / 整数 $O(\log_{1.5} W)$ | `TernarySearch.hpp` |
| 単峰性関数の極値探索（評価回数削減・フィボナッチ探索） | `golden_section_search_real` / `golden_section_search_int` | 1回評価 / ステップ | `GoldenSectionSearch.hpp` |

---

## ライブラリ詳細リファレンス

### 1. データ構造 (Data Structures)

#### UnionFind
素集合データ構造（経路圧縮 + サイズマージ）。ACL `dsu` と同等の機能を提供します。
- **ファイル**: `mylib/UnionFind.hpp`
- **計算量**: ほぼ $O(1)$（ならしアッカーマンの逆関数 $O(\alpha(N))$）

```cpp
#include "mylib/UnionFind.hpp"

UnionFind uf(n);
uf.merge(u, v);      // u と v を結合 (新しく結合されたら true)
if (uf.same(u, v)) { /* 同一連結成分 */ }
int sz = uf.size(u); // u が属する成分の頂点数
vector<vector<int>> groups = uf.groups(); // 全連結成分のグループ一覧
```

<details>
<summary><b>ソースコードを展開 (UnionFind.hpp)</b></summary>

```cpp
#pragma once
#include <algorithm>
#include <numeric>
#include <vector>

// 素集合データ構造 (Union-Find / Disjoint Set Union)
struct UnionFind {
  std::vector<int> parent_or_size;

  UnionFind() : parent_or_size(0) {}
  UnionFind(int n) : parent_or_size(n, -1) {}

  int root(int x) {
    if (parent_or_size[x] < 0)
      return x;
    return parent_or_size[x] = root(parent_or_size[x]);
  }

  // x と y を結合する (併合されたら true, 既に同連結成分なら false)
  bool merge(int x, int y) {
    int rx = root(x), ry = root(y);
    if (rx == ry)
      return false;
    if (-parent_or_size[rx] < -parent_or_size[ry])
      std::swap(rx, ry);
    parent_or_size[rx] += parent_or_size[ry];
    parent_or_size[ry] = rx;
    return true;
  }

  // x と y が同じ連結成分に属するか判定
  bool same(int x, int y) { return root(x) == root(y); }

  // x が属する連結成分のサイズを取得
  int size(int x) { return -parent_or_size[root(x)]; }

  // 全連結成分のグループ一覧を取得 (ACL dsu::groups() 互換)
  std::vector<std::vector<int>> groups() {
    int n = parent_or_size.size();
    std::vector<std::vector<int>> result;
    std::vector<int> leader_buf(n);
    std::vector<int> group_size(n, 0);
    for (int i = 0; i < n; i++) {
      leader_buf[i] = root(i);
      group_size[leader_buf[i]]++;
    }
    std::vector<std::vector<int>> res(n);
    for (int i = 0; i < n; i++) {
      res[i].reserve(group_size[i]);
    }
    for (int i = 0; i < n; i++) {
      res[leader_buf[i]].push_back(i);
    }
    res.erase(
        std::remove_if(res.begin(), res.end(),
                       [&](const std::vector<int> &v) { return v.empty(); }),
        res.end());
    return res;
  }
};
```

</details>

---

#### WeightedUnionFind (重み付きUF)
ノード間のポテンシャル差（相対的な値の差 $V[y] - V[x] = w$）を同時に管理する Union-Find です。
- **ファイル**: `mylib/WeightedUnionFind.hpp`
- **計算量**: 各操作 $O(\alpha(N))$

```cpp
#include "mylib/WeightedUnionFind.hpp"

WeightedUnionFind<long long> wuf(n);
// pot(y) - pot(x) = w となるように併合 (矛盾があれば false を返す)
if (!wuf.merge(x, y, w)) {
    cout << "矛盾が発生しました" << endl;
}
if (wuf.same(x, y)) {
    long long diff = wuf.diff(x, y); // pot(y) - pot(x) を取得
}
```

<details>
<summary><b>ソースコードを展開 (WeightedUnionFind.hpp)</b></summary>

```cpp
#pragma once
#include <algorithm>
#include <cassert>
#include <iostream>
#include <numeric>
#include <utility>
#include <vector>

using namespace std;

// ポテンシャル付き Union-Find (Weighted Union-Find)
// 各頂点 x にポテンシャル V[x] を持たせ、辺 (x, y, w) で V[y] - V[x] = w の関係を管理する。
//
// Type: ポテンシャルの型 (通常 long long や int, double など)
template <typename Type = long long> struct WeightedUnionFind {
  int n;
  vector<int> parent_or_size;
  vector<Type> diff_weight; // 親ノードに対する相対ポテンシャル: V[x] - V[parent[x]]

  WeightedUnionFind() : n(0) {}
  explicit WeightedUnionFind(int n)
      : n(n), parent_or_size(n, -1), diff_weight(n, 0) {}

  // 代表元を返す (経路圧縮を行いながら親への重み差を累積更新)
  int root(int x) {
    assert(0 <= x && x < n);
    if (parent_or_size[x] < 0)
      return x;
    int r = root(parent_or_size[x]);
    diff_weight[x] += diff_weight[parent_or_size[x]];
    return parent_or_size[x] = r;
  }

  // 根からの相対ポテンシャル V[x] - V[root(x)] を取得
  Type weight(int x) {
    root(x);
    return diff_weight[x];
  }

  // x と y が同じ連結成分に属するか判定
  bool same(int x, int y) { return root(x) == root(y); }

  // V[y] - V[x] を取得 (同じ連結成分に属している必要がある)
  Type diff(int x, int y) {
    assert(same(x, y));
    return weight(y) - weight(x);
  }

  // V[y] - V[x] = w となるように x と y を結合する
  // 既に同じ連結成分に属している場合:
  // - 既存の diff(x, y) == w ならば true を返す (矛盾なし)
  // - 既存の diff(x, y) != w ならば false を返す (矛盾検出)
  // 新しく結合された場合は true を返す
  bool merge(int x, int y, Type w) {
    assert(0 <= x && x < n);
    assert(0 <= y && y < n);

    // root(x) と root(y) の差に換算:
    // w_root = V[root(y)] - V[root(x)] = weight(x) + w - weight(y)
    Type w_root = weight(x) + w - weight(y);
    int rx = root(x);
    int ry = root(y);

    if (rx == ry) {
      // 矛盾判定
      return diff(x, y) == w;
    }

    // サイズによる結合 (Union by size)
    if (-parent_or_size[rx] < -parent_or_size[ry]) {
      swap(rx, ry);
      w_root = -w_root;
    }

    parent_or_size[rx] += parent_or_size[ry];
    parent_or_size[ry] = rx;
    diff_weight[ry] = w_root;
    return true;
  }

  // x が属する連結成分のサイズ
  int size(int x) { return -parent_or_size[root(x)]; }

  // 全連結成分のグループ一覧
  vector<vector<int>> groups() {
    vector<int> leader_buf(n);
    vector<int> group_size(n, 0);
    for (int i = 0; i < n; i++) {
      leader_buf[i] = root(i);
      group_size[leader_buf[i]]++;
    }
    vector<vector<int>> res(n);
    for (int i = 0; i < n; i++) {
      res[i].reserve(group_size[i]);
    }
    for (int i = 0; i < n; i++) {
      res[leader_buf[i]].push_back(i);
    }
    res.erase(
        remove_if(res.begin(), res.end(),
                  [&](const vector<int> &v) { return v.empty(); }),
        res.end());
    return res;
  }
};
```

</details>

---

#### SparseTable
羃等性（$x \circ x = x$）を持つ半群に対する静的区間クエリを $O(1)$ で処理します。
- **ファイル**: `mylib/SparseTable.hpp`
- **適した演算**: 区間最小値 (`min`), 区間最大値 (`max`), 区間最大公約数 (`gcd`), 区間 bitwise AND/OR
- **計算量**: 構築 $O(N \log N)$、クエリ $O(1)$、空間 $O(N \log N)$

```cpp
#include "mylib/SparseTable.hpp"

int op_min(int a, int b) { return min(a, b); }

vector<int> a = {3, 1, 4, 1, 5, 9, 2, 6};
SparseTable<int, op_min> st(a);
int ans = st.query(2, 6); // 半開区間 [2, 6) の最小値 -> 1
```

<details>
<summary><b>ソースコードを展開 (SparseTable.hpp)</b></summary>

```cpp
#pragma once
#include <bits/stdc++.h>

using namespace std;

// 羃等性 (idempotent: op(x, x) = x) をもつ半群に対する区間クエリを O(1) で処理する
// テンプレート引数: 要素の型 S, 演算関数ポインタ op (例: min, max, gcd)
template <class S, S (*op)(S, S)> class SparseTable {
private:
  int n;
  vector<vector<S>> table;
  vector<int> log_table;

public:
  // デフォルトコンストラクタ
  SparseTable() : n(0) {}

  // コンストラクタ：vectorを渡して構築 O(N log N)
  SparseTable(const vector<S> &v) : n(v.size()) {
    build(v);
  }

  void build(const vector<S> &v) {
    n = v.size();
    if (n == 0) {
      table.clear();
      log_table.clear();
      return;
    }

    // ログテーブルの事前計算
    log_table.assign(n + 1, 0);
    for (int i = 2; i <= n; i++) {
      log_table[i] = log_table[i >> 1] + 1;
    }

    int max_log = log_table[n];
    table.assign(max_log + 1, vector<S>(n));

    // 初期状態（長さ1の区間）
    for (int i = 0; i < n; i++) {
      table[0][i] = v[i];
    }

    // テーブルの構築
    for (int k = 1; k <= max_log; k++) {
      for (int i = 0; i + (1 << k) <= n; i++) {
        table[k][i] = op(table[k - 1][i], table[k - 1][i + (1 << (k - 1))]);
      }
    }
  }

  // 区間 [l, r) のクエリを処理 O(1)
  S query(int l, int r) const {
    assert(0 <= l && l < r && r <= n);
    int k = log_table[r - l];
    return op(table[k][l], table[k][r - (1 << k)]);
  }
};
```

</details>

---

#### DisjointSparseTable
**羃等性を必要としない** 任意の結合則を満たす半群（加算、行列積、一次関数合成など）に対し、静的区間クエリを $O(1)$ で処理します。
- **ファイル**: `mylib/DisjointSparseTable.hpp`
- **計算量**: 構築 $O(N \log N)$、クエリ $O(1)$

```cpp
#include "mylib/DisjointSparseTable.hpp"

long long op_add(long long a, long long b) { return a + b; }

vector<long long> a = {1, 2, 3, 4, 5};
DisjointSparseTable<long long, op_add> dst(a);
long long sum = dst.query(1, 4); // [1, 4) の和 -> 2 + 3 + 4 = 9
```

<details>
<summary><b>ソースコードを展開 (DisjointSparseTable.hpp)</b></summary>

```cpp
#pragma once
#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

using namespace std;

// Disjoint Sparse Table
// 結合律のみを満たす任意の半群 (Semigroup) に対し、静的な区間積クエリを O(1) で処理するデータ構造。
// 通常の Sparse Table と異なり、羃等性 (op(x, x) == x) は不要です (行列積や非可換演算も可)。
//
// 構築: O(N log N)
// クエリ: O(1)
//
// S: 要素の型
// op: 2つの S を結合する二項演算
// e: 単位元を返す関数 (省略時は nullptr。空区間クエリ時に使用)
template <class S, S (*op)(S, S), S (*e)() = nullptr>
struct DisjointSparseTable {
  int n;
  vector<vector<S>> table;

  DisjointSparseTable() : n(0) {}

  explicit DisjointSparseTable(const vector<S> &v) : n(v.size()) {
    if (n == 0)
      return;

    int max_log = 1;
    while ((1 << max_log) <= n)
      max_log++;

    table.assign(max_log, vector<S>(n));
    table[0] = v;

    for (int i = 1; i < max_log; i++) {
      int shift = 1 << i;
      for (int m = shift; m < n; m += (shift << 1)) {
        // m を境界として左へ累積
        table[i][m - 1] = v[m - 1];
        for (int j = m - 2; j >= m - shift && j >= 0; j--) {
          table[i][j] = op(v[j], table[i][j + 1]);
        }
        // m を境界として右へ累積
        table[i][m] = v[m];
        int r_lim = min(n, m + shift);
        for (int j = m + 1; j < r_lim; j++) {
          table[i][j] = op(table[i][j - 1], v[j]);
        }
      }
    }
  }

  // 半開区間 [l, r) の総積を取得 (O(1))
  S prod(int l, int r) const {
    assert(0 <= l && l <= r && r <= n);
    if (l == r) {
      if constexpr (e != nullptr) {
        return e();
      } else {
        assert(false && "Empty query [l, r) with no identity element provided.");
      }
    }
    int r_idx = r - 1;
    if (l == r_idx) {
      return table[0][l];
    }
    // l と r_idx の最上位の異なるビット (MSB)
    int diff = l ^ r_idx;
    int p = 31 - __builtin_clz(diff);
    return op(table[p][l], table[p][r_idx]);
  }

  // 1点取得 (O(1))
  S get(int p) const {
    assert(0 <= p && p < n);
    return table[0][p];
  }

  S operator[](int p) const { return get(p); }
};
```

</details>

---

#### SegTree2D (2次元セグ木)
可換モノイドに対する 2次元グリッド・平面上の矩形領域クエリと 1点更新を処理します。
- **ファイル**: `mylib/SegTree2D.hpp`
- **注意**: 演算 `op` は可換（$op(a, b) = op(b, a)$）である必要があります。
- **計算量**: 構築 $O(HW)$、点更新 $O(\log H \log W)$、矩形クエリ $O(\log H \log W)$

```cpp
#include "mylib/SegTree2D.hpp"

long long op_add(long long a, long long b) { return a + b; }
long long e_zero() { return 0; }

SegTree2D<long long, op_add, e_zero> seg(H, W);
seg.set(r, c, val);                   // (r, c) に val をセット
seg.add(r, c, val);                   // (r, c) に val を加算
long long res = seg.query(h1, w1, h2, w2); // [h1, h2) x [w1, w2) の長方形区間積
```

<details>
<summary><b>ソースコードを展開 (SegTree2D.hpp)</b></summary>

```cpp
#pragma once
#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

using namespace std;

// 2次元セグメント木 (可換モノイドに対する 2D Segment Tree)
// 注意: 演算 op は可換 (op(a, b) == op(b, a)) である必要があります (例: min, max, +, gcd, XORなど)
// S: 要素の型
// op: 2つの S を結合する可換演算
// e: 単位元を返す関数
template <class S, S (*op)(S, S), S (*e)()> struct SegTree2D {
  int H, W;
  vector<S> dat;

  SegTree2D() : H(0), W(0) {}
  SegTree2D(int h, int w) : H(h), W(w) {
    if (H > 0 && W > 0) {
      dat.assign(4 * H * W, e());
    }
  }

  // 2次元配列 v から O(HW) で構築
  SegTree2D(const vector<vector<S>> &v) {
    build(v);
  }

  // 2次元配列 v から O(HW) で初期化
  void build(const vector<vector<S>> &v) {
    H = v.size();
    W = (H == 0 ? 0 : v[0].size());
    if (H == 0 || W == 0)
      return;
    dat.assign(4 * H * W, e());

    for (int r = 0; r < H; r++) {
      for (int c = 0; c < W; c++) {
        dat[id(r + H, c + W)] = v[r][c];
      }
    }
    for (int r = 0; r < H; r++) {
      for (int c = W - 1; c > 0; c--) {
        dat[id(r + H, c)] =
            op(dat[id(r + H, 2 * c)], dat[id(r + H, 2 * c + 1)]);
      }
    }
    for (int r = H - 1; r > 0; r--) {
      for (int c = 1; c < 2 * W; c++) {
        dat[id(r, c)] = op(dat[id(2 * r, c)], dat[id(2 * r + 1, c)]);
      }
    }
  }

  // (r, c) の要素を val に更新する (O(log H * log W))
  void set(int r, int c, S val) {
    assert(0 <= r && r < H && 0 <= c && c < W);
    int cr = r + H;
    int cc = c + W;
    dat[id(cr, cc)] = val;
    for (int i = cc >> 1; i > 0; i >>= 1) {
      dat[id(cr, i)] = op(dat[id(cr, 2 * i)], dat[id(cr, 2 * i + 1)]);
    }
    for (cr >>= 1; cr > 0; cr >>= 1) {
      dat[id(cr, cc)] = op(dat[id(2 * cr, cc)], dat[id(2 * cr + 1, cc)]);
      for (int i = cc >> 1; i > 0; i >>= 1) {
        dat[id(cr, i)] = op(dat[id(cr, 2 * i)], dat[id(cr, 2 * i + 1)]);
      }
    }
  }

  // (r, c) の要素を取得する (O(1))
  S get(int r, int c) const {
    assert(0 <= r && r < H && 0 <= c && c < W);
    return dat[id(r + H, c + W)];
  }

  // 矩形区間 [r1, r2) × [c1, c2) の演算結果を取得する (O(log H * log W))
  S prod(int r1, int c1, int r2, int c2) const {
    assert(0 <= r1 && r1 <= r2 && r2 <= H);
    assert(0 <= c1 && c1 <= c2 && c2 <= W);
    if (r1 == r2 || c1 == c2)
      return e();
    S res = e();
    for (r1 += H, r2 += H; r1 < r2; r1 >>= 1, r2 >>= 1) {
      if (r1 & 1)
        res = op(res, prod_col(r1++, c1, c2));
      if (r2 & 1)
        res = op(res, prod_col(--r2, c1, c2));
    }
    return res;
  }

private:
  inline int id(int r, int c) const { return r * 2 * W + c; }

  S prod_col(int r, int c1, int c2) const {
    S res = e();
    for (c1 += W, c2 += W; c1 < c2; c1 >>= 1, c2 >>= 1) {
      if (c1 & 1)
        res = op(res, dat[id(r, c1++)]);
      if (c2 & 1)
        res = op(res, dat[id(r, --c2)]);
    }
    return res;
  }
};
```

</details>

#### BIT2D (動的2次元BIT・双対BIT・領域加算和)
2次元グリッド $H \times W$ に対し、オンライン（動的）に更新クエリと区間和クエリを $O(\log H \log W)$ で高速処理するデータ構造です。
「点加算・矩形和」の通常版、いもす法の動的版にあたる「矩形加算・一点取得」の双対版、そして「矩形加算・矩形和取得（RAQ）」の完全対応版の3クラスを提供します。

- **ファイル**: `mylib/BIT2D.hpp`
- **提供クラス**:
  - `BIT2D<T>`: 点加算 `add(r, c, v)`・矩形和取得 `sum(r1, c1, r2, c2)`
  - `DualBIT2D<T>`: 矩形加算 `add(r1, c1, r2, c2, v)`・1点取得 `get(r, c)`
  - `RangeAddBIT2D<T>`: 矩形加算 `add(r1, c1, r2, c2, v)`・矩形和取得 `sum(r1, c1, r2, c2)`（RAQ）
- **計算量**:
  - 各種クエリ: $O(\log H \log W)$
  - 空間計算量: $O(HW)$

```cpp
#include "mylib/BIT2D.hpp"

// 1. 通常の 2D BIT (点加算・矩形和取得)
BIT2D<long long> bit(5, 6);
bit.add(1, 2, 10);
bit.add(3, 4, 20);
assert(bit.sum(0, 0, 5, 6) == 30);
assert(bit.sum(1, 2, 2, 3) == 10);

// 2. 双対 2D BIT (矩形加算・一点取得)
DualBIT2D<long long> dbit(5, 6);
dbit.add(1, 1, 4, 5, 7); // [1, 4) x [1, 5) に +7
assert(dbit.get(1, 1) == 7);
assert(dbit.get(0, 0) == 0);

// 3. 領域加算・領域和取得 (Range Add Range Sum Query)
RangeAddBIT2D<long long> raq(6, 6);
raq.add(1, 1, 4, 4, 5); // 3x3 領域に +5
assert(raq.sum(1, 1, 4, 4) == 45); // 9マス * 5 = 45
assert(raq.get(1, 1) == 5);
```

<details>
<summary><b>ソースコードを展開 (BIT2D.hpp)</b></summary>

```cpp
#pragma once
#include <cassert>
#include <iostream>
#include <vector>

using namespace std;

// ============================================================================
// 動的2次元 BIT (2D Binary Indexed Tree / Fenwick Tree)
// ============================================================================
// 【概要】
// 2次元グリッド H x W に対し、オンライン（動的）に更新クエリと区間和クエリを
// 高速に処理するデータ構造です。
//
// 【提供クラス】
// 1. BIT2D<T>:
//    - 点加算 add(r, c, val) (O(log H log W))
//    - 矩形和 sum(r1, c1, r2, c2) (O(log H log W))
//    - プレフィックス和 prefix_sum(r, c) (O(log H log W))
//    - 1点取得 get(r, c) (O(log H log W))
//
// 2. DualBIT2D<T>: (双対2次元 BIT)
//    - 矩形加算 add(r1, c1, r2, c2, val) (O(log H log W))
//    - 1点取得 get(r, c) (O(log H log W))
//
// 3. RangeAddBIT2D<T>: (領域加算・領域和取得 RAQ - 4本の BIT を使用)
//    - 矩形加算 add(r1, c1, r2, c2, val) (O(log H log W))
//    - 矩形和 sum(r1, c1, r2, c2) (O(log H log W))
//
// ※すべての区間は 0-indexed 半開区間 [r1, r2) x [c1, c2) です。
// ============================================================================

// ----------------------------------------------------------------------------
// 1. BIT2D (点加算・矩形和取得)
// ----------------------------------------------------------------------------
template <typename T = long long>
class BIT2D {
private:
  int H = 0, W = 0;
  std::vector<T> tree;

  inline int id(int r, int c) const {
    return r * (W + 1) + c;
  }

public:
  BIT2D() {}
  BIT2D(int h, int w) : H(h), W(w), tree((h + 1) * (w + 1), T(0)) {}

  // 点 (r, c) に val を加算 (O(log H log W))
  void add(int r, int c, T val) {
    assert(0 <= r && r < H && 0 <= c && c < W);
    for (int i = r + 1; i <= H; i += i & -i) {
      for (int j = c + 1; j <= W; j += j & -j) {
        tree[id(i, j)] += val;
      }
    }
  }

  // 半開区間 [0, r) x [0, c) のプレフィックス総和 (O(log H log W))
  T prefix_sum(int r, int c) const {
    r = std::max(0, std::min(r, H));
    c = std::max(0, std::min(c, W));
    T res = 0;
    for (int i = r; i > 0; i -= i & -i) {
      for (int j = c; j > 0; j -= j & -j) {
        res += tree[id(i, j)];
      }
    }
    return res;
  }

  // 矩形区間 [r1, r2) x [c1, c2) の総和 (O(log H log W))
  T sum(int r1, int c1, int r2, int c2) const {
    if (r1 >= r2 || c1 >= c2) return T(0);
    assert(0 <= r1 && r2 <= H && 0 <= c1 && c2 <= W);
    return prefix_sum(r2, c2) - prefix_sum(r1, c2) - prefix_sum(r2, c1) + prefix_sum(r1, c1);
  }

  // 点 (r, c) の現在の値を取得 (O(log H log W))
  T get(int r, int c) const {
    return sum(r, c, r + 1, c + 1);
  }

  int height() const { return H; }
  int width() const { return W; }
};

// ----------------------------------------------------------------------------
// 2. DualBIT2D (矩形加算・一点取得 / 双対 2D BIT)
// ----------------------------------------------------------------------------
template <typename T = long long>
class DualBIT2D {
private:
  int H = 0, W = 0;
  BIT2D<T> bit;

public:
  DualBIT2D() {}
  DualBIT2D(int h, int w) : H(h), W(w), bit(h + 1, w + 1) {}

  // 矩形区間 [r1, r2) x [c1, c2) に val を加算 (O(log H log W))
  void add(int r1, int c1, int r2, int c2, T val) {
    if (r1 >= r2 || c1 >= c2) return;
    assert(0 <= r1 && r2 <= H && 0 <= c1 && c2 <= W);
    bit.add(r1, c1, val);
    bit.add(r1, c2, -val);
    bit.add(r2, c1, -val);
    bit.add(r2, c2, val);
  }

  // 点 (r, c) の現在の値を取得 (O(log H log W))
  T get(int r, int c) const {
    assert(0 <= r && r < H && 0 <= c && c < W);
    return bit.prefix_sum(r + 1, c + 1);
  }

  int height() const { return H; }
  int width() const { return W; }
};

// ----------------------------------------------------------------------------
// 3. RangeAddBIT2D (矩形加算・矩形和取得 RAQ / 4本の BIT を使用)
// ----------------------------------------------------------------------------
template <typename T = long long>
class RangeAddBIT2D {
private:
  int H = 0, W = 0;
  BIT2D<T> bit_xy, bit_x, bit_y, bit_0;

  void add_point(int r, int c, T val) {
    bit_xy.add(r, c, val);
    bit_x.add(r, c, -val * c);
    bit_y.add(r, c, -val * r);
    bit_0.add(r, c, val * r * c);
  }

public:
  RangeAddBIT2D() {}
  RangeAddBIT2D(int h, int w)
      : H(h), W(w),
        bit_xy(h + 1, w + 1), bit_x(h + 1, w + 1),
        bit_y(h + 1, w + 1), bit_0(h + 1, w + 1) {}

  // 矩形区間 [r1, r2) x [c1, c2) に val を一括加算 (O(log H log W))
  void add(int r1, int c1, int r2, int c2, T val) {
    if (r1 >= r2 || c1 >= c2) return;
    assert(0 <= r1 && r2 <= H && 0 <= c1 && c2 <= W);
    add_point(r1, c1, val);
    add_point(r1, c2, -val);
    add_point(r2, c1, -val);
    add_point(r2, c2, val);
  }

  // 半開区間 [0, r) x [0, c) のプレフィックス総和 (O(log H log W))
  T prefix_sum(int r, int c) const {
    r = std::max(0, std::min(r, H));
    c = std::max(0, std::min(c, W));
    return bit_xy.prefix_sum(r, c) * r * c +
           bit_x.prefix_sum(r, c) * r +
           bit_y.prefix_sum(r, c) * c +
           bit_0.prefix_sum(r, c);
  }

  // 矩形区間 [r1, r2) x [c1, c2) の総和 (O(log H log W))
  T sum(int r1, int c1, int r2, int c2) const {
    if (r1 >= r2 || c1 >= c2) return T(0);
    assert(0 <= r1 && r2 <= H && 0 <= c1 && c2 <= W);
    return prefix_sum(r2, c2) - prefix_sum(r1, c2) - prefix_sum(r2, c1) + prefix_sum(r1, c1);
  }

  // 点 (r, c) の現在の値を取得 (O(log H log W))
  T get(int r, int c) const {
    return sum(r, c, r + 1, c + 1);
  }

  int height() const { return H; }
  int width() const { return W; }
};

template <typename T = long long>
using FenwickTree2D = BIT2D<T>;

```

</details>

---

#### DynamicSegTree (動的セグ木)
インデックスが $0 \le p < 10^{18}$ などの巨大な範囲に及ぶ場合、アクセスされたノードのみを動的に生成するセグメント木です。
- **ファイル**: `mylib/DynamicSegTree.hpp`
- **計算量**: 1点更新 $O(\log C)$、区間積取得 $O(\log C)$、二分探索 $O(\log C)$（$C$ は座標範囲）

```cpp
#include "mylib/DynamicSegTree.hpp"

long long op_max(long long a, long long b) { return max(a, b); }
long long e_neg() { return -2e18; }

DynamicSegTree<long long, op_max, e_neg> seg(1000000000000000000LL); // 10^18
seg.set(1234567890123LL, 100);
long long ans = seg.prod(0, 2000000000000LL);
```

<details>
<summary><b>ソースコードを展開 (DynamicSegTree.hpp)</b></summary>

```cpp
#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>

using namespace std;

// 動的セグメント木 (Dynamic Segment Tree / Sparse Segment Tree)
// 座標が 0 <= p < MAX_COORD (例: 10^9 や 10^18) のような巨大な範囲で、
// オンデマンドにノードを生成しながら点更新・区間積・二分探索を O(log(MAX)) で処理する。
//
// S: 要素の型
// op: 2つの S を結合する演算
// e: 単位元を返す関数
template <class S, S (*op)(S, S), S (*e)()> struct DynamicSegTree {
  using Index = long long;

  struct Node {
    S val;
    int left, right; // 子ノードのインデックス (-1 は未生成)
    Node(S val) : val(val), left(-1), right(-1) {}
  };

  Index L, R; // カバーする座標範囲 [L, R)
  vector<Node> pool;
  int root;

  // デフォルトコンストラクタ: 範囲 [0, max_range)
  // max_range のデフォルトは 1LL << 30 (約 1.07 * 10^9)
  DynamicSegTree(Index max_range = (1LL << 30))
      : DynamicSegTree(0, max_range) {}

  DynamicSegTree(Index l, Index r) : L(l), R(r) { clear(); }

  void clear() {
    pool.clear();
    root = new_node();
  }

  // p 番目の要素を x に更新 (O(log(MAX)))
  void set(Index p, S x) {
    assert(L <= p && p < R);
    set(root, L, R, p, x);
  }

  // p 番目の要素に x を作用: A[p] = op(A[p], x) (O(log(MAX)))
  void apply(Index p, S x) {
    assert(L <= p && p < R);
    apply(root, L, R, p, x);
  }

  // p 番目の要素を取得 (O(log(MAX)))
  S get(Index p) const {
    assert(L <= p && p < R);
    return get(root, L, R, p);
  }

  // 半開区間 [l, r) の総積を取得 (l >= r の場合は e()) (O(log(MAX)))
  S prod(Index l, Index r) const {
    if (l >= r)
      return e();
    assert(L <= l && r <= R);
    return prod(root, L, R, l, r);
  }

  // 全区間 [L, R) の総積を取得 (O(1))
  S all_prod() const { return pool[root].val; }

  // 二分探索: f(prod(l, r)) = true となる最大の r を求める (O(log(MAX)))
  template <class F> Index max_right(Index l, F f) const {
    assert(L <= l && l <= R);
    assert(f(e()));
    if (l == R)
      return R;
    S current = e();
    return max_right(root, L, R, l, f, current);
  }

  // 二分探索: f(prod(l, r)) = true となる最小の l を求める (O(log(MAX)))
  template <class F> Index min_left(Index r, F f) const {
    assert(L <= r && r <= R);
    assert(f(e()));
    if (r == L)
      return L;
    S current = e();
    return min_left(root, L, R, r, f, current);
  }

  // 生成されたノード数を取得
  int size() const { return pool.size(); }

private:
  int new_node() {
    pool.emplace_back(e());
    return (int)pool.size() - 1;
  }

  void set(int u, Index l, Index r, Index p, S x) {
    if (r - l == 1) {
      pool[u].val = x;
      return;
    }
    Index m = l + ((r - l) >> 1);
    if (p < m) {
      if (pool[u].left == -1) {
        int nxt = new_node();
        pool[u].left = nxt;
      }
      set(pool[u].left, l, m, p, x);
    } else {
      if (pool[u].right == -1) {
        int nxt = new_node();
        pool[u].right = nxt;
      }
      set(pool[u].right, m, r, p, x);
    }
    update(u);
  }

  void apply(int u, Index l, Index r, Index p, S x) {
    if (r - l == 1) {
      pool[u].val = op(pool[u].val, x);
      return;
    }
    Index m = l + ((r - l) >> 1);
    if (p < m) {
      if (pool[u].left == -1) {
        int nxt = new_node();
        pool[u].left = nxt;
      }
      apply(pool[u].left, l, m, p, x);
    } else {
      if (pool[u].right == -1) {
        int nxt = new_node();
        pool[u].right = nxt;
      }
      apply(pool[u].right, m, r, p, x);
    }
    update(u);
  }

  S get(int u, Index l, Index r, Index p) const {
    if (u == -1)
      return e();
    if (r - l == 1)
      return pool[u].val;
    Index m = l + ((r - l) >> 1);
    if (p < m)
      return get(pool[u].left, l, m, p);
    else
      return get(pool[u].right, m, r, p);
  }

  S prod(int u, Index l, Index r, Index ql, Index qr) const {
    if (u == -1 || qr <= l || r <= ql)
      return e();
    if (ql <= l && r <= qr)
      return pool[u].val;
    Index m = l + ((r - l) >> 1);
    return op(prod(pool[u].left, l, m, ql, qr),
              prod(pool[u].right, m, r, ql, qr));
  }

  void update(int u) {
    S lv = (pool[u].left == -1 ? e() : pool[pool[u].left].val);
    S rv = (pool[u].right == -1 ? e() : pool[pool[u].right].val);
    pool[u].val = op(lv, rv);
  }

  template <class F>
  Index max_right(int u, Index l, Index r, Index ql, F f, S &current) const {
    if (u == -1) {
      // 未生成区間はすべて e() なので current は変化しない
      return min(r, R);
    }
    if (r <= ql)
      return r;
    if (ql <= l) {
      S nxt = op(current, pool[u].val);
      if (f(nxt)) {
        current = nxt;
        return r;
      }
      if (r - l == 1)
        return l;
    }
    Index m = l + ((r - l) >> 1);
    Index res = max_right(pool[u].left, l, m, ql, f, current);
    if (res < m)
      return res;
    return max_right(pool[u].right, m, r, ql, f, current);
  }

  template <class F>
  Index min_left(int u, Index l, Index r, Index qr, F f, S &current) const {
    if (u == -1) {
      return max(l, L);
    }
    if (qr <= l)
      return l;
    if (r <= qr) {
      S nxt = op(pool[u].val, current);
      if (f(nxt)) {
        current = nxt;
        return l;
      }
      if (r - l == 1)
        return r;
    }
    Index m = l + ((r - l) >> 1);
    Index res = min_left(pool[u].right, m, r, qr, f, current);
    if (res > m)
      return res;
    return min_left(pool[u].left, l, m, qr, f, current);
  }
};
```

</details>

---

#### PersistentSegTree (永続セグ木)
更新を行うたびに新しい根ノードを生成し、過去のすべてのバージョンに対するクエリ・二分探索を保持する完全永続セグメント木です。
- **ファイル**: `mylib/PersistentSegTree.hpp`
- **典型用途**: 区間内に特定範囲 $[L, R]$ の値が何個あるか、区間 $k$ 番目の値、バージョン履歴分岐
- **計算量**: 1点更新 $O(\log N)$（ノード生成 $O(\log N)$ 個）、区間積 $O(\log N)$

```cpp
#include "mylib/PersistentSegTree.hpp"

long long op_add(long long a, long long b) { return a + b; }
long long e_zero() { return 0; }

PersistentSegTree<long long, op_add, e_zero> seg(N);
int v0 = seg.build(initial_vector); // 初期バージョン
int v1 = seg.set(v0, index, val);   // v0 を元に index を更新したバージョン v1 を生成
long long res_v0 = seg.prod(v0, l, r);
long long res_v1 = seg.prod(v1, l, r);
```

<details>
<summary><b>ソースコードを展開 (PersistentSegTree.hpp)</b></summary>

```cpp
#pragma once
#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

using namespace std;

// 完全永続セグメント木 (Fully Persistent Segment Tree)
// 各更新で新しい根ノードのインデックス (version) を返し、過去のあらゆるバージョンに対する
// 点更新・区間取得・k番目の値・二分探索を O(log N) で行える。
//
// S: 要素の型
// op: 2つの S を結合する演算
// e: 単位元を返す関数
template <class S, S (*op)(S, S), S (*e)()> struct PersistentSegTree {
  struct Node {
    S val;
    int left = -1, right = -1;
    Node(S val) : val(val), left(-1), right(-1) {}
    Node(S val, int l, int r) : val(val), left(l), right(r) {}
  };

  int n;
  vector<Node> pool;

  PersistentSegTree() : n(0) {}
  PersistentSegTree(int n) : n(n) {}

  // 初期配列 v から初期バージョン (根ノードID) を O(N) で構築
  int build(const vector<S> &v) {
    n = v.size();
    if (n == 0)
      return -1;
    return build_rec(0, n, v);
  }

  // 空 (すべて e()) の初期バージョン (根ノードID) を作成
  int build_empty(int size) {
    n = size;
    if (n == 0)
      return -1;
    return build_empty_rec(0, n);
  }

  // version root の状態をベースに A[p] = x とした新しいバージョンの根IDを返す (O(log N))
  int set(int root, int p, S x) {
    assert(0 <= p && p < n);
    return set_rec(root, 0, n, p, x);
  }

  // version root の状態をベースに A[p] = op(A[p], x) とした新しいバージョンの根IDを返す (O(log N))
  int apply(int root, int p, S x) {
    assert(0 <= p && p < n);
    return apply_rec(root, 0, n, p, x);
  }

  // version root における A[p] を取得 (O(log N))
  S get(int root, int p) const {
    assert(0 <= p && p < n);
    return get_rec(root, 0, n, p);
  }

  // version root における区間 [l, r) の総積を取得 (O(log N))
  S prod(int root, int l, int r) const {
    if (l >= r)
      return e();
    assert(0 <= l && r <= n);
    return prod_rec(root, 0, n, l, r);
  }

  // version root の全区間の総積
  S all_prod(int root) const {
    if (root == -1)
      return e();
    return pool[root].val;
  }

  // 【頻出典型】区間 k 番目の値 (k-th element)
  // 永続カウントセグ木において、root_r - root_l の差分を取り、
  // 区間 [0, n) の中で k 番目 (0-indexed: 0 <= k < total_count) のインデックスを O(log N) で見つける
  // ※ S が数値カウント型 (加算が op) であることを前提とします
  int kth_element(int root_l, int root_r, S k) const {
    assert(k >= 0);
    return kth_element_rec(root_l, root_r, 0, n, k);
  }

  // 二分探索: f(prod(l, r)) = true となる最大の r を求める (O(log N))
  template <class F> int max_right(int root, int l, F f) const {
    assert(0 <= l && l <= n);
    assert(f(e()));
    if (l == n)
      return n;
    S current = e();
    return max_right_rec(root, 0, n, l, f, current);
  }

  // 二分探索: f(prod(l, r)) = true となる最小の l を求める (O(log N))
  template <class F> int min_left(int root, int r, F f) const {
    assert(0 <= r && r <= n);
    assert(f(e()));
    if (r == 0)
      return 0;
    S current = e();
    return min_left_rec(root, 0, n, r, f, current);
  }

  // 生成された全ノード数を取得
  int node_count() const { return pool.size(); }

private:
  int new_node(S val, int l = -1, int r = -1) {
    pool.emplace_back(val, l, r);
    return (int)pool.size() - 1;
  }

  int build_rec(int l, int r, const vector<S> &v) {
    if (r - l == 1) {
      return new_node(v[l]);
    }
    int m = (l + r) / 2;
    int lc = build_rec(l, m, v);
    int rc = build_rec(m, r, v);
    return new_node(op(pool[lc].val, pool[rc].val), lc, rc);
  }

  int build_empty_rec(int l, int r) {
    if (r - l == 1) {
      return new_node(e());
    }
    int m = (l + r) / 2;
    int lc = build_empty_rec(l, m);
    int rc = build_empty_rec(m, r);
    return new_node(e(), lc, rc);
  }

  int set_rec(int u, int l, int r, int p, S x) {
    if (r - l == 1) {
      return new_node(x);
    }
    int m = (l + r) / 2;
    int lc = (u == -1 ? -1 : pool[u].left);
    int rc = (u == -1 ? -1 : pool[u].right);
    if (p < m) {
      lc = set_rec(lc, l, m, p, x);
    } else {
      rc = set_rec(rc, m, r, p, x);
    }
    S lv = (lc == -1 ? e() : pool[lc].val);
    S rv = (rc == -1 ? e() : pool[rc].val);
    return new_node(op(lv, rv), lc, rc);
  }

  int apply_rec(int u, int l, int r, int p, S x) {
    if (r - l == 1) {
      S cur = (u == -1 ? e() : pool[u].val);
      return new_node(op(cur, x));
    }
    int m = (l + r) / 2;
    int lc = (u == -1 ? -1 : pool[u].left);
    int rc = (u == -1 ? -1 : pool[u].right);
    if (p < m) {
      lc = apply_rec(lc, l, m, p, x);
    } else {
      rc = apply_rec(rc, m, r, p, x);
    }
    S lv = (lc == -1 ? e() : pool[lc].val);
    S rv = (rc == -1 ? e() : pool[rc].val);
    return new_node(op(lv, rv), lc, rc);
  }

  S get_rec(int u, int l, int r, int p) const {
    if (u == -1)
      return e();
    if (r - l == 1)
      return pool[u].val;
    int m = (l + r) / 2;
    if (p < m)
      return get_rec(pool[u].left, l, m, p);
    else
      return get_rec(pool[u].right, m, r, p);
  }

  S prod_rec(int u, int l, int r, int ql, int qr) const {
    if (u == -1 || qr <= l || r <= ql)
      return e();
    if (ql <= l && r <= qr)
      return pool[u].val;
    int m = (l + r) / 2;
    return op(prod_rec(pool[u].left, l, m, ql, qr),
              prod_rec(pool[u].right, m, r, ql, qr));
  }

  int kth_element_rec(int ul, int ur, int l, int r, S k) const {
    if (r - l == 1)
      return l;
    int m = (l + r) / 2;
    int l_left = (ul == -1 ? -1 : pool[ul].left);
    int r_left = (ur == -1 ? -1 : pool[ur].left);
    S cnt_l = (l_left == -1 ? e() : pool[l_left].val);
    S cnt_r = (r_left == -1 ? e() : pool[r_left].val);
    S left_count = cnt_r - cnt_l; // [l, m) の区間内の出現頻度
    if (k < left_count) {
      return kth_element_rec(l_left, r_left, l, m, k);
    } else {
      int l_right = (ul == -1 ? -1 : pool[ul].right);
      int r_right = (ur == -1 ? -1 : pool[ur].right);
      return kth_element_rec(l_right, r_right, m, r, k - left_count);
    }
  }

  template <class F>
  int max_right_rec(int u, int l, int r, int ql, F f, S &current) const {
    if (u == -1)
      return min(r, n);
    if (r <= ql)
      return r;
    if (ql <= l) {
      S nxt = op(current, pool[u].val);
      if (f(nxt)) {
        current = nxt;
        return r;
      }
      if (r - l == 1)
        return l;
    }
    int m = (l + r) / 2;
    int res = max_right_rec(pool[u].left, l, m, ql, f, current);
    if (res < m)
      return res;
    return max_right_rec(pool[u].right, m, r, ql, f, current);
  }

  template <class F>
  int min_left_rec(int u, int l, int r, int qr, F f, S &current) const {
    if (u == -1)
      return max(l, 0);
    if (qr <= l)
      return l;
    if (r <= qr) {
      S nxt = op(pool[u].val, current);
      if (f(nxt)) {
        current = nxt;
        return l;
      }
      if (r - l == 1)
        return r;
    }
    int m = (l + r) / 2;
    int res = min_left_rec(pool[u].right, m, r, qr, f, current);
    if (res > m)
      return res;
    return min_left_rec(pool[u].left, l, m, qr, f, current);
  }
};
```

</details>

---

#### SqrtDecomposition (平方分割)
ACL `segtree` と同一のインターフェースを持つ平方分割ライブラリです。
- **ファイル**: `mylib/SqrtDecomposition.hpp`
- **計算量**: 構築 $O(N)$、1点更新 $O(1)$、区間取得 $O(\sqrt{N})$、二分探索 (`max_right`, `min_left`) $O(\sqrt{N})$

```cpp
#include "mylib/SqrtDecomposition.hpp"

long long op_min(long long a, long long b) { return min(a, b); }
long long e_min() { return 2e18; }

SqrtDecomposition<long long, op_min, e_min> sq(a);
sq.set(i, val);
long long ans = sq.prod(l, r);
int idx = sq.max_right(l, [](long long v) { return v >= 10; });
```

<details>
<summary><b>ソースコードを展開 (SqrtDecomposition.hpp)</b></summary>

```cpp
#pragma once
#include <algorithm>
#include <cassert>
#include <cmath>
#include <iostream>
#include <vector>

using namespace std;

// 平方分割 (Sqrt Decomposition) - ACL segtree 完全互換
// S: 要素の型
// op: 2つの S を結合する演算
// e: 単位元を返す関数
template <class S, S (*op)(S, S), S (*e)()> struct SqrtDecomposition {
  int n;
  int block_size;
  int num_blocks;
  vector<S> data;
  vector<S> block;

  SqrtDecomposition() : SqrtDecomposition(0) {}
  explicit SqrtDecomposition(int n, int b_size = 0)
      : SqrtDecomposition(vector<S>(n, e()), b_size) {}

  explicit SqrtDecomposition(const vector<S> &v, int b_size = 0) : n(v.size()) {
    if (b_size <= 0) {
      block_size = max(1, (int)sqrt(n));
    } else {
      block_size = b_size;
    }
    num_blocks = (n + block_size - 1) / block_size;
    data = v;
    block.assign(num_blocks, e());
    for (int k = 0; k < num_blocks; k++) {
      update_block(k);
    }
  }

  // p 番目の要素を x に更新 (O(B) = O(√N))
  void set(int p, S x) {
    assert(0 <= p && p < n);
    data[p] = x;
    update_block(p / block_size);
  }

  // p 番目の要素を取得 (O(1))
  S get(int p) const {
    assert(0 <= p && p < n);
    return data[p];
  }

  // 半開区間 [l, r) の総積を取得 (O(√N))
  S prod(int l, int r) const {
    assert(0 <= l && l <= r && r <= n);
    if (l == r)
      return e();

    int kl = l / block_size;
    int kr = (r - 1) / block_size;

    if (kl == kr) {
      S res = e();
      for (int i = l; i < r; i++) {
        res = op(res, data[i]);
      }
      return res;
    }

    S res = e();
    // 左端の半端部分
    int l_end = (kl + 1) * block_size;
    for (int i = l; i < l_end; i++) {
      res = op(res, data[i]);
    }
    // 中間の完全ブロック
    for (int k = kl + 1; k < kr; k++) {
      res = op(res, block[k]);
    }
    // 右端の半端部分
    int r_start = kr * block_size;
    for (int i = r_start; i < r; i++) {
      res = op(res, data[i]);
    }
    return res;
  }

  // 全区間 [0, n) の総積を取得 (O(√N))
  S all_prod() const {
    S res = e();
    for (int k = 0; k < num_blocks; k++) {
      res = op(res, block[k]);
    }
    return res;
  }

  // 二分探索: f(prod(l, r)) = true となる最大の r を求める (O(√N))
  template <class F> int max_right(int l, F f) const {
    assert(0 <= l && l <= n);
    assert(f(e()));
    if (l == n)
      return n;

    S current = e();
    int k = l / block_size;

    // 左端の半端部分
    int block_end = min(n, (k + 1) * block_size);
    for (int i = l; i < block_end; i++) {
      S nxt = op(current, data[i]);
      if (!f(nxt))
        return i;
      current = nxt;
    }
    k++;

    // 中間のブロック
    while (k < num_blocks) {
      S nxt = op(current, block[k]);
      if (!f(nxt)) {
        // このブロック内で探索
        int start = k * block_size;
        int end = min(n, (k + 1) * block_size);
        for (int i = start; i < end; i++) {
          S nxt_elem = op(current, data[i]);
          if (!f(nxt_elem))
            return i;
          current = nxt_elem;
        }
      }
      current = nxt;
      k++;
    }
    return n;
  }

  // 二分探索: f(prod(l, r)) = true となる最小の l を求める (O(√N))
  template <class F> int min_left(int r, F f) const {
    assert(0 <= r && r <= n);
    assert(f(e()));
    if (r == 0)
      return 0;

    S current = e();
    int k = (r - 1) / block_size;

    // 右端の半端部分
    int block_start = k * block_size;
    for (int i = r - 1; i >= block_start; i--) {
      S nxt = op(data[i], current);
      if (!f(nxt))
        return i + 1;
      current = nxt;
    }
    k--;

    // 中間のブロック
    while (k >= 0) {
      S nxt = op(block[k], current);
      if (!f(nxt)) {
        // このブロック内で探索
        int start = k * block_size;
        int end = min(n, (k + 1) * block_size);
        for (int i = end - 1; i >= start; i--) {
          S nxt_elem = op(data[i], current);
          if (!f(nxt_elem))
            return i + 1;
          current = nxt_elem;
        }
      }
      current = nxt;
      k--;
    }
    return 0;
  }

private:
  void update_block(int k) {
    int start = k * block_size;
    int end = min(n, (k + 1) * block_size);
    S res = e();
    for (int i = start; i < end; i++) {
      res = op(res, data[i]);
    }
    block[k] = res;
  }
};
```

</details>

---

#### LazySqrtDecomposition (遅延平方分割)
ACL `lazy_segtree` と同一のインターフェースを持つ遅延評価平方分割ライブラリです。
- **ファイル**: `mylib/LazySqrtDecomposition.hpp`
- **計算量**: 区間作用 $O(\sqrt{N})$、区間取得 $O(\sqrt{N})$、二分探索 $O(\sqrt{N})$

```cpp
#include "mylib/LazySqrtDecomposition.hpp"

// S, op, e, F, mapping, composition, id を定義して渡す
LazySqrtDecomposition<S, op, e, F, mapping, composition, id> lsq(n);
lsq.apply(l, r, f);            // 区間 [l, r) に作用素 f を適用
S res = lsq.prod(l, r);        // 区間 [l, r) の積を取得
```

<details>
<summary><b>ソースコードを展開 (LazySqrtDecomposition.hpp)</b></summary>

```cpp
#pragma once
#include <algorithm>
#include <cassert>
#include <cmath>
#include <iostream>
#include <vector>

using namespace std;

// 遅延評価平方分割 (Lazy Sqrt Decomposition) - ACL lazy_segtree 完全互換
// S: 要素の型
// op: 2つの S を結合する演算
// e: 単位元を返す関数
// F: 作用素の型
// mapping: 作用素 f を要素 s に適用する関数 mapping(f, s)
// composition: 作用素 f, g を合成する関数 composition(f, g) (先に g を適用し、その後に f を適用)
// id: 恒等写像を返す関数
template <class S, S (*op)(S, S), S (*e)(), class F, S (*mapping)(F, S),
          F (*composition)(F, F), F (*id)()>
struct LazySqrtDecomposition {
  int n;
  int block_size;
  int num_blocks;
  vector<S> data;
  vector<S> block_val;
  vector<F> lazy;
  vector<bool> has_lazy;

  LazySqrtDecomposition() : LazySqrtDecomposition(0) {}
  explicit LazySqrtDecomposition(int n, int b_size = 0)
      : LazySqrtDecomposition(vector<S>(n, e()), b_size) {}

  explicit LazySqrtDecomposition(const vector<S> &v, int b_size = 0)
      : n(v.size()) {
    if (b_size <= 0) {
      block_size = max(1, (int)sqrt(n));
    } else {
      block_size = b_size;
    }
    num_blocks = (n + block_size - 1) / block_size;
    data = v;
    block_val.assign(num_blocks, e());
    lazy.assign(num_blocks, id());
    has_lazy.assign(num_blocks, false);
    for (int k = 0; k < num_blocks; k++) {
      update_block(k);
    }
  }

  // p 番目の要素を x に更新 (O(√N))
  void set(int p, S x) {
    assert(0 <= p && p < n);
    int k = p / block_size;
    push(k);
    data[p] = x;
    update_block(k);
  }

  // p 番目の要素を取得 (O(√N))
  S get(int p) {
    assert(0 <= p && p < n);
    int k = p / block_size;
    push(k);
    return data[p];
  }

  // p 番目の要素に作用素 f を適用 (O(√N))
  void apply(int p, F f) {
    assert(0 <= p && p < n);
    int k = p / block_size;
    push(k);
    data[p] = mapping(f, data[p]);
    update_block(k);
  }

  // 区間 [l, r) に作用素 f を適用 (O(√N))
  void apply(int l, int r, F f) {
    assert(0 <= l && l <= r && r <= n);
    if (l == r)
      return;

    int kl = l / block_size;
    int kr = (r - 1) / block_size;

    if (kl == kr) {
      push(kl);
      for (int i = l; i < r; i++) {
        data[i] = mapping(f, data[i]);
      }
      update_block(kl);
      return;
    }

    // 左端の半端部分
    push(kl);
    int l_end = (kl + 1) * block_size;
    for (int i = l; i < l_end; i++) {
      data[i] = mapping(f, data[i]);
    }
    update_block(kl);

    // 中間の完全ブロック
    for (int k = kl + 1; k < kr; k++) {
      apply_to_block(k, f);
    }

    // 右端の半端部分
    push(kr);
    int r_start = kr * block_size;
    for (int i = r_start; i < r; i++) {
      data[i] = mapping(f, data[i]);
    }
    update_block(kr);
  }

  // 半開区間 [l, r) の総積を取得 (O(√N))
  S prod(int l, int r) {
    assert(0 <= l && l <= r && r <= n);
    if (l == r)
      return e();

    int kl = l / block_size;
    int kr = (r - 1) / block_size;

    if (kl == kr) {
      push(kl);
      S res = e();
      for (int i = l; i < r; i++) {
        res = op(res, data[i]);
      }
      return res;
    }

    S res = e();
    // 左端の半端部分
    push(kl);
    int l_end = (kl + 1) * block_size;
    for (int i = l; i < l_end; i++) {
      res = op(res, data[i]);
    }

    // 中間の完全ブロック
    for (int k = kl + 1; k < kr; k++) {
      res = op(res, block_val[k]);
    }

    // 右端の半端部分
    push(kr);
    int r_start = kr * block_size;
    for (int i = r_start; i < r; i++) {
      res = op(res, data[i]);
    }

    return res;
  }

  // 全区間 [0, n) の総積を取得 (O(√N))
  S all_prod() const {
    S res = e();
    for (int k = 0; k < num_blocks; k++) {
      res = op(res, block_val[k]);
    }
    return res;
  }

  // 二分探索: g(prod(l, r)) = true となる最大の r を求める (O(√N))
  template <class G> int max_right(int l, G g) {
    assert(0 <= l && l <= n);
    assert(g(e()));
    if (l == n)
      return n;

    S current = e();
    int k = l / block_size;

    // 左端の半端部分
    push(k);
    int block_end = min(n, (k + 1) * block_size);
    for (int i = l; i < block_end; i++) {
      S nxt = op(current, data[i]);
      if (!g(nxt))
        return i;
      current = nxt;
    }
    k++;

    // 中間の完全ブロック
    while (k < num_blocks) {
      S nxt = op(current, block_val[k]);
      if (!g(nxt)) {
        // このブロック内で探索
        push(k);
        int start = k * block_size;
        int end = min(n, (k + 1) * block_size);
        for (int i = start; i < end; i++) {
          S nxt_elem = op(current, data[i]);
          if (!g(nxt_elem))
            return i;
          current = nxt_elem;
        }
      }
      current = nxt;
      k++;
    }
    return n;
  }

  // 二分探索: g(prod(l, r)) = true となる最小の l を求める (O(√N))
  template <class G> int min_left(int r, G g) {
    assert(0 <= r && r <= n);
    assert(g(e()));
    if (r == 0)
      return 0;

    S current = e();
    int k = (r - 1) / block_size;

    // 右端の半端部分
    push(k);
    int block_start = k * block_size;
    for (int i = r - 1; i >= block_start; i--) {
      S nxt = op(data[i], current);
      if (!g(nxt))
        return i + 1;
      current = nxt;
    }
    k--;

    // 中間の完全ブロック
    while (k >= 0) {
      S nxt = op(block_val[k], current);
      if (!g(nxt)) {
        // このブロック内で探索
        push(k);
        int start = k * block_size;
        int end = min(n, (k + 1) * block_size);
        for (int i = end - 1; i >= start; i--) {
          S nxt_elem = op(data[i], current);
          if (!g(nxt_elem))
            return i + 1;
          current = nxt_elem;
        }
      }
      current = nxt;
      k--;
    }
    return 0;
  }

private:
  void push(int k) {
    if (!has_lazy[k])
      return;
    int start = k * block_size;
    int end = min(n, (k + 1) * block_size);
    for (int i = start; i < end; i++) {
      data[i] = mapping(lazy[k], data[i]);
    }
    lazy[k] = id();
    has_lazy[k] = false;
  }

  void update_block(int k) {
    int start = k * block_size;
    int end = min(n, (k + 1) * block_size);
    S res = e();
    for (int i = start; i < end; i++) {
      res = op(res, data[i]);
    }
    block_val[k] = res;
  }

  void apply_to_block(int k, F f) {
    block_val[k] = mapping(f, block_val[k]);
    if (has_lazy[k]) {
      lazy[k] = composition(f, lazy[k]);
    } else {
      lazy[k] = f;
      has_lazy[k] = true;
    }
  }
};
```

</details>

---

#### OrderStatisticSet (順序付き集合)
Treap による平衡二分探索木です。重複要素を持たない `set`（一意な集合）として動作し、値からインデックス、インデックスから値を高速に取得できます。
- **ファイル**: `mylib/OrderStatisticSet.hpp`（短縮エイリアス: `OSS<T>`）
- **計算量**: 挿入・削除・検索・$k$ 番目取得 いずれも $O(\log N)$

```cpp
#include "mylib/OrderStatisticSet.hpp"

OrderStatisticSet<long long> oss; // または短縮形: OSS<long long> oss;
oss.insert(10);
oss.insert(20);
oss.insert(30);
oss.insert(10); // 既に存在するため挿入されず false を返す (set と同様)

int cnt = oss.get_index(15);                   // 15 未満の要素数 (ここでは 10 の 1 個)
const long long *val = oss.get_from_bottom(0); // 昇順 0 番目 (最小値: 10) のポインタ
const long long *top = oss.get_from_top(0);    // 降順 0 番目 (最大値: 30) のポインタ
oss.erase(10);                                 // 10 を削除 (存在すれば true)

// multiset (重複要素) として使いたい場合は pair<T, int> {値, 一意なID} を使用
OSS<pair<long long, int>> ms;
```

<details>
<summary><b>ソースコードを展開 (OrderStatisticSet.hpp)</b></summary>

```cpp
#pragma once
#include <iostream>
#include <utility>

// 平衡二分探索木 (Treap) による順序付き集合
template <typename T> class OrderStatisticSet {
private:
  // クラス内部に隠蔽した軽量乱数生成器 (Xorshift)
  class XorShift {
    uint64_t state;

  public:
    explicit XorShift(uint64_t seed = 88172645463325252ULL) : state(seed) {
      if (state == 0)
        state = 1;
    }
    uint32_t operator()() {
      state ^= state << 13;
      state ^= state >> 7;
      state ^= state << 17;
      return static_cast<uint32_t>(state);
    }
  };

  struct Node {
    T key;
    uint32_t priority;
    int size;
    Node *left = nullptr;
    Node *right = nullptr;

    Node(T k, uint32_t p) : key(std::move(k)), priority(p), size(1) {}
  };

  Node *root = nullptr;
  XorShift rng;

  // nullptr を安全に処理する内部用ヘルパー関数
  int get_size(Node *t) const { return t ? t->size : 0; }

  void update_size(Node *t) {
    if (t) {
      t->size = 1 + get_size(t->left) + get_size(t->right);
    }
  }

  void clear(Node *t) {
    if (!t)
      return;
    clear(t->left);
    clear(t->right);
    delete t;
  }

  Node *clone(Node *t) const {
    if (!t)
      return nullptr;
    Node *node = new Node(t->key, t->priority);
    node->size = t->size;
    node->left = clone(t->left);
    node->right = clone(t->right);
    return node;
  }

  std::pair<Node *, Node *> split_less(Node *t, const T &key) {
    if (!t)
      return {nullptr, nullptr};
    if (t->key < key) {
      auto [l, r] = split_less(t->right, key);
      t->right = l;
      update_size(t);
      return {t, r};
    } else {
      auto [l, r] = split_less(t->left, key);
      t->left = r;
      update_size(t);
      return {l, t};
    }
  }

  std::pair<Node *, Node *> split_less_equal(Node *t, const T &key) {
    if (!t)
      return {nullptr, nullptr};
    if (key < t->key) {
      auto [l, r] = split_less_equal(t->left, key);
      t->left = r;
      update_size(t);
      return {l, t};
    } else {
      auto [l, r] = split_less_equal(t->right, key);
      t->right = l;
      update_size(t);
      return {t, r};
    }
  }

  Node *merge(Node *l, Node *r) {
    if (!l || !r)
      return l ? l : r;
    if (l->priority > r->priority) {
      l->right = merge(l->right, r);
      update_size(l);
      return l;
    } else {
      r->left = merge(l, r->left);
      update_size(r);
      return r;
    }
  }

public:
  OrderStatisticSet() : rng() {}
  explicit OrderStatisticSet(uint64_t seed) : rng(seed) {}

  ~OrderStatisticSet() { clear(root); }

  OrderStatisticSet(const OrderStatisticSet &other) : rng(other.rng) {
    root = clone(other.root);
  }

  OrderStatisticSet &operator=(const OrderStatisticSet &other) {
    if (this != &other) {
      Node *new_root = clone(other.root);
      clear(root);
      root = new_root;
      rng = other.rng;
    }
    return *this;
  }

  OrderStatisticSet(OrderStatisticSet &&other) noexcept
      : root(other.root), rng(std::move(other.rng)) {
    other.root = nullptr;
  }

  OrderStatisticSet &operator=(OrderStatisticSet &&other) noexcept {
    if (this != &other) {
      clear(root);
      root = other.root;
      rng = std::move(other.rng);
      other.root = nullptr;
    }
    return *this;
  }

  // --- 公開インターフェース ---

  // 1. 全体の要素数
  int size() const { return get_size(root); }
  bool empty() const { return size() == 0; }

  // 2. 要素の追加・削除
  bool insert(T key) {
    auto [l, r] = split_less(root, key);
    auto [mid, r2] = split_less_equal(r, key);

    bool inserted = false;
    if (!mid) {
      try {
        mid = new Node(std::move(key), rng());
        inserted = true;
      } catch (...) {
        root = merge(l, r2);
        throw;
      }
    }
    root = merge(l, merge(mid, r2));
    return inserted;
  }

  bool erase(const T &key) {
    auto [l, r] = split_less(root, key);
    auto [mid, r2] = split_less_equal(r, key);

    bool erased = (mid != nullptr);
    clear(mid);
    root = merge(l, r2);
    return erased;
  }

  // 3. 値 x のインデックス (x未満の要素数)
  int get_index(const T &x) const {
    Node *curr = root;
    int index = 0;
    while (curr) {
      if (curr->key < x) {
        index += get_size(curr->left) + 1;
        curr = curr->right;
      } else {
        curr = curr->left;
      }
    }
    return index;
  }

  // 4. 下から k 番目の要素 (0-indexed)
  const T *get_from_bottom(int k) const {
    if (k < 0 || k >= size())
      return nullptr;
    Node *curr = root;
    while (curr) {
      int left_size = get_size(curr->left);
      if (k == left_size)
        return &(curr->key);
      if (k < left_size) {
        curr = curr->left;
      } else {
        k -= left_size + 1;
        curr = curr->right;
      }
    }
    return nullptr;
  }

  // 5. 上から k 番目の要素 (0-indexed)
  const T *get_from_top(int k) const {
    if (k < 0 || k >= size())
      return nullptr;
    return get_from_bottom(size() - 1 - k);
  }

  // 6. x 以上の最小の要素
  const T *lower_bound(const T &x) const {
    Node *curr = root;
    const T *res = nullptr;
    while (curr) {
      if (!(curr->key < x)) {
        res = &(curr->key);
        curr = curr->left;
      } else {
        curr = curr->right;
      }
    }
    return res;
  }

  // 7. x より大きい最小の要素
  const T *upper_bound(const T &x) const {
    Node *curr = root;
    const T *res = nullptr;
    while (curr) {
      if (x < curr->key) {
        res = &(curr->key);
        curr = curr->left;
      } else {
        curr = curr->right;
      }
    }
    return res;
  }
};

// エイリアス定義
template <typename T> using OSS = OrderStatisticSet<T>;
```

</details>

---

#### CoordinateCompression (座標圧縮)
1次元数列の値をソート・重複排除し、`0` から始まる連番に写像します。
- **ファイル**: `mylib/CoordinateCompression.hpp`
- **計算量**: 構築 $O(N \log N)$、検索 $O(\log N)$、復元 $O(1)$

```cpp
#include "mylib/CoordinateCompression.hpp"

// 1. 簡易版関数 (引数の vector をそのまま圧縮値に変換)
vector<int> compressed = compress(original_vector);

// 2. 構造体版 (双方向変換や二分探索クエリに対応)
CoordinateCompression<long long> cc(a);
int idx = cc(val);      // 元の値 val の圧縮後インデックス (0-indexed)
long long orig = cc[idx]; // 圧縮後インデックスから元の値を復元
int sz = cc.size();     // 異なる値の種類数
```

<details>
<summary><b>ソースコードを展開 (CoordinateCompression.hpp)</b></summary>

```cpp
#pragma once
#include <bits/stdc++.h>

using namespace std;

// 1次元の座標圧縮 (引数と同じ型の vector を返す)
template <typename T = long long>
vector<T> compress(vector<T> vec) {
  vector<T> c = vec;
  sort(c.begin(), c.end());
  c.erase(unique(c.begin(), c.end()), c.end());
  for (auto &i : vec) {
    i = lower_bound(c.begin(), c.end(), i) - c.begin();
  }
  return vec;
}

// 座標圧縮の構造体 (復元や二分探索クエリも行える拡張版)
template <typename T = long long>
struct CoordinateCompression {
  vector<T> vals;

  CoordinateCompression() {}
  CoordinateCompression(const vector<T> &vec) : vals(vec) {
    build();
  }

  void add(const T &x) { vals.push_back(x); }

  void build() {
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
  }

  // 圧縮後のインデックス (0-indexed)
  int operator()(const T &x) const {
    return lower_bound(vals.begin(), vals.end(), x) - vals.begin();
  }

  // インデックスから元の値を取得
  const T &operator[](int i) const { return vals[i]; }

  int size() const { return vals.size(); }
};
```

</details>

#### MosAlgorithm (Mo's algorithm)
オフライン区間クエリを平方分割と伸縮操作により効率的に処理するアルゴリズムです。偶奇ソートによる定数倍最適化を内蔵しています。
- **ファイル**: `mylib/MosAlgorithm.hpp` (または `mylib/Mo.hpp`)
- **計算量**: $O(N \sqrt{Q})$（伸縮操作が $O(1)$ の場合）

```cpp
#include "mylib/MosAlgorithm.hpp" // または "mylib/Mo.hpp"

int n = 8;
MosAlgorithm mo(n); // using Mo = MosAlgorithm; も利用可能

// クエリ [l, r) を追加 (0-indexed 半開区間)
mo.add_query(0, 4);
mo.add_query(2, 6);

vector<int> ans(2);
vector<int> cnt(100, 0);
int distinct_cnt = 0;

auto add = [&](int idx) {
    if (cnt[a[idx]] == 0) distinct_cnt++;
    cnt[a[idx]]++;
};
auto del = [&](int idx) {
    cnt[a[idx]]--;
    if (cnt[a[idx]] == 0) distinct_cnt--;
};
auto out = [&](int q_id) {
    ans[q_id] = distinct_cnt;
};

mo.run(add, del, out);
```

<details>
<summary><b>ソースコードを展開 (MosAlgorithm.hpp)</b></summary>

```cpp
#pragma once
#include <algorithm>
#include <cmath>
#include <vector>

using namespace std;

// ============================================================================
// Mo's Algorithm (クエリ平方分割)
// ============================================================================
// ・オフライン区間クエリ [l, r) に対して、両端点を 1 つずつ伸縮させて状態を更新する。
// ・ブロック幅 B = max(1, N / sqrt(Q * 2 / 3)) 程度とし、偶奇ソートで定数倍高速化。
// ・計算量: O(N * sqrt(Q))
//
// 使用例:
//   MosAlgorithm mo(n);
//   for (auto [l, r] : queries) mo.add_query(l, r); // 半開区間 [l, r)
//
//   vector<int> ans(q);
//   auto add = [&](int idx) { ... };
//   auto del = [&](int idx) { ... };
//   auto out = [&](int q_id) { ans[q_id] = ...; };
//
//   mo.run(add, del, out);
// ============================================================================

struct MosAlgorithm {
  int n;
  struct Query {
    int l, r, id;
  };
  vector<Query> queries;
  int bucket_size;

  // n: 配列の長さ
  // bucket_size: 1ブロックの幅 (-1 の場合はクエリ数に応じて自動決定)
  MosAlgorithm(int n = 0, int bucket_size = -1)
      : n(n), bucket_size(bucket_size) {}

  // 半開区間 [l, r) のクエリを追加 (0-indexed)
  void add_query(int l, int r) {
    queries.push_back({l, r, (int)queries.size()});
  }

  // add(idx), del(idx), out(q_id) を渡して実行
  // add: インデックス idx の要素を区間に加える
  // del: インデックス idx の要素を区間から除外する
  // out: クエリ q_id の解答を出力・記録する
  template <typename Add, typename Del, typename Out>
  void run(const Add &add, const Del &del, const Out &out) {
    int q = queries.size();
    if (q == 0)
      return;

    int bs = bucket_size;
    if (bs <= 0) {
      bs = max(1, (int)(n / max(1.0, sqrt(q * 2.0 / 3.0))));
    }

    // 偶奇ソート (奇数ブロックは r を降順にして右端点の往復移動を削減)
    sort(queries.begin(), queries.end(), [&](const Query &a, const Query &b) {
      int ablock = a.l / bs, bblock = b.l / bs;
      if (ablock != bblock)
        return ablock < bblock;
      return (ablock & 1) ? (a.r > b.r) : (a.r < b.r);
    });

    int cur_l = 0, cur_r = 0;
    for (const auto &qry : queries) {
      while (cur_l > qry.l) {
        cur_l--;
        add(cur_l);
      }
      while (cur_r < qry.r) {
        add(cur_r);
        cur_r++;
      }
      while (cur_l < qry.l) {
        del(cur_l);
        cur_l++;
      }
      while (cur_r > qry.r) {
        cur_r--;
        del(cur_r);
      }
      out(qry.id);
    }
  }

  // 左右で端点追加・削除の挙動が異なる場合
  template <typename AddL, typename AddR, typename DelL, typename DelR,
            typename Out>
  void run(const AddL &add_l, const AddR &add_r, const DelL &del_l,
           const DelR &del_r, const Out &out) {
    int q = queries.size();
    if (q == 0)
      return;

    int bs = bucket_size;
    if (bs <= 0) {
      bs = max(1, (int)(n / max(1.0, sqrt(q * 2.0 / 3.0))));
    }

    sort(queries.begin(), queries.end(), [&](const Query &a, const Query &b) {
      int ablock = a.l / bs, bblock = b.l / bs;
      if (ablock != bblock)
        return ablock < bblock;
      return (ablock & 1) ? (a.r > b.r) : (a.r < b.r);
    });

    int cur_l = 0, cur_r = 0;
    for (const auto &qry : queries) {
      while (cur_l > qry.l) {
        cur_l--;
        add_l(cur_l);
      }
      while (cur_r < qry.r) {
        add_r(cur_r);
        cur_r++;
      }
      while (cur_l < qry.l) {
        del_l(cur_l);
        cur_l++;
      }
      while (cur_r > qry.r) {
        cur_r--;
        del_r(cur_r);
      }
      out(qry.id);
    }
  }

  // templates 互換エイリアス
  template <typename AddL, typename AddR, typename DelL, typename DelR,
            typename Out>
  void run_lr(const AddL &add_l, const AddR &add_r, const DelL &del_l,
              const DelR &del_r, const Out &out) {
    run(add_l, add_r, del_l, del_r, out);
  }
};

using Mo = MosAlgorithm;
```

</details>

#### TwoPointers (尺取り法)
単調性のある区間条件に対し、半開区間 `[l, r)` を $O(N)$ で走査するヘルパー関数群です。左端固定・右端固定・条件を満たす最短区間探索の 3 パターンすべてに対応しています。
- **ファイル**: `mylib/TwoPointers.hpp`
- **計算量**: $O(N)$（状態更新が $O(1)$ の場合）

```cpp
#include "mylib/TwoPointers.hpp"

long long sum = 0, ans = 0;

// 1. 左端 l 固定: eval(l, r) で極大区間 [l, r) ごとに処理
two_pointers(
    n,
    [&](int r) { return sum + a[r] <= k; }, // can_add(r): 追加可能か
    [&](int r) { sum += a[r]; },            // add(r): 右端を追加
    [&](int l) { sum -= a[l]; },            // del(l): 左端を削除
    [&](int l, int r) { ans += r - l; }     // eval(l, r): 極大区間 [l, r)
);

// 2. 右端 r 固定: 一旦追加してから違反している間 l を進める
sum = 0;
auto min_l = two_pointers_right(
    n,
    [&](int r) { sum += a[r]; },
    [&]() { return sum <= k; },
    [&](int l) { sum -= a[l]; }
);

// 3. 条件を満たす最短区間の長さを求める (例: 和 >= k, なければ -1)
sum = 0;
int shortest = two_pointers_min_len(
    n,
    [&](int r) { sum += a[r]; },
    [&]() { return sum >= k; },
    [&](int l) { sum -= a[l]; }
);
```

<details>
<summary><b>ソースコードを展開 (TwoPointers.hpp)</b></summary>

```cpp
#pragma once
#include <algorithm>
#include <cassert>
#include <vector>

using namespace std;

// ============================================================================
// 尺取り法 (Two Pointers)
// ============================================================================
// ・単調性のある区間条件に対し、半開区間 [l, r) を O(N) で走査する 3 パターンを提供。
//
// 1. 左端 l 固定 (極大区間 [l, r) / 違反状態に入らない):
//    two_pointers(n, can_add, add, del, eval)
//    two_pointers(n, can_add, add, del) -> 各 l の極大右端 max_r[l]
//
// 2. 右端 r 固定 (極大区間 [l, r + 1) / 追加してから違反分を削る):
//    two_pointers_right(n, add, is_valid, del, eval)
//    two_pointers_right(n, add, is_valid, del) -> 各 r の最小左端 min_l[r]
//
// 3. 条件を満たす最短区間探索 (「和 >= K」等の最小長・全有効極小区間列挙):
//    two_pointers_min(n, add, is_valid, del, eval)
//    two_pointers_min_len(n, add, is_valid, del) -> 最短長 (なければ -1)
// ============================================================================

// --- パターン 1: 左端 l 固定ループ (極大な有効区間 [l, r)) ---
template <typename CanAdd, typename Add, typename Del, typename Eval>
inline void two_pointers(int n, const CanAdd &can_add, const Add &add,
                         const Del &del, const Eval &eval) {
  assert(n >= 0);
  int r = 0;
  for (int l = 0; l < n; l++) {
    while (r < n && can_add(r)) {
      add(r);
      r++;
    }
    eval(l, r);
    if (l == r) {
      r++;
    } else {
      del(l);
    }
  }
}

template <typename CanAdd, typename Add, typename Del>
inline vector<int> two_pointers(int n, const CanAdd &can_add, const Add &add,
                                const Del &del) {
  vector<int> max_r(n);
  two_pointers(n, can_add, add, del, [&](int l, int r) { max_r[l] = r; });
  return max_r;
}

// --- パターン 2: 右端 r 固定ループ (一旦 r を追加し、違反している間 l を進める) ---
// eval(l, r + 1): 半開区間 [l, r + 1) が条件を満たす最大の区間
template <typename Add, typename IsValid, typename Del, typename Eval>
inline void two_pointers_right(int n, const Add &add, const IsValid &is_valid,
                               const Del &del, const Eval &eval) {
  assert(n >= 0);
  int l = 0;
  for (int r = 0; r < n; r++) {
    add(r);
    while (l <= r && !is_valid()) {
      del(l);
      l++;
    }
    eval(l, r + 1);
  }
}

template <typename Add, typename IsValid, typename Del>
inline vector<int> two_pointers_right(int n, const Add &add,
                                      const IsValid &is_valid, const Del &del) {
  vector<int> min_l(n);
  two_pointers_right(n, add, is_valid, del,
                     [&](int l, int r) { min_l[r - 1] = l; });
  return min_l;
}

// --- パターン 3: 条件を満たす「最短」区間探索 ---
// r を追加し、is_valid() が true の間 eval(l, r + 1) を呼んで l を進める
template <typename Add, typename IsValid, typename Del, typename Eval>
inline void two_pointers_min(int n, const Add &add, const IsValid &is_valid,
                             const Del &del, const Eval &eval) {
  assert(n >= 0);
  int l = 0;
  for (int r = 0; r < n; r++) {
    add(r);
    while (l <= r && is_valid()) {
      eval(l, r + 1);
      del(l);
      l++;
    }
  }
}

template <typename Add, typename IsValid, typename Del>
inline int two_pointers_min_len(int n, const Add &add, const IsValid &is_valid,
                                const Del &del) {
  int best = n + 1;
  two_pointers_min(n, add, is_valid, del,
                   [&](int l, int r) { best = min(best, r - l); });
  return (best <= n) ? best : -1;
}
```

</details>

#### ZobristHash (多重集合・区間一致・順列判定・動的ハッシュ)
64ビット乱数2組を用いた安全な128ビットハッシュ値構造体（`Hash128`）による、衝突確率 $\approx 2^{-128}$（実質ゼロ）のゾブリストハッシュライブラリです。
加算による**多重集合（Multiset）ハッシュ**と、XORによる**集合（Set）ハッシュ・奇偶判定**の両方に対応し、静的配列から点更新、動的集合、2次元盤面探索まで幅広くカバーしています。

- **ファイル**: `mylib/ZobristHash.hpp`
- **主要クラス**:
  - `ZobristHash`: 静的配列に対する区間多重集合一致判定・区間順列判定・全要素偶数出現判定（クエリ $O(1)$）
  - `DynamicZobristHash`: 点更新クエリ $O(\log N)$、区間多重集合ハッシュ $O(\log N)$（Fenwick Tree基盤）
  - `ZobristSet`: 動的集合の状態ハッシュ（挿入・削除・反転 $O(1)$）
  - `ZobristMultiset`: 要素カウント付き動的多重集合の状態ハッシュ（挿入・削除 $O(1)$）
  - `ZobristGrid`: $H \times W$ 盤面・ゲーム木探索用状態ハッシュ（マス更新・スワップ $O(1)$）
- **計算量**:
  - 構築: $O(N)$（`ZobristGrid` は $O(HW \cdot C)$）
  - 区間多重集合一致 `same_multiset`: $O(1)$（動的版は $O(\log N)$）
  - 区間順列判定 `is_permutation`: $O(1)$（動的版は $O(\log N)$）
  - 全要素偶数出現判定 `is_all_even`: $O(1)$（動的版は $O(\log N)$）
  - 集合・盤面更新: $O(1)$

```cpp
#include "mylib/ZobristHash.hpp"

// 1. 区間多重集合の一致判定 (ABC367 F - Rearrange Query 型)
vector<int> a = {1, 2, 3, 2, 1};
vector<int> b = {2, 1, 1, 3, 2};
ZobristHash ha(a), hb(b);

// a[0..5) と b[0..5) は同一の多重集合か？ -> true (O(1))
assert(ha.same_multiset(0, 5, hb, 0, 5));

// 2. 区間順列判定 (1..L の並び替えになっているか？)
vector<int> p = {4, 2, 1, 3, 5};
ZobristHash hp(p);
assert(hp.is_permutation(0, 4, 1)); // p[0..4) は 1..4 の順列 -> true (O(1))
assert(hp.is_permutation(1, 4, 1)); // p[1..4) は {2, 1, 3} で 1..3 の順列 -> true (O(1))

// 3. 奇偶判定 (区間内のすべての要素が偶数回現れるか？)
vector<int> ev = {5, 9, 5, 9};
ZobristHash hev(ev);
assert(hev.is_all_even(0, 4)); // true (O(1))

// 4. 点更新クエリ対応 (DynamicZobristHash)
DynamicZobristHash<int> dh(a);
dh.set(2, 5); // a[2] を 5 に変更 (O(log N))
assert(dh.get_multiset_hash(0, 5) != ha.get_multiset_hash(0, 5));

// 5. 動的集合・多重集合・盤面探索
ZobristSet<int> zs;
zs.insert(10);
zs.toggle(20);
Hash128 set_hash = zs.get_hash();

ZobristGrid grid(3, 3, 10); // 3x3 盤面
grid.set(1, 1, 5);
grid.swap_cells(0, 0, 1, 1);
Hash128 grid_hash = grid.get_hash();
```

<details>
<summary><b>ソースコードを展開 (ZobristHash.hpp)</b></summary>

```cpp
#pragma once
#include <algorithm>
#include <cassert>
#include <chrono>
#include <cstdint>
#include <iostream>
#include <random>
#include <string>
#include <type_traits>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

using namespace std;

// ============================================================================
// 128ビット Zobrist Hash (ゾブリストハッシュ) ライブラリ
// ============================================================================
// 【主な機能】
// 1. Hash128: 64ビット×2の独立した乱数による強固な128ビットハッシュ値構造体
//    ・衝突確率: ~2^-128 (事実上衝突不可能)
//    ・加算 (+, -) による「多重集合 (multiset) ハッシュ」対応
//    ・排他的論理和 (^) による「集合 (set) ハッシュ / 奇偶判定」対応
// 2. ZobristHash: 静的配列に対する O(1) 区間多重集合一致判定・区間順列判定
//    ・same_multiset(l1, r1, l2, r2): 2つの区間の多重集合が同一か O(1) で判定 (ABC367F 等)
//    ・is_permutation(l, r, start): 区間が 1..L の順列か O(1) で判定
//    ・is_all_even(l, r): 区間内の全要素が偶数回出現するか O(1) で判定
// 3. DynamicZobristHash: 点更新 (1点変更) に O(log N) で対応する区間ハッシュ (Fenwick Tree基盤)
// 4. ZobristSet: 動的集合の状態ハッシュ (挿入・削除・反転 O(1))
// 5. ZobristMultiset: 動的多重集合の状態ハッシュ (挿入・削除 O(1))
// 6. ZobristGrid: 2次元盤面・ゲーム木探索用状態ハッシュ (マス更新・スワップ O(1))
// ============================================================================

namespace zobrist_internal {
  static inline uint64_t splitmix64(uint64_t x) {
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
  }

  // 実行時シード (クロック + アドレスランダム化によるハック攻撃防止)
  static inline uint64_t get_random_seed1() {
    static uint64_t seed = []() {
      uint64_t t = std::chrono::high_resolution_clock::now().time_since_epoch().count();
      uint64_t addr = reinterpret_cast<uint64_t>(&seed);
      return splitmix64(t ^ splitmix64(addr));
    }();
    return seed;
  }

  static inline uint64_t get_random_seed2() {
    static uint64_t seed = splitmix64(get_random_seed1() ^ 0xabcdef0123456789ULL);
    return seed;
  }
} // namespace zobrist_internal

// 128ビットハッシュ値構造体
struct Hash128 {
  uint64_t h1, h2;

  constexpr Hash128() : h1(0), h2(0) {}
  constexpr Hash128(uint64_t v1, uint64_t v2) : h1(v1), h2(v2) {}
  constexpr Hash128(uint64_t v) : h1(v), h2(zobrist_internal::splitmix64(v)) {}

  Hash128 operator^(const Hash128 &o) const { return {h1 ^ o.h1, h2 ^ o.h2}; }
  Hash128 operator+(const Hash128 &o) const { return {h1 + o.h1, h2 + o.h2}; }
  Hash128 operator-(const Hash128 &o) const { return {h1 - o.h1, h2 - o.h2}; }
  Hash128 operator*(uint64_t k) const { return {h1 * k, h2 * k}; }

  Hash128 &operator^=(const Hash128 &o) { h1 ^= o.h1; h2 ^= o.h2; return *this; }
  Hash128 &operator+=(const Hash128 &o) { h1 += o.h1; h2 += o.h2; return *this; }
  Hash128 &operator-=(const Hash128 &o) { h1 -= o.h1; h2 -= o.h2; return *this; }
  Hash128 &operator*=(uint64_t k) { h1 *= k; h2 *= k; return *this; }

  bool operator==(const Hash128 &o) const { return h1 == o.h1 && h2 == o.h2; }
  bool operator!=(const Hash128 &o) const { return !(*this == o); }
  bool operator<(const Hash128 &o) const { return h1 < o.h1 || (h1 == o.h1 && h2 < o.h2); }

  uint64_t get64() const { return h1; }
  explicit operator uint64_t() const { return h1; }
  bool is_zero() const { return h1 == 0 && h2 == 0; }
};

inline std::ostream &operator<<(std::ostream &os, const Hash128 &h) {
  return os << "Hash128(" << h.h1 << ", " << h.h2 << ")";
}

namespace std {
  template <>
  struct hash<Hash128> {
    size_t operator()(const Hash128 &h) const noexcept {
      return h.h1 ^ (h.h2 + 0x9e3779b97f4a7c15ULL + (h.h1 << 6) + (h.h1 >> 2));
    }
  };
} // namespace std

// 任意の値に対する擬似乱数ハッシュ値生成関数 (SplitMix64ベース)
template <typename T>
inline typename enable_if<is_integral<T>::value, Hash128>::type zobrist_hash_value(T x) {
  uint64_t u = static_cast<uint64_t>(x);
  uint64_t v1 = zobrist_internal::splitmix64(u ^ zobrist_internal::get_random_seed1());
  uint64_t v2 = zobrist_internal::splitmix64(u ^ zobrist_internal::get_random_seed2());
  return Hash128(v1, v2);
}

inline Hash128 zobrist_hash_value(const string &s) {
  uint64_t u1 = 0, u2 = 0;
  for (char c : s) {
    u1 = zobrist_internal::splitmix64(u1 ^ (uint8_t)c);
    u2 = zobrist_internal::splitmix64(u2 + (uint8_t)c);
  }
  return Hash128(u1, u2);
}

// 順列ハッシュの事前計算用テーブル
struct ZobristPermutationTable {
  vector<Hash128> pref_add;

  ZobristPermutationTable() {
    pref_add.push_back(Hash128(0, 0));
  }

  void extend(int n) {
    while ((int)pref_add.size() <= n) {
      int idx = pref_add.size();
      Hash128 next_h = pref_add.back() + zobrist_hash_value(idx);
      pref_add.push_back(next_h);
    }
  }

  Hash128 get(long long start, int len) {
    if (len <= 0) return Hash128(0, 0);
    if (start >= 1 && start + len - 1 <= 2000000) {
      extend(start + len - 1);
      return pref_add[start + len - 1] - pref_add[start - 1];
    }
    // start が 1..2000000 の範囲外の場合はループ計算
    Hash128 res(0, 0);
    for (int i = 0; i < len; ++i) {
      res += zobrist_hash_value(start + i);
    }
    return res;
  }
};

inline ZobristPermutationTable &get_global_perm_table() {
  static ZobristPermutationTable table;
  return table;
}

template <typename T> struct DynamicZobristHash;

// ============================================================================
// 1. ZobristHash (静的配列に対する区間ハッシュ・多重集合一致・順列判定)
// ============================================================================
struct ZobristHash {
  int n;
  vector<Hash128> pref_add; // 累積和 (多重集合用)
  vector<Hash128> pref_xor; // 累積XOR (奇偶判定・集合用)

  ZobristHash() : n(0) {}

  template <typename T>
  ZobristHash(const vector<T> &a) {
    build(a);
  }

  ZobristHash(const string &s) {
    vector<int> a(s.begin(), s.end());
    build(a);
  }

  template <typename T>
  void build(const vector<T> &a) {
    n = a.size();
    pref_add.assign(n + 1, Hash128(0, 0));
    pref_xor.assign(n + 1, Hash128(0, 0));
    for (int i = 0; i < n; ++i) {
      Hash128 h = zobrist_hash_value(a[i]);
      pref_add[i + 1] = pref_add[i] + h;
      pref_xor[i + 1] = pref_xor[i] ^ h;
    }
  }

  int size() const { return n; }

  // [l, r) の多重集合ハッシュ (O(1))
  Hash128 get_multiset_hash(int l, int r) const {
    assert(0 <= l && l <= r && r <= n);
    return pref_add[r] - pref_add[l];
  }

  // [l, r) の XOR ハッシュ (O(1))
  Hash128 get_xor_hash(int l, int r) const {
    assert(0 <= l && l <= r && r <= n);
    return pref_xor[r] ^ pref_xor[l];
  }

  // 同一配列内の [l1, r1) と [l2, r2) の多重集合が一致するか (O(1))
  bool same_multiset(int l1, int r1, int l2, int r2) const {
    if (r1 - l1 != r2 - l2) return false;
    return get_multiset_hash(l1, r1) == get_multiset_hash(l2, r2);
  }

  // 別配列 other の [l2, r2) との多重集合が一致するか (O(1))
  bool same_multiset(int l1, int r1, const ZobristHash &other, int l2, int r2) const {
    if (r1 - l1 != r2 - l2) return false;
    return get_multiset_hash(l1, r1) == other.get_multiset_hash(l2, r2);
  }

  // DynamicZobristHash との多重集合が一致するか (O(log N))
  template <typename U>
  bool same_multiset(int l1, int r1, const DynamicZobristHash<U> &other, int l2, int r2) const;

  // 同一配列内の [l1, r1) と [l2, r2) の XOR ハッシュが一致するか (O(1))
  bool same_xor(int l1, int r1, int l2, int r2) const {
    return get_xor_hash(l1, r1) == get_xor_hash(l2, r2);
  }

  // 別配列 other の [l2, r2) との XOR ハッシュが一致するか (O(1))
  bool same_xor(int l1, int r1, const ZobristHash &other, int l2, int r2) const {
    return get_xor_hash(l1, r1) == other.get_xor_hash(l2, r2);
  }

  // DynamicZobristHash との XOR ハッシュが一致するか (O(log N))
  template <typename U>
  bool same_xor(int l1, int r1, const DynamicZobristHash<U> &other, int l2, int r2) const;

  // [l, r) 内のすべての要素が偶数回出現するか (O(1))
  bool is_all_even(int l, int r) const {
    return get_xor_hash(l, r).is_zero();
  }

  // [l, r) が {start, start+1, ..., start+(r-l)-1} の順列になっているか (O(1))
  bool is_permutation(int l, int r, long long start = 1) const {
    int len = r - l;
    if (len <= 0) return true;
    Hash128 target = get_global_perm_table().get(start, len);
    return get_multiset_hash(l, r) == target;
  }
};

// ============================================================================
// 2. DynamicZobristHash (点更新クエリ対応の区間ハッシュ・Fenwick Tree基盤)
// ============================================================================
template <typename T = long long>
struct DynamicZobristHash {
  int n;
  vector<T> data;
  vector<Hash128> bit_add;
  vector<Hash128> bit_xor;

  DynamicZobristHash(int n, T default_val = T())
      : n(n), data(n, default_val), bit_add(n + 1, Hash128(0, 0)), bit_xor(n + 1, Hash128(0, 0)) {
    if (default_val != T()) {
      build(data);
    }
  }

  DynamicZobristHash(const vector<T> &a)
      : n(a.size()), data(a), bit_add(n + 1, Hash128(0, 0)), bit_xor(n + 1, Hash128(0, 0)) {
    build(a);
  }

  void build(const vector<T> &a) {
    data = a;
    for (int i = 0; i < n; ++i) {
      Hash128 h = zobrist_hash_value(a[i]);
      bit_add[i + 1] = h;
      bit_xor[i + 1] = h;
    }
    for (int i = 1; i <= n; ++i) {
      int p = i + (i & -i);
      if (p <= n) {
        bit_add[p] += bit_add[i];
        bit_xor[p] ^= bit_xor[i];
      }
    }
  }

  // a[idx] = new_val に更新 (O(log N))
  void set(int idx, T new_val) {
    assert(0 <= idx && idx < n);
    Hash128 old_h = zobrist_hash_value(data[idx]);
    Hash128 new_h = zobrist_hash_value(new_val);
    data[idx] = new_val;
    Hash128 diff_add = new_h - old_h;
    Hash128 diff_xor = new_h ^ old_h;
    for (int i = idx + 1; i <= n; i += i & -i) {
      bit_add[i] += diff_add;
      bit_xor[i] ^= diff_xor;
    }
  }

  T get(int idx) const {
    assert(0 <= idx && idx < n);
    return data[idx];
  }

  int size() const { return n; }

  // [l, r) の多重集合ハッシュ (O(log N))
  Hash128 get_multiset_hash(int l, int r) const {
    assert(0 <= l && l <= r && r <= n);
    Hash128 res_r(0, 0);
    for (int i = r; i > 0; i -= i & -i) res_r += bit_add[i];
    Hash128 res_l(0, 0);
    for (int i = l; i > 0; i -= i & -i) res_l += bit_add[i];
    return res_r - res_l;
  }

  // [l, r) の XOR ハッシュ (O(log N))
  Hash128 get_xor_hash(int l, int r) const {
    assert(0 <= l && l <= r && r <= n);
    Hash128 res_r(0, 0);
    for (int i = r; i > 0; i -= i & -i) res_r ^= bit_xor[i];
    Hash128 res_l(0, 0);
    for (int i = l; i > 0; i -= i & -i) res_l ^= bit_xor[i];
    return res_r ^ res_l;
  }

  // 同一配列内の [l1, r1) と [l2, r2) の多重集合が一致するか (O(log N))
  bool same_multiset(int l1, int r1, int l2, int r2) const {
    if (r1 - l1 != r2 - l2) return false;
    return get_multiset_hash(l1, r1) == get_multiset_hash(l2, r2);
  }

  // 別配列 other の [l2, r2) との多重集合が一致するか (O(log N))
  bool same_multiset(int l1, int r1, const DynamicZobristHash<T> &other, int l2, int r2) const {
    if (r1 - l1 != r2 - l2) return false;
    return get_multiset_hash(l1, r1) == other.get_multiset_hash(l2, r2);
  }

  // 静的 ZobristHash other の [l2, r2) との多重集合が一致するか (O(log N))
  bool same_multiset(int l1, int r1, const ZobristHash &other, int l2, int r2) const {
    if (r1 - l1 != r2 - l2) return false;
    return get_multiset_hash(l1, r1) == other.get_multiset_hash(l2, r2);
  }

  // 同一配列内の [l1, r1) と [l2, r2) の XOR ハッシュが一致するか (O(log N))
  bool same_xor(int l1, int r1, int l2, int r2) const {
    return get_xor_hash(l1, r1) == get_xor_hash(l2, r2);
  }

  // 別配列 other の [l2, r2) との XOR ハッシュが一致するか (O(log N))
  bool same_xor(int l1, int r1, const DynamicZobristHash<T> &other, int l2, int r2) const {
    return get_xor_hash(l1, r1) == other.get_xor_hash(l2, r2);
  }

  // 静的 ZobristHash other の [l2, r2) との XOR ハッシュが一致するか (O(log N))
  bool same_xor(int l1, int r1, const ZobristHash &other, int l2, int r2) const {
    return get_xor_hash(l1, r1) == other.get_xor_hash(l2, r2);
  }

  // [l, r) 内のすべての要素が偶数回出現するか (O(log N))
  bool is_all_even(int l, int r) const {
    return get_xor_hash(l, r).is_zero();
  }

  // [l, r) が {start, start+1, ..., start+(r-l)-1} の順列になっているか (O(log N))
  bool is_permutation(int l, int r, long long start = 1) const {
    int len = r - l;
    if (len <= 0) return true;
    Hash128 target = get_global_perm_table().get(start, len);
    return get_multiset_hash(l, r) == target;
  }
};

template <typename U>
inline bool ZobristHash::same_multiset(int l1, int r1, const DynamicZobristHash<U> &other, int l2, int r2) const {
  if (r1 - l1 != r2 - l2) return false;
  return get_multiset_hash(l1, r1) == other.get_multiset_hash(l2, r2);
}

template <typename U>
inline bool ZobristHash::same_xor(int l1, int r1, const DynamicZobristHash<U> &other, int l2, int r2) const {
  return get_xor_hash(l1, r1) == other.get_xor_hash(l2, r2);
}

// ============================================================================
// 3. ZobristSet (動的集合の状態ハッシュ)
// ============================================================================
template <typename T = long long>
struct ZobristSet {
  unordered_set<T> st;
  Hash128 current_hash;

  ZobristSet() : current_hash(0, 0) {}

  // 要素 x を追加 (既に存在すれば false を返す) (O(1))
  bool insert(const T &x) {
    if (st.insert(x).second) {
      current_hash ^= zobrist_hash_value(x);
      return true;
    }
    return false;
  }

  // 要素 x を削除 (存在しなかったら false を返す) (O(1))
  bool erase(const T &x) {
    if (st.erase(x)) {
      current_hash ^= zobrist_hash_value(x);
      return true;
    }
    return false;
  }

  // 要素 x の有無を反転 (O(1))
  void toggle(const T &x) {
    if (st.count(x)) {
      st.erase(x);
    } else {
      st.insert(x);
    }
    current_hash ^= zobrist_hash_value(x);
  }

  bool contains(const T &x) const {
    return st.count(x);
  }

  int size() const {
    return st.size();
  }

  bool empty() const {
    return st.empty();
  }

  Hash128 get_hash() const {
    return current_hash;
  }

  uint64_t get64() const {
    return current_hash.get64();
  }

  void clear() {
    st.clear();
    current_hash = Hash128(0, 0);
  }
};

// ============================================================================
// 4. ZobristMultiset (動的多重集合の状態ハッシュ)
// ============================================================================
template <typename T = long long>
struct ZobristMultiset {
  unordered_map<T, long long> counts;
  Hash128 current_hash;
  long long total_count;

  ZobristMultiset() : current_hash(0, 0), total_count(0) {}

  // 要素 x を k 個追加 (O(1))
  void insert(const T &x, long long k = 1) {
    if (k <= 0) return;
    counts[x] += k;
    total_count += k;
    current_hash += zobrist_hash_value(x) * (uint64_t)k;
  }

  // 要素 x を最大 k 個削除 (O(1))
  bool erase(const T &x, long long k = 1) {
    if (k <= 0) return false;
    auto it = counts.find(x);
    if (it == counts.end() || it->second == 0) return false;
    long long actual = min(it->second, k);
    it->second -= actual;
    if (it->second == 0) counts.erase(it);
    total_count -= actual;
    current_hash -= zobrist_hash_value(x) * (uint64_t)actual;
    return true;
  }

  long long count(const T &x) const {
    auto it = counts.find(x);
    return it == counts.end() ? 0 : it->second;
  }

  long long size() const {
    return total_count;
  }

  bool empty() const {
    return total_count == 0;
  }

  Hash128 get_hash() const {
    return current_hash;
  }

  uint64_t get64() const {
    return current_hash.get64();
  }

  void clear() {
    counts.clear();
    current_hash = Hash128(0, 0);
    total_count = 0;
  }
};

// ============================================================================
// 5. ZobristGrid (2次元盤面・ゲーム木・グリッド探索用状態ハッシュ)
// ============================================================================
struct ZobristGrid {
  int h, w, num_states;
  vector<vector<int>> grid;
  vector<vector<vector<Hash128>>> table;
  Hash128 current_hash;

  ZobristGrid(int h, int w, int num_states = 2)
      : h(h), w(w), num_states(num_states), grid(h, vector<int>(w, 0)), current_hash(0, 0) {
    table.resize(h, vector<vector<Hash128>>(w, vector<Hash128>(num_states)));
    for (int r = 0; r < h; ++r) {
      for (int c = 0; c < w; ++c) {
        for (int v = 0; v < num_states; ++v) {
          uint64_t key = ((uint64_t)r << 32) ^ ((uint64_t)c << 16) ^ (uint64_t)v;
          table[r][c][v] = zobrist_hash_value(key);
        }
        current_hash ^= table[r][c][0];
      }
    }
  }

  // (r, c) の値を new_val に更新 (O(1))
  void set(int r, int c, int new_val) {
    assert(0 <= r && r < h && 0 <= c && c < w);
    assert(0 <= new_val && new_val < num_states);
    int old_val = grid[r][c];
    if (old_val == new_val) return;
    grid[r][c] = new_val;
    current_hash ^= table[r][c][old_val];
    current_hash ^= table[r][c][new_val];
  }

  // 2つのマス (r1, c1) と (r2, c2) の値をスワップ (15パズル等) (O(1))
  void swap_cells(int r1, int c1, int r2, int c2) {
    if (r1 == r2 && c1 == c2) return;
    int v1 = grid[r1][c1];
    int v2 = grid[r2][c2];
    set(r1, c1, v2);
    set(r2, c2, v1);
  }

  int get(int r, int c) const {
    assert(0 <= r && r < h && 0 <= c && c < w);
    return grid[r][c];
  }

  Hash128 get_hash() const {
    return current_hash;
  }

  uint64_t get64() const {
    return current_hash.get64();
  }
};
```

</details>

#### IntervalSet / IntervalMap (区間を set で管理するテク・mex・Chtholly Tree)
互いに交差しない閉区間 $[l, r]$ の集合を `std::set` で管理し、区間の追加・削除・重複統合（マージ）・被覆判定・要素数集計・mex（最小未被覆値検索）を高速に行うデータ構造です。
また、区間に値を割り当てて区間更新（区間代入）と走査を行う **Chtholly Tree (Old Driver Tree)** としての `IntervalMap` も併せて提供しています。

- **ファイル**: `mylib/IntervalSet.hpp`
- **主要クラス**:
  - `IntervalSet<T>`: 互いに素な区間集合の管理（デフォルト型: `long long`）
  - `IntervalMap<T, V>`: 区間に値・色を割り当てる Chtholly Tree（デフォルト型: `long long, long long`）
- **主な機能**:
  - `insert(l, r)`: 区間 $[l, r]$ を追加し、交差・隣接区間を自動結合。新たに被覆された要素数の差分を返却（ならし $O(\log N)$）
  - `erase(l, r)`: 区間 $[l, r]$ を削除し、必要に応じて既存区間を切り分け。削除された要素数の差分を返却（ならし $O(\log N)$）
  - `mex(x)`: $x$ 以上の最小の「どの区間にも含まれていない（未被覆の）」整数を取得（$O(\log N)$）
  - `prev_absent(x)`: $x$ 以下の最大の「どの区間にも含まれていない」整数を取得（$O(\log N)$）
  - `contains(x)` / `contains(l, r)`: 点または区間が完全に被覆されているか判定（$O(\log N)$）
  - `intersects(l, r)`: 区間が既存の区間と一部でも交差するか判定（$O(\log N)$）
  - `get(x)`: 点 $x$ を含む区間 $[l, r]$ を `std::optional` で取得（$O(\log N)$）
  - `covered_length()`: 被覆されている整数の総数（$O(1)$）
  - **コールバック機能 (drken式)**:
    - 可逆操作用: `insert(l, r, on_add, on_erase)` / `erase(l, r, on_add, on_erase)`
    - 新規・削除差分のみ用: `insert_strictly_new(l, r, on_new)` / `erase_strictly_removed(l, r, on_removed)`
  - `IntervalMap`: `split(x)`, `assign(l, r, val)`（ならし $O(\log N)$）, `get(x)`, `for_each(l, r, fn)`
- **計算量**:
  - 挿入・削除・区間代入: ならし $O(\log N)$（$N$ は管理されている区間数）
  - 被覆長・要素数取得: $O(1)$
  - 判定・検索・mex: $O(\log N)$

```cpp
#include "mylib/IntervalSet.hpp"

// 1. 基本的な区間管理とマージ
IntervalSet<long long> is;
is.insert(1, 3);
is.insert(5, 7);
is.insert(3, 5); // [1, 3], [3, 5], [5, 7] が [1, 7] に自動統合される
assert(is.size() == 1);
assert(is.covered_length() == 7);

// 2. 高速 mex 取得 (ABC228 D など)
IntervalSet<long long> used;
used.insert(0, 4);
assert(used.mex(0) == 5); // 0以上で未被覆の最小整数 -> 5
used.insert(5);
assert(used.mex(0) == 6);

// 3. 区間の削除
is.erase(2, 4); // [1, 7] から [2, 4] を削り、[1, 1] と [5, 7] に分割
assert(is.size() == 2);
assert(!is.contains(3));

// 4. コールバック (新規追加された部分のみ処理)
IntervalSet<long long> tracker;
tracker.insert(10, 20);
tracker.insert_strictly_new(15, 25, [](long long l, long long r) {
    // 実際に新しく被覆された [21, 25] のみ呼ばれる
    cout << "New interval: [" << l << ", " << r << "]\n";
});

// 5. IntervalMap (Chtholly Tree / 区間カラーリング)
IntervalMap<long long, int> cmap(0, 100, 0); // 初期区間 [0, 100] を色 0 で初期化
cmap.assign(10, 20, 1); // [10, 20] を色 1 に塗る
cmap.assign(15, 25, 2); // [15, 25] を色 2 に塗る
assert(cmap.get(12) == 1);
assert(cmap.get(18) == 2);
assert(cmap.get(26) == 0);
```

<details>
<summary><b>ソースコードを展開 (IntervalSet.hpp)</b></summary>

```cpp
#pragma once
#include <algorithm>
#include <cassert>
#include <functional>
#include <iostream>
#include <limits>
#include <optional>
#include <set>
#include <utility>
#include <vector>

using namespace std;

// ============================================================================
// 区間を set で管理するテク (Interval Set & Interval Map)
// ============================================================================
// 【概要】
// 互いに交差しない閉区間 [l, r] の集合を std::set で管理し、区間の追加・削除・
// 統合（マージ）・被覆判定・mex（最小未被覆値）検索を高速に行うデータ構造です。
//
// 【提供クラス】
// 1. IntervalSet<T>:
//    - 閉区間 [l, r] の集合を管理 (整数型 T, デフォルト long long)
//    - insert(l, r): 区間の追加。重複・隣接区間をマージし、被覆長の変化量を返す
//    - erase(l, r): 区間の削除。被覆部分を削り、必要に応じて区間を分割
//    - contains(x) / contains(l, r): 点または区間が完全に被覆されているか判定
//    - intersects(l, r): 区間と一部でも交差するか判定
//    - mex(x): x 以上の最小の「被覆されていない」整数を O(log N) で取得 (ABC228D等)
//    - prev_absent(x): x 以下の最大の「被覆されていない」整数を取得
//    - get(x): 点 x を含む区間 [l, r] を取得 (存在しない場合は nullopt)
//    - covered_length(): 被覆されている整数の総数 (O(1))
//    - size(): 独立した区間の個数 (O(1))
//    - コールバック付き insert / erase (drken式):
//        - del と add が逆操作である場合: on_add, on_erase を指定してマージ前後の区間を処理
//        - 新規追加/削除部分のみ処理したい場合: insert_strictly_new, erase_strictly_removed
//    - 隣接区間の自動結合 (merge_adjacent): true なら [1, 3] と [4, 6] を [1, 6] に統合
//
// 2. IntervalMap<T, V>: (Chtholly Tree / Old Driver Tree / 区間カラーリング)
//    - 区間 [l, r] に値（色や数値）を割り当てて管理
//    - assign(l, r, val): 区間 [l, r] の値を val に一括上書き (ならし O(log N))
//    - get(x): 点 x の値を取得
//    - for_each(l, r, fn): 区間 [l, r] 内の各連続成分に対して処理を実行
//
// 【計算量】
// - insert / erase / assign: ならし O(log N) (N は区間の個数)
// - contains / intersects / mex / get: O(log N)
// - covered_length / size / empty: O(1)
// ============================================================================

template <typename T = long long>
class IntervalSet {
public:
  using Interval = std::pair<T, T>;

private:
  std::set<Interval> st;
  T total_len = 0;
  bool merge_adj = true;

  static constexpr T INF = std::numeric_limits<T>::max();

public:
  // コンストラクタ
  // merge_adjacent: 隣接する区間 (例: [1, 2] と [3, 4]) をマージするかどうか (デフォルト: true)
  explicit IntervalSet(bool merge_adjacent = true) : merge_adj(merge_adjacent) {}

  // 状態取得
  bool empty() const { return st.empty(); }
  size_t size() const { return st.size(); }
  T covered_length() const { return total_len; }
  void clear() {
    st.clear();
    total_len = 0;
  }

  // イテレータ (区間 [l, r] の昇順)
  auto begin() const { return st.begin(); }
  auto end() const { return st.end(); }
  auto rbegin() const { return st.rbegin(); }
  auto rend() const { return st.rend(); }

  // 全区間のリストを取得
  std::vector<Interval> get_intervals() const {
    return std::vector<Interval>(st.begin(), st.end());
  }

  // --------------------------------------------------------------------------
  // 基本操作: insert (区間の追加)
  // --------------------------------------------------------------------------
  // [l, r] を追加し、交差または隣接する区間をマージする。
  // 戻り値: pair<最終的なマージ後区間 [L, R], 新たに被覆された要素数 (差分)>
  std::pair<Interval, T> insert(T l, T r) {
    if (l > r) return {{l, r}, 0};

    auto it = st.upper_bound({l, INF});
    if (it != st.begin()) {
      auto pit = std::prev(it);
      if (pit->second + (merge_adj ? 1 : 0) >= l) {
        it = pit;
      }
    }

    T nl = l, nr = r;
    T removed_len = 0;

    while (it != st.end() && it->first <= r + (merge_adj ? 1 : 0)) {
      nl = std::min(nl, it->first);
      nr = std::max(nr, it->second);
      removed_len += (it->second - it->first + 1);
      it = st.erase(it);
    }

    st.insert({nl, nr});
    T added_len = (nr - nl + 1) - removed_len;
    total_len += added_len;
    return {{nl, nr}, added_len};
  }

  // 単一の点 x を追加
  std::pair<Interval, T> insert(T x) {
    return insert(x, x);
  }

  // --------------------------------------------------------------------------
  // 基本操作: erase (区間の削除)
  // --------------------------------------------------------------------------
  // [l, r] を集合から削除する（被覆部分を削り、必要に応じて区間を分割）。
  // 戻り値: 実際に削除された要素数
  T erase(T l, T r) {
    if (l > r || st.empty()) return 0;

    auto it = st.upper_bound({l, INF});
    if (it != st.begin()) {
      auto pit = std::prev(it);
      if (pit->second >= l) {
        it = pit;
      }
    }

    T prev_total = total_len;
    std::vector<Interval> to_readd;

    while (it != st.end() && it->first <= r) {
      T il = it->first;
      T ir = it->second;
      total_len -= (ir - il + 1);
      it = st.erase(it);

      if (il < l) {
        to_readd.push_back({il, l - 1});
      }
      if (ir > r) {
        to_readd.push_back({r + 1, ir});
      }
    }

    for (const auto &iv : to_readd) {
      st.insert(iv);
      total_len += (iv.second - iv.first + 1);
    }

    return prev_total - total_len;
  }

  // 単一の点 x を削除
  T erase(T x) {
    return erase(x, x);
  }

  // --------------------------------------------------------------------------
  // 判定・クエリ操作
  // --------------------------------------------------------------------------
  // 点 x がいずれかの区間に含まれているか
  bool contains(T x) const {
    auto it = st.upper_bound({x, INF});
    if (it == st.begin()) return false;
    --it;
    return it->first <= x && x <= it->second;
  }

  // 区間 [l, r] 全体が単一の区間に完全に含まれているか
  bool contains(T l, T r) const {
    if (l > r) return true;
    auto it = st.upper_bound({l, INF});
    if (it == st.begin()) return false;
    --it;
    return it->first <= l && r <= it->second;
  }

  // 区間 [l, r] が既存のいずれかの区間と一部でも交差しているか
  bool intersects(T l, T r) const {
    if (l > r || st.empty()) return false;
    auto it = st.upper_bound({l, INF});
    if (it != st.begin()) {
      auto pit = std::prev(it);
      if (pit->second >= l) return true;
    }
    return (it != st.end() && it->first <= r);
  }

  // 点 x を含む区間 [l, r] を取得 (含まれていなければ nullopt)
  std::optional<Interval> get(T x) const {
    auto it = st.upper_bound({x, INF});
    if (it == st.begin()) return std::nullopt;
    --it;
    if (it->first <= x && x <= it->second) return *it;
    return std::nullopt;
  }

  // 点 x 以上の最小の「被覆されていない」整数を取得 (mex)
  // 【用途】ABC228D (Linear Probing), ゲーム木の mex 遷移, 重複なし採番など
  T mex(T x = 0) const {
    auto it = st.upper_bound({x, INF});
    if (it == st.begin()) return x;
    --it;
    if (it->first <= x && x <= it->second) {
      return it->second + 1;
    }
    return x;
  }

  // 点 x 以下の最大の「被覆されていない」整数を取得
  T prev_absent(T x) const {
    auto it = st.upper_bound({x, INF});
    if (it == st.begin()) return x;
    --it;
    if (it->first <= x && x <= it->second) {
      return it->first - 1;
    }
    return x;
  }

  // --------------------------------------------------------------------------
  // コールバック対応 insert / erase (drken 式テクニック 1)
  // --------------------------------------------------------------------------
  // 区間の追加と削除が互いに可逆（逆操作可能）な場合に、
  // 削除された各区間に対して on_erase(l, r)、
  // 最終的に追加された区間に on_add(L, R) を呼び出します。
  template <typename OnAdd, typename OnErase>
  Interval insert(T l, T r, OnAdd on_add, OnErase on_erase) {
    if (l > r) return {l, r};

    auto it = st.upper_bound({l, INF});
    if (it != st.begin()) {
      auto pit = std::prev(it);
      if (pit->second + (merge_adj ? 1 : 0) >= l) {
        it = pit;
      }
    }

    T nl = l, nr = r;
    T removed_len = 0;

    while (it != st.end() && it->first <= r + (merge_adj ? 1 : 0)) {
      nl = std::min(nl, it->first);
      nr = std::max(nr, it->second);
      removed_len += (it->second - it->first + 1);
      on_erase(it->first, it->second);
      it = st.erase(it);
    }

    st.insert({nl, nr});
    total_len += ((nr - nl + 1) - removed_len);
    on_add(nl, nr);
    return {nl, nr};
  }

  template <typename OnAdd, typename OnErase>
  void erase(T l, T r, OnAdd on_add, OnErase on_erase) {
    if (l > r || st.empty()) return;

    auto it = st.upper_bound({l, INF});
    if (it != st.begin()) {
      auto pit = std::prev(it);
      if (pit->second >= l) {
        it = pit;
      }
    }

    std::vector<Interval> to_readd;

    while (it != st.end() && it->first <= r) {
      T il = it->first;
      T ir = it->second;
      total_len -= (ir - il + 1);
      on_erase(il, ir);
      it = st.erase(it);

      if (il < l) {
        to_readd.push_back({il, l - 1});
      }
      if (ir > r) {
        to_readd.push_back({r + 1, ir});
      }
    }

    for (const auto &iv : to_readd) {
      st.insert(iv);
      total_len += (iv.second - iv.first + 1);
      on_add(iv.first, iv.second);
    }
  }

  // --------------------------------------------------------------------------
  // 新規追加 / 削除差分コールバック (drken 式テクニック 2)
  // --------------------------------------------------------------------------
  // 「純粋に新しく被覆された区間」のみに対して on_new_interval(sub_l, sub_r) を実行
  template <typename OnNew>
  Interval insert_strictly_new(T l, T r, OnNew on_new_interval) {
    if (l > r) return {l, r};

    // [l, r] 内で未被覆だった部分を探索
    T cur = l;
    while (cur <= r) {
      auto it = st.upper_bound({cur, INF});
      if (it != st.begin()) {
        auto pit = std::prev(it);
        if (pit->second >= cur) {
          cur = pit->second + 1;
          continue;
        }
      }
      // cur は未被覆
      T nxt = r;
      if (it != st.end()) {
        nxt = std::min(r, it->first - 1);
      }
      if (cur <= nxt) {
        on_new_interval(cur, nxt);
        cur = nxt + 1;
      }
    }

    // 集合へのマージ追加
    return insert(l, r).first;
  }

  // 「純粋に削除された区間」のみに対して on_removed_interval(sub_l, sub_r) を実行
  template <typename OnRemoved>
  void erase_strictly_removed(T l, T r, OnRemoved on_removed_interval) {
    if (l > r || st.empty()) return;

    auto it = st.upper_bound({l, INF});
    if (it != st.begin()) {
      auto pit = std::prev(it);
      if (pit->second >= l) {
        it = pit;
      }
    }

    while (it != st.end() && it->first <= r) {
      T subl = std::max(l, it->first);
      T subr = std::min(r, it->second);
      if (subl <= subr) {
        on_removed_interval(subl, subr);
      }
      ++it;
    }

    erase(l, r);
  }
};

// ============================================================================
// IntervalMap (Chtholly Tree / Old Driver Tree)
// ============================================================================
// 区間 [l, r] に任意の値（色や数値）を割り当てて管理するデータ構造
template <typename T = long long, typename V = long long>
class IntervalMap {
public:
  struct Node {
    T l, r;
    mutable V val;
    bool operator<(const Node &rhs) const {
      return l < rhs.l;
    }
  };

  using SetIterator = typename std::set<Node>::iterator;

private:
  std::set<Node> st;

public:
  IntervalMap() {}

  // 初期区間 [l, r] を初期値 val で構築
  IntervalMap(T l, T r, V val) {
    st.insert({l, r, val});
  }

  bool empty() const { return st.empty(); }
  size_t size() const { return st.size(); }
  void clear() { st.clear(); }

  auto begin() const { return st.begin(); }
  auto end() const { return st.end(); }

  // 点 x で区間を分割し、[l, x-1] と [x, r] に切り分ける
  // 戻り値: [x, r] を指すイテレータ
  SetIterator split(T x) {
    auto it = st.upper_bound({x, 0, V()});
    if (it != st.begin()) {
      --it;
      if (it->l <= x && x <= it->r) {
        if (it->l == x) return it;
        T l = it->l, r = it->r;
        V v = it->val;
        st.erase(it);
        st.insert({l, x - 1, v});
        return st.insert({x, r, v}).first;
      }
    }
    return st.end();
  }

  // 区間 [l, r] の値を一括して val に更新する (ならし O(log N))
  void assign(T l, T r, V val) {
    if (l > r) return;
    auto itr = split(r + 1);
    auto itl = split(l);
    st.erase(itl, itr);
    st.insert({l, r, val});
  }

  // 点 x の値を取得
  V get(T x) const {
    auto it = st.upper_bound({x, 0, V()});
    assert(it != st.begin());
    --it;
    assert(it->l <= x && x <= it->r);
    return it->val;
  }

  // 区間 [l, r] に含まれる各連続部分区間に対して fn(sub_l, sub_r, val) を実行
  template <typename Func>
  void for_each(T l, T r, Func fn) {
    if (l > r) return;
    auto itr = split(r + 1);
    auto itl = split(l);
    for (auto it = itl; it != itr; ++it) {
      fn(it->l, it->r, it->val);
    }
  }
};

using IntervalSetLL = IntervalSet<long long>;
using IntervalMapLL = IntervalMap<long long, long long>;

```

</details>

#### MultiDimensionalCumulativeSum (3次元以上の多次元累積和・多次元いもす法)
3次元以上の高次元空間（$D \ge 3$）に対する**累積和（Prefix Sum）**および**いもす法（Imos Method）**の総合ライブラリです。
2次元以下の累積和・いもす法と異なり、高次元では手動の多重ループや包除原理の符号管理が極めて複雑でバグの温床となるため、任意の $D \ge 3$ 次元に対して軸ごとの走査構築と $O(2^D)$ 包除原理クエリを安全かつ高速に実行できます。

- **ファイル**: `mylib/MultiDimensionalCumulativeSum.hpp` (または `mylib/CumulativeSum.hpp`, `mylib/PrefixSum.hpp`)
- **提供クラス**:
  1. **静的一点加算・超直方体区間和取得 (Prefix Sum)**:
     - `MultiDimensionalPrefixSum<T, D = 3>`: テンプレート固定次元 $D$（$D \ge 3$）
     - `DynamicPrefixSumND<T>`: 実行時に動的に次元数を指定できるクラス（$D \ge 3$）
     - `PrefixSum3D<T>`: 座標配列を作らず `(x, y, z)` で直感的に呼べる 3次元専用ラッパー
  2. **静的区間更新・一点取得 (Imos Method)**:
     - `MultiDimensionalImos<T, D = 3>`: 超直方体への一括加算 $\to$ `build()` $\to$ 各マス最終値取得（$D \ge 3$）
     - `DynamicImosND<T>`: 実行時次元指定版（$D \ge 3$）
     - `Imos3D<T>`: 3次元専用いもす法ラッパー
- **計算量**:
  - **多次元累積和**: 構築 $O(D \cdot \prod N_k)$、超直方体区間和クエリ $O(2^D)$、1点取得 $O(1)$
  - **多次元いもす法**: 超直方体加算 $O(2^D)$、構築 $O(D \cdot \prod N_k)$、1点取得 $O(1)$

```cpp
#include "mylib/MultiDimensionalCumulativeSum.hpp"

// -------------------------------------------------------------
// 1. 3次元累積和 (PrefixSum3D) - 直方体領域の区間和
// -------------------------------------------------------------
PrefixSum3D<long long> ps3(3, 4, 5);
ps3.add(1, 2, 3, 100);
ps3.build(); // 各軸ごとに O(XYZ) で一括累積
assert(ps3.sum(0, 0, 0, 3, 4, 5) == 100);
assert(ps3.sum(1, 2, 3, 2, 3, 4) == 100);
assert(ps3.get(1, 2, 3) == 100);

// -------------------------------------------------------------
// 2. 3次元いもす法 (Imos3D) - 直方体領域への一括加算
// -------------------------------------------------------------
Imos3D<long long> imos3(4, 4, 4);
imos3.add(1, 1, 1, 3, 3, 3, 42); // [1, 3) x [1, 3) x [1, 3) に +42
imos3.build();
assert(imos3.get(1, 1, 1) == 42);
assert(imos3.get(2, 2, 2) == 42);
assert(imos3.get(0, 0, 0) == 0);

// -------------------------------------------------------------
// 3. 4次元以上の超空間累積和 (MultiDimensionalPrefixSum)
// -------------------------------------------------------------
MultiDimensionalPrefixSum<long long, 4> ps4({2, 3, 2, 3});
ps4.add({0, 1, 0, 1}, 55);
ps4.build();
assert(ps4.sum({0, 0, 0, 0}, {2, 3, 2, 3}) == 55);
assert(ps4.sum({0, 1, 0, 1}, {1, 2, 1, 2}) == 55);

// -------------------------------------------------------------
// 4. 実行時任意多次元いもす法 (DynamicImosND)
// -------------------------------------------------------------
DynamicImosND<long long> dimos({3, 3, 3});
dimos.add({1, 1, 1}, {3, 3, 3}, 99);
dimos.build();
assert(dimos.get({1, 1, 1}) == 99);
```

<details>
<summary><b>ソースコードを展開 (MultiDimensionalCumulativeSum.hpp)</b></summary>

```cpp
#pragma once
#include <algorithm>
#include <array>
#include <cassert>
#include <iostream>
#include <numeric>
#include <vector>

using namespace std;

// ============================================================================
// 多次元累積和 & 多次元いもす法 (3次元以上 / Multi-Dimensional Prefix Sum & Imos)
// ============================================================================
// 【概要】
// 3次元以上の空間（D >= 3）に対する累積和（Prefix Sum）およびいもす法（Imos Method）
// を提供します。
//
// 【提供クラス】
// 1. 静的一点加算・超直方体区間和取得 (Prefix Sum):
//    - MultiDimensionalPrefixSum<T, D = 3>: テンプレート次元 D (D >= 3)
//      各軸ごとの走査構築 O(D * prod N_k) -> 包除原理による超直方体区間和取得 O(2^D)
//    - DynamicPrefixSumND<T>: 実行時に次元数を指定できる動的次元版 (D >= 3)
//    - PrefixSum3D<T>: 座標配列を作らず (x, y, z) で直接呼べる 3次元専用ラッパー
//
// 2. 静的区間更新・一点取得 (Imos Method):
//    - MultiDimensionalImos<T, D = 3>: テンプレート次元 D (D >= 3)
//      超直方体加算 O(2^D) -> 各軸ごとの走査構築 O(D * prod N_k) -> 各マス最終値取得 O(1)
//    - DynamicImosND<T>: 実行時次元指定版 (D >= 3)
//    - Imos3D<T>: 座標配列を作らず (x, y, z) で直接呼べる 3次元専用ラッパー
//
// ※すべての区間は 0-indexed 半開区間 [l, r) です。
//   超直方体: [l_0, r_0) x [l_1, r_1) x ... x [l_{D-1}, r_{D-1})
// ============================================================================

// ----------------------------------------------------------------------------
// 1. MultiDimensionalPrefixSum<T, D> (静的一点加算・超直方体区間和取得, D >= 3)
// ----------------------------------------------------------------------------
template <typename T = long long, size_t D = 3>
class MultiDimensionalPrefixSum {
  static_assert(D >= 3, "MultiDimensionalPrefixSum is intended for D >= 3.");

public:
  using Point = std::array<int, D>;

private:
  Point shape{};
  std::array<int, D + 1> stride{};
  std::vector<T> data;
  bool built = false;

  int flat_idx(const Point &p) const {
    int idx = 0;
    for (size_t k = 0; k < D; ++k) {
      idx += p[k] * stride[k + 1];
    }
    return idx;
  }

public:
  MultiDimensionalPrefixSum() {}

  explicit MultiDimensionalPrefixSum(const Point &shp) : shape(shp) {
    stride[D] = 1;
    for (int k = (int)D - 1; k >= 0; --k) {
      stride[k] = stride[k + 1] * (shape[k] + 1);
    }
    data.assign(stride[0], T(0));
  }

  MultiDimensionalPrefixSum(std::initializer_list<int> shp_list) {
    assert(shp_list.size() == D);
    size_t idx = 0;
    for (int s : shp_list) shape[idx++] = s;
    stride[D] = 1;
    for (int k = (int)D - 1; k >= 0; --k) {
      stride[k] = stride[k + 1] * (shape[k] + 1);
    }
    data.assign(stride[0], T(0));
  }

  // 点 p の値を val に設定 (build 前)
  void set(const Point &p, T val) {
    assert(!built);
    Point shifted;
    for (size_t k = 0; k < D; ++k) {
      assert(0 <= p[k] && p[k] < shape[k]);
      shifted[k] = p[k] + 1;
    }
    data[flat_idx(shifted)] = val;
  }

  // 点 p の値に val を加算 (build 前)
  void add(const Point &p, T val) {
    assert(!built);
    Point shifted;
    for (size_t k = 0; k < D; ++k) {
      assert(0 <= p[k] && p[k] < shape[k]);
      shifted[k] = p[k] + 1;
    }
    data[flat_idx(shifted)] += val;
  }

  // 各軸ごとに累積和を走査計算 (O(D * prod N_k))
  void build() {
    assert(!built);
    built = true;
    for (size_t dim = 0; dim < D; ++dim) {
      int step = stride[dim + 1];
      int outer_count = stride[0] / stride[dim];
      int dim_len = shape[dim] + 1;
      for (int outer = 0; outer < outer_count; ++outer) {
        int base = outer * stride[dim];
        for (int coord = 1; coord < dim_len; ++coord) {
          int src = base + (coord - 1) * step;
          int dst = base + coord * step;
          for (int inner = 0; inner < step; ++inner) {
            data[dst + inner] += data[src + inner];
          }
        }
      }
    }
  }

  // 原点から点 r までの半開区間 [0, r_0) x ... x [0, r_{D-1}) の総和 (O(1))
  T prefix_sum(const Point &r) const {
    assert(built);
    Point shifted;
    for (size_t k = 0; k < D; ++k) {
      assert(0 <= r[k] && r[k] <= shape[k]);
      shifted[k] = r[k];
    }
    return data[flat_idx(shifted)];
  }

  // 超直方体 [l_0, r_0) x ... x [l_{D-1}, r_{D-1}) の区間和 (包除原理により O(2^D))
  T sum(const Point &l, const Point &r) const {
    assert(built);
    for (size_t k = 0; k < D; ++k) {
      if (l[k] >= r[k]) return T(0);
      assert(0 <= l[k] && r[k] <= shape[k]);
    }
    T res = 0;
    for (int mask = 0; mask < (1 << D); ++mask) {
      Point coords;
      int popcount = 0;
      for (size_t k = 0; k < D; ++k) {
        if (mask & (1 << k)) {
          coords[k] = l[k];
          popcount++;
        } else {
          coords[k] = r[k];
        }
      }
      T val = data[flat_idx(coords)];
      if (popcount & 1) res -= val;
      else res += val;
    }
    return res;
  }

  // 点 p の元の値を取得 (O(2^D))
  T get(const Point &p) const {
    Point r = p;
    for (size_t k = 0; k < D; ++k) r[k]++;
    return sum(p, r);
  }

  // 全領域の総和 (O(1))
  T all_sum() const {
    return prefix_sum(shape);
  }

  const Point &get_shape() const { return shape; }
};

// ----------------------------------------------------------------------------
// 2. MultiDimensionalImos<T, D> (静的区間更新・一点取得, D >= 3)
// ----------------------------------------------------------------------------
template <typename T = long long, size_t D = 3>
class MultiDimensionalImos {
  static_assert(D >= 3, "MultiDimensionalImos is intended for D >= 3.");

public:
  using Point = std::array<int, D>;

private:
  Point shape{};
  std::array<int, D + 1> stride{};
  std::vector<T> diff;
  bool built = false;

  int flat_idx(const Point &p) const {
    int idx = 0;
    for (size_t k = 0; k < D; ++k) {
      idx += p[k] * stride[k + 1];
    }
    return idx;
  }

public:
  MultiDimensionalImos() {}

  explicit MultiDimensionalImos(const Point &shp) : shape(shp) {
    stride[D] = 1;
    for (int k = (int)D - 1; k >= 0; --k) {
      stride[k] = stride[k + 1] * (shape[k] + 1);
    }
    diff.assign(stride[0], T(0));
  }

  MultiDimensionalImos(std::initializer_list<int> shp_list) {
    assert(shp_list.size() == D);
    size_t idx = 0;
    for (int s : shp_list) shape[idx++] = s;
    stride[D] = 1;
    for (int k = (int)D - 1; k >= 0; --k) {
      stride[k] = stride[k + 1] * (shape[k] + 1);
    }
    diff.assign(stride[0], T(0));
  }

  // 超直方体 [l_0, r_0) x ... x [l_{D-1}, r_{D-1}) に val を加算 (O(2^D))
  void add(const Point &l, const Point &r, T val) {
    assert(!built);
    for (size_t k = 0; k < D; ++k) {
      if (l[k] >= r[k]) return;
      assert(0 <= l[k] && r[k] <= shape[k]);
    }
    for (int mask = 0; mask < (1 << D); ++mask) {
      Point coords;
      int popcount = 0;
      for (size_t k = 0; k < D; ++k) {
        if (mask & (1 << k)) {
          coords[k] = r[k];
          popcount++;
        } else {
          coords[k] = l[k];
        }
      }
      T delta = (popcount & 1) ? -val : val;
      diff[flat_idx(coords)] += delta;
    }
  }

  // 各軸ごとに累積和を走査計算して各点の最終値を確定 (O(D * prod N_k))
  void build() {
    assert(!built);
    built = true;
    for (size_t dim = 0; dim < D; ++dim) {
      int step = stride[dim + 1];
      int outer_count = stride[0] / stride[dim];
      int dim_len = shape[dim] + 1;
      for (int outer = 0; outer < outer_count; ++outer) {
        int base = outer * stride[dim];
        for (int coord = 1; coord < dim_len; ++coord) {
          int src = base + (coord - 1) * step;
          int dst = base + coord * step;
          for (int inner = 0; inner < step; ++inner) {
            diff[dst + inner] += diff[src + inner];
          }
        }
      }
    }
  }

  // 点 p の最終的な加算結果を取得 (O(1))
  T get(const Point &p) const {
    assert(built);
    for (size_t k = 0; k < D; ++k) {
      assert(0 <= p[k] && p[k] < shape[k]);
    }
    return diff[flat_idx(p)];
  }

  const Point &get_shape() const { return shape; }
};

// ----------------------------------------------------------------------------
// 3. DynamicPrefixSumND<T> & DynamicImosND<T> (実行時任意多次元版, D >= 3)
// ----------------------------------------------------------------------------
template <typename T = long long>
class DynamicPrefixSumND {
private:
  int D = 0;
  std::vector<int> shape;
  std::vector<int> stride;
  std::vector<T> data;
  bool built = false;

  int flat_idx(const std::vector<int> &p) const {
    int idx = 0;
    for (int k = 0; k < D; ++k) {
      idx += p[k] * stride[k + 1];
    }
    return idx;
  }

public:
  DynamicPrefixSumND() {}
  explicit DynamicPrefixSumND(const std::vector<int> &shp) : shape(shp) {
    D = (int)shape.size();
    assert(D >= 3 && "DynamicPrefixSumND is intended for D >= 3.");
    stride.assign(D + 1, 1);
    for (int k = D - 1; k >= 0; --k) {
      stride[k] = stride[k + 1] * (shape[k] + 1);
    }
    data.assign(stride[0], T(0));
  }

  void add(const std::vector<int> &p, T val) {
    assert(!built);
    assert((int)p.size() == D);
    std::vector<int> shifted(D);
    for (int k = 0; k < D; ++k) {
      assert(0 <= p[k] && p[k] < shape[k]);
      shifted[k] = p[k] + 1;
    }
    data[flat_idx(shifted)] += val;
  }

  void build() {
    assert(!built);
    built = true;
    for (int dim = 0; dim < D; ++dim) {
      int step = stride[dim + 1];
      int outer_count = stride[0] / stride[dim];
      int dim_len = shape[dim] + 1;
      for (int outer = 0; outer < outer_count; ++outer) {
        int base = outer * stride[dim];
        for (int coord = 1; coord < dim_len; ++coord) {
          int src = base + (coord - 1) * step;
          int dst = base + coord * step;
          for (int inner = 0; inner < step; ++inner) {
            data[dst + inner] += data[src + inner];
          }
        }
      }
    }
  }

  T sum(const std::vector<int> &l, const std::vector<int> &r) const {
    assert(built);
    assert((int)l.size() == D && (int)r.size() == D);
    for (int k = 0; k < D; ++k) {
      if (l[k] >= r[k]) return T(0);
      assert(0 <= l[k] && r[k] <= shape[k]);
    }
    T res = 0;
    for (int mask = 0; mask < (1 << D); ++mask) {
      std::vector<int> coords(D);
      int popcount = 0;
      for (int k = 0; k < D; ++k) {
        if (mask & (1 << k)) {
          coords[k] = l[k];
          popcount++;
        } else {
          coords[k] = r[k];
        }
      }
      T val = data[flat_idx(coords)];
      if (popcount & 1) res -= val;
      else res += val;
    }
    return res;
  }
};

template <typename T = long long>
class DynamicImosND {
private:
  int D = 0;
  std::vector<int> shape;
  std::vector<int> stride;
  std::vector<T> diff;
  bool built = false;

  int flat_idx(const std::vector<int> &p) const {
    int idx = 0;
    for (int k = 0; k < D; ++k) {
      idx += p[k] * stride[k + 1];
    }
    return idx;
  }

public:
  DynamicImosND() {}
  explicit DynamicImosND(const std::vector<int> &shp) : shape(shp) {
    D = (int)shape.size();
    assert(D >= 3 && "DynamicImosND is intended for D >= 3.");
    stride.assign(D + 1, 1);
    for (int k = D - 1; k >= 0; --k) {
      stride[k] = stride[k + 1] * (shape[k] + 1);
    }
    diff.assign(stride[0], T(0));
  }

  void add(const std::vector<int> &l, const std::vector<int> &r, T val) {
    assert(!built);
    assert((int)l.size() == D && (int)r.size() == D);
    for (int k = 0; k < D; ++k) {
      if (l[k] >= r[k]) return;
      assert(0 <= l[k] && r[k] <= shape[k]);
    }
    for (int mask = 0; mask < (1 << D); ++mask) {
      std::vector<int> coords(D);
      int popcount = 0;
      for (int k = 0; k < D; ++k) {
        if (mask & (1 << k)) {
          coords[k] = r[k];
          popcount++;
        } else {
          coords[k] = l[k];
        }
      }
      T delta = (popcount & 1) ? -val : val;
      diff[flat_idx(coords)] += delta;
    }
  }

  void build() {
    assert(!built);
    built = true;
    for (int dim = 0; dim < D; ++dim) {
      int step = stride[dim + 1];
      int outer_count = stride[0] / stride[dim];
      int dim_len = shape[dim] + 1;
      for (int outer = 0; outer < outer_count; ++outer) {
        int base = outer * stride[dim];
        for (int coord = 1; coord < dim_len; ++coord) {
          int src = base + (coord - 1) * step;
          int dst = base + coord * step;
          for (int inner = 0; inner < step; ++inner) {
            diff[dst + inner] += diff[src + inner];
          }
        }
      }
    }
  }

  T get(const std::vector<int> &p) const {
    assert(built);
    assert((int)p.size() == D);
    for (int k = 0; k < D; ++k) {
      assert(0 <= p[k] && p[k] < shape[k]);
    }
    return diff[flat_idx(p)];
  }
};

// ============================================================================
// 4. 3次元コンビニエンスラッパー (3D Wrappers)
// ============================================================================
template <typename T = long long>
class PrefixSum3D {
private:
  MultiDimensionalPrefixSum<T, 3> ps;
  int X = 0, Y = 0, Z = 0;

public:
  PrefixSum3D() {}
  PrefixSum3D(int x, int y, int z) : ps({x, y, z}), X(x), Y(y), Z(z) {}

  void set(int x, int y, int z, T val) { ps.set({x, y, z}, val); }
  void add(int x, int y, int z, T val) { ps.add({x, y, z}, val); }
  void build() { ps.build(); }

  // 直方体 [x1, x2) x [y1, y2) x [z1, z2) の総和 (O(1))
  T sum(int x1, int y1, int z1, int x2, int y2, int z2) const {
    return ps.sum({x1, y1, z1}, {x2, y2, z2});
  }

  // プレフィックス [0, x) x [0, y) x [0, z) の総和 (O(1))
  T prefix_sum(int x, int y, int z) const {
    return ps.prefix_sum({x, y, z});
  }

  // 点 (x, y, z) の値を取得 (O(1))
  T get(int x, int y, int z) const {
    return ps.get({x, y, z});
  }

  T all_sum() const { return ps.all_sum(); }
  int size_x() const { return X; }
  int size_y() const { return Y; }
  int size_z() const { return Z; }
};

template <typename T = long long>
class Imos3D {
private:
  MultiDimensionalImos<T, 3> imos;
  int X = 0, Y = 0, Z = 0;

public:
  Imos3D() {}
  Imos3D(int x, int y, int z) : imos({x, y, z}), X(x), Y(y), Z(z) {}

  // 直方体 [x1, x2) x [y1, y2) x [z1, z2) に val を加算 (O(1))
  void add(int x1, int y1, int z1, int x2, int y2, int z2, T val) {
    imos.add({x1, y1, z1}, {x2, y2, z2}, val);
  }

  // 累積和を計算して各マスの値を確定 (O(XYZ))
  void build() { imos.build(); }

  // 点 (x, y, z) の値を取得 (O(1))
  T get(int x, int y, int z) const {
    return imos.get({x, y, z});
  }

  int size_x() const { return X; }
  int size_y() const { return Y; }
  int size_z() const { return Z; }
};

// 汎用エイリアス
template <typename T = long long, size_t D = 3>
using PrefixSumND = MultiDimensionalPrefixSum<T, D>;

template <typename T = long long, size_t D = 3>
using ImosND = MultiDimensionalImos<T, D>;

```

</details>

---

#### MergeTechnique (マージテク・Small to Large・DSU on Tree)
「小さい方の集合を大きい方の集合へ移す (`swap`)」ことで全体の計算量を $O(N \log N)$ に抑えるマージテクのライブラリです。コンテナの汎用マージ関数、`O(1)` 代表元参照可能な要素列付き Union-Find (`SmallToLargeDSU`)、木上の省メモリ部分木クエリエンジン (`TreeMerge` / Sack) を提供します。
- **ファイル**: `mylib/MergeTechnique.hpp`
- **計算量**: 全体 $O(N \log N)$ 〜 $O(N \log^2 N)$

```cpp
#include "mylib/MergeTechnique.hpp"

// 1. クエリによる集合マージ (要素列維持 + O(1) 代表元参照)
SmallToLargeDSU dsu(n);
dsu.merge(u, v, [&](int x, int new_leader, int old_leader) {
    // 移動する要素ごとの追加処理
});
for (int elem : dsu.members(u)) { /* u が属する集合の全要素 */ }

// 2. set / vector / map 等の Small-to-Large マージ
set<int> a, b;
merge_small_to_large(a, b);
map<int, long long> mp1, mp2;
merge_map_small_to_large(mp1, mp2); // 同一キーは値を合算 (+=)

// 3. 木上の部分木クエリ (DSU on Tree / Sack)
TreeMerge tm(n);
tm.add_edge(u, v);
tm.run(0, add, remove, answer); // answer(u) 時点で部分木 u の全要素のみが反映済み
```

<details>
<summary><b>ソースコードを展開 (MergeTechnique.hpp)</b></summary>

```cpp
#pragma once
#include <algorithm>
#include <cassert>
#include <iterator>
#include <type_traits>
#include <utility>
#include <vector>

using namespace std;

// ============================================================================
// マージテク / Small to Large (MergeTechnique)
// ============================================================================
// 「小さい方の集合を大きい方の集合へ移す (必要なら swap する)」ことで、
// 要素の移動回数を 1 要素あたり O(log N) 回、全体 O(N log N) に抑えるテクニック集。
//
// 【主な機能】
// 1. merge_small_to_large(dst, src):
//    - set / multiset / unordered_set / vector / deque を高速マージして src を空にする
// 2. merge_map_small_to_large(dst, src, combine):
//    - map / unordered_map のキーごとマージ (既定は += で値合算)
// 3. SmallToLargeDSU:
//    - クエリでの集合マージを O(N log N) で管理 (各集合の要素列・O(1)代表元取得・移動コールバック)
// 4. TreeMerge (DSU on Tree / Sack):
//    - 部分木クエリを O(N log N) 回・省メモリ (O(N)) で解く木上マージフレームワーク
// ============================================================================

namespace merge_internal {

template <typename T, typename = void> struct has_push_back : false_type {};
template <typename T>
struct has_push_back<
    T, void_t<decltype(declval<T &>().push_back(declval<typename T::value_type>()))>>
    : true_type {};

template <typename T, typename = void> struct has_reserve : false_type {};
template <typename T>
struct has_reserve<T, void_t<decltype(declval<T &>().reserve(0))>> : true_type {};

template <typename T, typename = void> struct has_merge_method : false_type {};
template <typename T>
struct has_merge_method<T, void_t<decltype(declval<T &>().merge(declval<T &>()))>>
    : true_type {};

} // namespace merge_internal

// set / multiset / unordered_set / vector / deque の Small-to-Large マージ
// 小さい方を大きい方へ吸収し、dst に統合結果、src を空にする。
template <typename Container>
inline void merge_small_to_large(Container &dst, Container &src) {
  if (&dst == &src)
    return;
  if (dst.size() < src.size())
    swap(dst, src);
  if constexpr (merge_internal::has_push_back<Container>::value) {
    if constexpr (merge_internal::has_reserve<Container>::value) {
      dst.reserve(dst.size() + src.size());
    }
    for (auto &x : src) {
      dst.push_back(std::move(x));
    }
  } else if constexpr (merge_internal::has_merge_method<Container>::value) {
    dst.merge(src);
  } else {
    dst.insert(make_move_iterator(src.begin()), make_move_iterator(src.end()));
  }
  src.clear();
}

// map / unordered_map の Small-to-Large マージ (値結合関数 combine 指定可能)
template <typename Map, typename Combine>
inline void merge_map_small_to_large(Map &dst, Map &src, Combine combine) {
  if (&dst == &src)
    return;
  if (dst.size() < src.size())
    swap(dst, src);
  for (auto &kv : src) {
    auto it = dst.find(kv.first);
    if (it == dst.end()) {
      dst.emplace(kv.first, std::move(kv.second));
    } else {
      combine(it->second, kv.second);
    }
  }
  src.clear();
}

template <typename Map>
inline void merge_map_small_to_large(Map &dst, Map &src) {
  merge_map_small_to_large(
      dst, src, [](auto &a, const auto &b) { a += b; });
}

// ----------------------------------------------------------------------------
// クエリによる集合マージ (3.cpp スタイル / 要素列保持 + O(1) 代表元参照)
// ----------------------------------------------------------------------------
struct SmallToLargeDSU {
  int n;
  int num_groups_;
  vector<vector<int>> groups; // groups[leader(u)] に属する全要素
  vector<int> par;            // par[x]: 要素 x の現在の代表元 (常に O(1))

  explicit SmallToLargeDSU(int n = 0) : n(n), num_groups_(n), groups(n), par(n) {
    assert(n >= 0);
    for (int i = 0; i < n; ++i) {
      groups[i].push_back(i);
      par[i] = i;
    }
  }

  int leader(int u) const {
    assert(0 <= u && u < n);
    return par[u];
  }

  int root(int u) const { return leader(u); }

  bool same(int u, int v) const {
    assert(0 <= u && u < n && 0 <= v && v < n);
    return par[u] == par[v];
  }

  int size(int u) const {
    assert(0 <= u && u < n);
    return (int)groups[par[u]].size();
  }

  int count_groups() const { return num_groups_; }

  const vector<int> &members(int u) const {
    assert(0 <= u && u < n);
    return groups[par[u]];
  }

  // 集合併合時に移動する各要素 (elem, new_leader, old_leader) へコールバックしつつマージ
  template <typename OnMove>
  bool merge(int u, int v, OnMove on_move) {
    assert(0 <= u && u < n && 0 <= v && v < n);
    u = par[u];
    v = par[v];
    if (u == v)
      return false;
    if (groups[u].size() < groups[v].size())
      swap(u, v);
    groups[u].reserve(groups[u].size() + groups[v].size());
    for (int x : groups[v]) {
      on_move(x, u, v);
      groups[u].push_back(x);
      par[x] = u;
    }
    groups[v].clear();
    num_groups_--;
    return true;
  }

  bool merge(int u, int v) {
    return merge(u, v, [](int, int, int) {});
  }

  bool unite(int u, int v) { return merge(u, v); }
};

// ----------------------------------------------------------------------------
// 木上のマージテク (DSU on Tree / Sack) 汎用エンジン O(N log N)
// ----------------------------------------------------------------------------
// add(v)    : 頂点 v の寄与をグローバル状態へ追加
// remove(v) : 頂点 v の寄与をグローバル状態から削除
// answer(u) : 状態が「部分木 u の全頂点」のみを保持しているタイミングで呼ばれる
struct TreeMerge {
  int n;
  vector<vector<int>> g;

  explicit TreeMerge(int n = 0) : n(n), g(n) { assert(n >= 0); }

  void add_edge(int u, int v) {
    assert(0 <= u && u < n && 0 <= v && v < n);
    g[u].push_back(v);
    g[v].push_back(u);
  }

  template <typename Add, typename Remove, typename Answer>
  void run(int root, Add add, Remove remove, Answer answer) const {
    if (n == 0)
      return;
    assert(0 <= root && root < n);

    vector<int> sub(n, 1), heavy(n, -1), tin(n), tout(n), order(n);
    int timer = 0;
    auto dfs_sz = [&](auto &self, int u, int p) -> void {
      tin[u] = timer;
      order[timer++] = u;
      int max_sz = 0;
      for (int v : g[u]) {
        if (v == p)
          continue;
        self(self, v, u);
        sub[u] += sub[v];
        if (sub[v] > max_sz) {
          max_sz = sub[v];
          heavy[u] = v;
        }
      }
      tout[u] = timer;
    };
    dfs_sz(dfs_sz, root, -1);

    auto dfs = [&](auto &self, int u, int p, bool keep) -> void {
      for (int v : g[u]) {
        if (v != p && v != heavy[u]) {
          self(self, v, u, false);
        }
      }
      if (heavy[u] != -1) {
        self(self, heavy[u], u, true);
      }
      for (int v : g[u]) {
        if (v != p && v != heavy[u]) {
          for (int idx = tin[v]; idx < tout[v]; ++idx) {
            add(order[idx]);
          }
        }
      }
      add(u);
      answer(u);
      if (!keep) {
        for (int idx = tin[u]; idx < tout[u]; ++idx) {
          remove(order[idx]);
        }
      }
    };
    dfs(dfs, root, -1, false);
  }
};
```

</details>

---

#### MergeSortTree (マージソート木)
静的配列の各区間をソート済み配列および累積和として保持し、任意区間 `[l, r)` に対する値の範囲カウント・範囲総和・最小/最大・前後値・k 番目取得を行うデータ構造です。
- **ファイル**: `mylib/MergeSortTree.hpp`
- **計算量**:
  - 構築: $O(N \log N)$（空間 $O(N \log N)$）
  - 範囲カウント・範囲総和・前後値 (`count_*`, `sum_*`, `prev_*`, `next_*`): $O(\log^2 N)$
  - 区間全体の最小・最大・総和 (`min_value`, `max_value`, `sum_all`): $O(\log N)$
  - $k$ 番目取得 (`kth_smallest`, `kth_largest`): $O(\log^3 N)$

```cpp
#include "mylib/MergeSortTree.hpp"

vector<long long> a = {5, 1, 4, 1, 5, 9, 2, 6};
MergeSortTree<long long> mst(a);

int cnt = mst.count_range(1, 6, 2, 6);               // 2 <= a[i] < 6 in [1, 6)
long long s = mst.sum_less_equal(0, 8, 5);           // <= 5 の総和
auto [c, sum] = mst.count_and_sum_range(0, 8, 2, 7); // 範囲内の {個数, 総和}
auto nx = mst.next_or_equal(1, 7, 3);                // >= 3 の最小値 (optional)
long long kth = mst.kth_smallest(0, 8, 3);           // 0-indexed で 3 番目に小さい値
```

<details>
<summary><b>ソースコードを展開 (MergeSortTree.hpp)</b></summary>

```cpp
#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <optional>
#include <type_traits>
#include <utility>
#include <vector>

using namespace std;

// マージソート木 (Merge Sort Tree)
// 静的配列 A に対し、各ノードで区間をソート済み配列として保持するボトムアップ型セグメント木。
// 任意区間 [l, r) に対する値の範囲カウント・範囲総和・最小/最大・前後値・k番目取得を処理する。
//
// 構築: O(N log N) (空間: O(N log N))
// クエリ: 個数・和・前後値 O(log^2 N) / 区間全体最小・最大・総和 O(log N) / k番目 O(log^3 N)
// ※ 値の種類数や N が大きく k番目クエリを多用する場合は O(log N) で処理できる WaveletMatrix.hpp を推奨。
template <typename T = long long, typename SumT = long long>
struct MergeSortTree {
  static constexpr bool HAS_SUM = is_arithmetic_v<T>;

  int n;
  vector<vector<T>> tree;
  vector<vector<SumT>> pref;

  MergeSortTree() : n(0) {}
  explicit MergeSortTree(const vector<T> &v) { build(v); }

  void build(const vector<T> &v) {
    n = (int)v.size();
    tree.assign(2 * n, {});
    pref.clear();
    if (n == 0)
      return;

    for (int i = 0; i < n; ++i) {
      tree[n + i] = {v[i]};
    }
    for (int i = n - 1; i >= 1; --i) {
      tree[i].resize(tree[i << 1].size() + tree[i << 1 | 1].size());
      merge(tree[i << 1].begin(), tree[i << 1].end(),
            tree[i << 1 | 1].begin(), tree[i << 1 | 1].end(),
            tree[i].begin());
    }

    if constexpr (HAS_SUM) {
      pref.resize(2 * n);
      for (int i = 1; i < 2 * n; ++i) {
        pref[i].resize(tree[i].size() + 1, SumT(0));
        for (size_t j = 0; j < tree[i].size(); ++j) {
          pref[i][j + 1] = pref[i][j] + static_cast<SumT>(tree[i][j]);
        }
      }
    }
  }

  int size() const { return n; }

  const T &get(int i) const {
    assert(0 <= i && i < n);
    return tree[n + i][0];
  }

  const T &operator[](int i) const { return get(i); }

  // --- 個数カウントクエリ (すべて半開区間 [l, r), O(log^2 N)) ---

  // [l, r) で x 未満 (< x) の要素数
  int count_less(int l, int r, const T &x) const {
    assert(0 <= l && l <= r && r <= n);
    int res = 0;
    for_each_node(l, r, [&](int idx) {
      res += (int)(lower_bound(tree[idx].begin(), tree[idx].end(), x) -
                   tree[idx].begin());
    });
    return res;
  }

  // [l, r) で x 以下 (<= x) の要素数
  int count_less_equal(int l, int r, const T &x) const {
    assert(0 <= l && l <= r && r <= n);
    int res = 0;
    for_each_node(l, r, [&](int idx) {
      res += (int)(upper_bound(tree[idx].begin(), tree[idx].end(), x) -
                   tree[idx].begin());
    });
    return res;
  }

  // [l, r) で x より大きい (> x) の要素数
  int count_greater(int l, int r, const T &x) const {
    return (r - l) - count_less_equal(l, r, x);
  }

  // [l, r) で x 以上 (>= x) の要素数
  int count_greater_equal(int l, int r, const T &x) const {
    return (r - l) - count_less(l, r, x);
  }

  // [l, r) で x に等しい (== x) の要素数
  int count_equal(int l, int r, const T &x) const {
    assert(0 <= l && l <= r && r <= n);
    int res = 0;
    for_each_node(l, r, [&](int idx) {
      auto [it1, it2] = equal_range(tree[idx].begin(), tree[idx].end(), x);
      res += (int)(it2 - it1);
    });
    return res;
  }

  // [l, r) で low <= a_i < high の要素数
  int count_range(int l, int r, const T &low, const T &high) const {
    assert(0 <= l && l <= r && r <= n);
    if (l == r || !(low < high))
      return 0;
    int res = 0;
    for_each_node(l, r, [&](int idx) {
      auto it1 = lower_bound(tree[idx].begin(), tree[idx].end(), low);
      auto it2 = lower_bound(it1, tree[idx].end(), high);
      res += (int)(it2 - it1);
    });
    return res;
  }

  // [l, r) で low <= a_i <= high の要素数
  int count_range_closed(int l, int r, const T &low, const T &high) const {
    assert(0 <= l && l <= r && r <= n);
    if (l == r || high < low)
      return 0;
    int res = 0;
    for_each_node(l, r, [&](int idx) {
      auto it1 = lower_bound(tree[idx].begin(), tree[idx].end(), low);
      auto it2 = upper_bound(it1, tree[idx].end(), high);
      res += (int)(it2 - it1);
    });
    return res;
  }

  // --- 総和クエリ (算術型 T のみ利用可能, 半開区間 [l, r)) ---

  // [l, r) の全要素の総和 (O(log N))
  SumT sum_all(int l, int r) const {
    static_assert(HAS_SUM, "sum_all requires arithmetic element type T.");
    assert(0 <= l && l <= r && r <= n);
    SumT res(0);
    for_each_node(l, r, [&](int idx) { res += pref[idx].back(); });
    return res;
  }

  // [l, r) で x 未満 (< x) の要素の {個数, 総和} (O(log^2 N))
  pair<int, SumT> count_and_sum_less(int l, int r, const T &x) const {
    static_assert(HAS_SUM, "count_and_sum_less requires arithmetic type T.");
    assert(0 <= l && l <= r && r <= n);
    int cnt = 0;
    SumT sum(0);
    for_each_node(l, r, [&](int idx) {
      int pos = (int)(lower_bound(tree[idx].begin(), tree[idx].end(), x) -
                      tree[idx].begin());
      cnt += pos;
      sum += pref[idx][pos];
    });
    return {cnt, sum};
  }

  // [l, r) で x 以下 (<= x) の要素の {個数, 総和} (O(log^2 N))
  pair<int, SumT> count_and_sum_less_equal(int l, int r, const T &x) const {
    static_assert(HAS_SUM, "count_and_sum_less_equal requires arithmetic type T.");
    assert(0 <= l && l <= r && r <= n);
    int cnt = 0;
    SumT sum(0);
    for_each_node(l, r, [&](int idx) {
      int pos = (int)(upper_bound(tree[idx].begin(), tree[idx].end(), x) -
                      tree[idx].begin());
      cnt += pos;
      sum += pref[idx][pos];
    });
    return {cnt, sum};
  }

  // [l, r) で low <= a_i < high の要素の {個数, 総和} (O(log^2 N))
  pair<int, SumT> count_and_sum_range(int l, int r, const T &low,
                                      const T &high) const {
    static_assert(HAS_SUM, "count_and_sum_range requires arithmetic type T.");
    assert(0 <= l && l <= r && r <= n);
    if (l == r || !(low < high))
      return {0, SumT(0)};
    int cnt = 0;
    SumT sum(0);
    for_each_node(l, r, [&](int idx) {
      auto it1 = lower_bound(tree[idx].begin(), tree[idx].end(), low);
      auto it2 = lower_bound(it1, tree[idx].end(), high);
      int p1 = (int)(it1 - tree[idx].begin());
      int p2 = (int)(it2 - tree[idx].begin());
      cnt += p2 - p1;
      sum += pref[idx][p2] - pref[idx][p1];
    });
    return {cnt, sum};
  }

  SumT sum_less(int l, int r, const T &x) const {
    return count_and_sum_less(l, r, x).second;
  }

  SumT sum_less_equal(int l, int r, const T &x) const {
    return count_and_sum_less_equal(l, r, x).second;
  }

  SumT sum_greater(int l, int r, const T &x) const {
    static_assert(HAS_SUM, "sum_greater requires arithmetic element type T.");
    assert(0 <= l && l <= r && r <= n);
    SumT sum(0);
    for_each_node(l, r, [&](int idx) {
      int pos = (int)(upper_bound(tree[idx].begin(), tree[idx].end(), x) -
                      tree[idx].begin());
      sum += pref[idx].back() - pref[idx][pos];
    });
    return sum;
  }

  SumT sum_greater_equal(int l, int r, const T &x) const {
    static_assert(HAS_SUM, "sum_greater_equal requires arithmetic type T.");
    assert(0 <= l && l <= r && r <= n);
    SumT sum(0);
    for_each_node(l, r, [&](int idx) {
      int pos = (int)(lower_bound(tree[idx].begin(), tree[idx].end(), x) -
                      tree[idx].begin());
      sum += pref[idx].back() - pref[idx][pos];
    });
    return sum;
  }

  SumT sum_range(int l, int r, const T &low, const T &high) const {
    return count_and_sum_range(l, r, low, high).second;
  }

  SumT sum_range_closed(int l, int r, const T &low, const T &high) const {
    static_assert(HAS_SUM, "sum_range_closed requires arithmetic type T.");
    assert(0 <= l && l <= r && r <= n);
    if (l == r || high < low)
      return SumT(0);
    SumT sum(0);
    for_each_node(l, r, [&](int idx) {
      auto it1 = lower_bound(tree[idx].begin(), tree[idx].end(), low);
      auto it2 = upper_bound(it1, tree[idx].end(), high);
      int p1 = (int)(it1 - tree[idx].begin());
      int p2 = (int)(it2 - tree[idx].begin());
      sum += pref[idx][p2] - pref[idx][p1];
    });
    return sum;
  }

  // --- 値取得・順序クエリ ---

  // [l, r) の最小値 (O(log N))
  T min_value(int l, int r) const {
    assert(0 <= l && l < r && r <= n);
    optional<T> res;
    for_each_node(l, r, [&](int idx) {
      if (!res || tree[idx].front() < *res)
        res = tree[idx].front();
    });
    return *res;
  }

  // [l, r) の最大値 (O(log N))
  T max_value(int l, int r) const {
    assert(0 <= l && l < r && r <= n);
    optional<T> res;
    for_each_node(l, r, [&](int idx) {
      if (!res || *res < tree[idx].back())
        res = tree[idx].back();
    });
    return *res;
  }

  // [l, r) で x 未満 (< x) の最大値 (O(log^2 N))
  optional<T> prev_value(int l, int r, const T &x) const {
    assert(0 <= l && l <= r && r <= n);
    optional<T> res;
    for_each_node(l, r, [&](int idx) {
      auto it = lower_bound(tree[idx].begin(), tree[idx].end(), x);
      if (it != tree[idx].begin()) {
        --it;
        if (!res || *res < *it)
          res = *it;
      }
    });
    return res;
  }

  // [l, r) で x 以下 (<= x) の最大値 (O(log^2 N))
  optional<T> prev_or_equal(int l, int r, const T &x) const {
    assert(0 <= l && l <= r && r <= n);
    optional<T> res;
    for_each_node(l, r, [&](int idx) {
      auto it = upper_bound(tree[idx].begin(), tree[idx].end(), x);
      if (it != tree[idx].begin()) {
        --it;
        if (!res || *res < *it)
          res = *it;
      }
    });
    return res;
  }

  // [l, r) で x より大きい (> x) の最小値 (O(log^2 N))
  optional<T> next_value(int l, int r, const T &x) const {
    assert(0 <= l && l <= r && r <= n);
    optional<T> res;
    for_each_node(l, r, [&](int idx) {
      auto it = upper_bound(tree[idx].begin(), tree[idx].end(), x);
      if (it != tree[idx].end()) {
        if (!res || *it < *res)
          res = *it;
      }
    });
    return res;
  }

  // [l, r) で x 以上 (>= x) の最小値 (O(log^2 N))
  optional<T> next_or_equal(int l, int r, const T &x) const {
    assert(0 <= l && l <= r && r <= n);
    optional<T> res;
    for_each_node(l, r, [&](int idx) {
      auto it = lower_bound(tree[idx].begin(), tree[idx].end(), x);
      if (it != tree[idx].end()) {
        if (!res || *it < *res)
          res = *it;
      }
    });
    return res;
  }

  // [l, r) で k 番目に小さい値 (0-indexed, O(log^3 N))
  T kth_smallest(int l, int r, int k) const {
    assert(0 <= l && l < r && r <= n);
    assert(0 <= k && k < r - l);
    vector<int> nodes;
    nodes.reserve(64);
    for_each_node(l, r, [&](int idx) { nodes.push_back(idx); });

    const vector<T> &sorted = tree[1];
    int lo = 0, hi = n - 1;
    while (lo < hi) {
      int mid = lo + (hi - lo) / 2;
      const T &cand = sorted[mid];
      int cnt = 0;
      for (int idx : nodes) {
        cnt += (int)(upper_bound(tree[idx].begin(), tree[idx].end(), cand) -
                     tree[idx].begin());
      }
      if (cnt > k) {
        hi = mid;
      } else {
        lo = mid + 1;
      }
    }
    return sorted[lo];
  }

  // [l, r) で k 番目に大きい値 (0-indexed, O(log^3 N))
  T kth_largest(int l, int r, int k) const {
    assert(0 <= l && l < r && r <= n);
    assert(0 <= k && k < r - l);
    return kth_smallest(l, r, (r - l - 1) - k);
  }

private:
  template <typename F> void for_each_node(int l, int r, F &&fn) const {
    for (int li = l + n, ri = r + n; li < ri; li >>= 1, ri >>= 1) {
      if (li & 1)
        fn(li++);
      if (ri & 1)
        fn(--ri);
    }
  }
};
```

</details>

---

#### WaveletMatrix / BitWaveletMatrix (ウェーブレット行列)
簡潔ビットベクトルにより静的な配列の区間 `[l, r)` に対する $k$ 番目取得・値頻度・範囲カウント・前後値・範囲総和・下位/上位 $k$ 個和・出現頻度上位 $k$ 個を $O(\log M)$（$M$: 値の種類数）で高速に処理します。
さらに非負整数特化の `BitWaveletMatrix` では、区間要素に `xor_val` を XOR した値の最小/最大/$k$ 番目 (`min_xor`, `max_xor`, `kth_xor`) も $O(\log \max A_i)$ で求められます。
- **ファイル**: `mylib/WaveletMatrix.hpp`
- **計算量**:
  - 構築: $O(N \log M)$
  - 1点取得・頻度・`kth_smallest`・`count_*`・`sum_*`・`kth_smallest_sum`・前後値: $O(\log M)$
  - 出現回数上位 $k$ 個 (`top_k_freq`): $O(k \log M)$
  - `BitWaveletMatrix` の各クエリ・`min_xor` / `max_xor` / `kth_xor`: $O(\log \max A_i)$

```cpp
#include "mylib/WaveletMatrix.hpp"

// 1. 座標圧縮版 WaveletMatrix (負の数・10^18・文字列等にも対応)
vector<long long> a = {3, -1, 4, 1, 5, 9, 2, 6, 5};
WaveletMatrix<long long> wm(a);

long long kth = wm.kth_smallest(1, 7, 2);       // [1, 7) で 2 番目に小さい値 (0-indexed)
int freq = wm.count_equal(0, 9, 5);             // [0, 9) の 5 の個数
int in_rng = wm.range_freq(0, 9, 1, 6);         // 1 <= a[i] < 6 の個数
long long s_rng = wm.sum_range(0, 9, 1, 6);     // 1 <= a[i] < 6 の総和
long long s_low = wm.kth_smallest_sum(1, 7, 3); // [1, 7) の小さい方から 3 個の和
auto top2 = wm.top_k_freq(0, 9, 2);             // 出現回数上位 2 個 {値, 回数}
auto prev = wm.prev_value(0, 9, 4);             // 4 未満の最大値 (optional)

// 2. 生ビット版 BitWaveletMatrix (区間 XOR 極値クエリ向け)
vector<uint64_t> b = {3, 10, 5, 25, 2, 8};
BitWaveletMatrix<uint64_t> bwm(b);
uint64_t mn_x = bwm.min_xor(1, 5, 7);           // min_{1<=i<5} (b[i] ^ 7)
uint64_t mx_x = bwm.max_xor(1, 5, 7);           // max_{1<=i<5} (b[i] ^ 7)
```

<details>
<summary><b>ソースコードを展開 (WaveletMatrix.hpp)</b></summary>

```cpp
#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <optional>
#include <queue>
#include <tuple>
#include <type_traits>
#include <utility>
#include <vector>

using namespace std;

namespace wm_internal {

// 簡潔ビットベクトル (Succinct Bit Vector)
// 長さ N に対して [0, r) の 0 / 1 の個数 (rank) を O(1) で計算する。
struct BitVector {
  int n;
  vector<uint64_t> bits;
  vector<int> sum;

  BitVector() : n(0) {}
  explicit BitVector(int n)
      : n(n), bits((n >> 6) + 1, 0ULL), sum((n >> 6) + 1, 0) {}

  void set(int i) { bits[i >> 6] |= (1ULL << (i & 63)); }

  void build() {
    for (size_t i = 1; i < bits.size(); ++i) {
      sum[i] = sum[i - 1] + __builtin_popcountll(bits[i - 1]);
    }
  }

  bool access(int i) const { return (bits[i >> 6] >> (i & 63)) & 1ULL; }

  // [0, r) に含まれる 1 の個数 (O(1))
  int rank1(int r) const {
    uint64_t mask = (1ULL << (r & 63)) - 1ULL;
    return sum[r >> 6] + __builtin_popcountll(bits[r >> 6] & mask);
  }

  // [0, r) に含まれる 0 の個数 (O(1))
  int rank0(int r) const { return r - rank1(r); }

  // [0, r) に含まれる bit の個数 (O(1))
  int rank(bool bit, int r) const { return bit ? rank1(r) : rank0(r); }
};

} // namespace wm_internal

// ウェーブレット行列 (Wavelet Matrix / 座標圧縮版)
// 負の数や 10^18 級・浮動小数・文字列などの任意の比較可能型 T に対応し、
// 区間 [l, r) の k番目・頻度・範囲カウント・前後値・範囲総和・上位k頻度・下位/上位k個和を
// すべて O(log M) (M = 値の種類数 <= N) で処理する。
//
// 構築: O(N log M)
// クエリ: O(log M) (top_k_freq は O(k log M))
template <typename T = long long, typename SumT = long long,
          bool EnableSum = is_arithmetic_v<T>>
struct WaveletMatrix {
  int n, log;
  vector<T> vals;
  vector<wm_internal::BitVector> bv;
  vector<int> mid;
  vector<vector<SumT>> sum_mat;

  WaveletMatrix() : n(0), log(0) {}
  explicit WaveletMatrix(const vector<T> &v) { build(v); }

  void build(const vector<T> &v) {
    n = (int)v.size();
    vals.clear();
    bv.clear();
    mid.clear();
    sum_mat.clear();
    log = 0;
    if (n == 0)
      return;

    vals = v;
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());

    int m = (int)vals.size();
    while ((1ULL << log) < (unsigned long long)m) {
      log++;
    }

    vector<int> cur(n), nxt(n);
    for (int i = 0; i < n; ++i) {
      cur[i] = (int)(lower_bound(vals.begin(), vals.end(), v[i]) - vals.begin());
    }

    bv.resize(log);
    mid.resize(log);
    if constexpr (EnableSum) {
      sum_mat.assign(log + 1, vector<SumT>(n + 1, SumT(0)));
    }

    for (int d = 0; d < log; ++d) {
      if constexpr (EnableSum) {
        for (int i = 0; i < n; ++i) {
          sum_mat[d][i + 1] = sum_mat[d][i] + static_cast<SumT>(vals[cur[i]]);
        }
      }

      bv[d] = wm_internal::BitVector(n);
      int shift = log - 1 - d;
      int zero_cnt = 0;
      for (int i = 0; i < n; ++i) {
        if ((cur[i] >> shift) & 1) {
          bv[d].set(i);
        } else {
          zero_cnt++;
        }
      }
      bv[d].build();
      mid[d] = zero_cnt;

      int z = 0, o = zero_cnt;
      for (int i = 0; i < n; ++i) {
        if ((cur[i] >> shift) & 1) {
          nxt[o++] = cur[i];
        } else {
          nxt[z++] = cur[i];
        }
      }
      cur.swap(nxt);
    }

    if constexpr (EnableSum) {
      for (int i = 0; i < n; ++i) {
        sum_mat[log][i + 1] = sum_mat[log][i] + static_cast<SumT>(vals[cur[i]]);
      }
    }
  }

  int size() const { return n; }

  // 元の配列の A[i] を取得 (O(log M))
  T access(int i) const {
    assert(0 <= i && i < n);
    int id = 0;
    for (int d = 0; d < log; ++d) {
      bool bit = bv[d].access(i);
      if (bit) {
        id |= 1 << (log - 1 - d);
        i = mid[d] + bv[d].rank1(i);
      } else {
        i = bv[d].rank0(i);
      }
    }
    return vals[id];
  }

  T operator[](int i) const { return access(i); }

  // [0, r) に含まれる x の個数 (O(log M))
  int rank(int r, const T &x) const { return rank(0, r, x); }

  // [l, r) に含まれる x の個数 (O(log M))
  int rank(int l, int r, const T &x) const {
    assert(0 <= l && l <= r && r <= n);
    if (l == r)
      return 0;
    auto it = lower_bound(vals.begin(), vals.end(), x);
    if (it == vals.end() || x < *it)
      return 0;
    int id = (int)(it - vals.begin());
    for (int d = 0; d < log; ++d) {
      bool bit = (id >> (log - 1 - d)) & 1;
      if (bit) {
        l = mid[d] + bv[d].rank1(l);
        r = mid[d] + bv[d].rank1(r);
      } else {
        l = bv[d].rank0(l);
        r = bv[d].rank0(r);
      }
      if (l == r)
        return 0;
    }
    return r - l;
  }

  int count_equal(int l, int r, const T &x) const { return rank(l, r, x); }

  // [l, r) で k 番目に小さい値 (0-indexed, O(log M))
  T kth_smallest(int l, int r, int k) const {
    assert(0 <= l && l < r && r <= n);
    assert(0 <= k && k < r - l);
    int id = 0;
    for (int d = 0; d < log; ++d) {
      int l0 = bv[d].rank0(l);
      int r0 = bv[d].rank0(r);
      int cnt0 = r0 - l0;
      if (k < cnt0) {
        l = l0;
        r = r0;
      } else {
        k -= cnt0;
        id |= 1 << (log - 1 - d);
        l = mid[d] + (l - l0);
        r = mid[d] + (r - r0);
      }
    }
    return vals[id];
  }

  // [l, r) で k 番目に大きい値 (0-indexed, O(log M))
  T kth_largest(int l, int r, int k) const {
    assert(0 <= l && l < r && r <= n);
    assert(0 <= k && k < r - l);
    return kth_smallest(l, r, (r - l - 1) - k);
  }

  T min_value(int l, int r) const { return kth_smallest(l, r, 0); }

  T max_value(int l, int r) const {
    assert(0 <= l && l < r && r <= n);
    return kth_smallest(l, r, (r - l) - 1);
  }

  // [l, r) で x 未満 (< x) の要素数 (O(log M))
  int count_less(int l, int r, const T &x) const {
    assert(0 <= l && l <= r && r <= n);
    if (l == r)
      return 0;
    int upper_id = (int)(lower_bound(vals.begin(), vals.end(), x) - vals.begin());
    return count_lt_id(l, r, upper_id);
  }

  // [l, r) で x 以下 (<= x) の要素数 (O(log M))
  int count_less_equal(int l, int r, const T &x) const {
    assert(0 <= l && l <= r && r <= n);
    if (l == r)
      return 0;
    int upper_id = (int)(upper_bound(vals.begin(), vals.end(), x) - vals.begin());
    return count_lt_id(l, r, upper_id);
  }

  // [l, r) で x より大きい (> x) の要素数 (O(log M))
  int count_greater(int l, int r, const T &x) const {
    return (r - l) - count_less_equal(l, r, x);
  }

  // [l, r) で x 以上 (>= x) の要素数 (O(log M))
  int count_greater_equal(int l, int r, const T &x) const {
    return (r - l) - count_less(l, r, x);
  }

  // [l, r) で low <= a_i < high を満たす要素数 (O(log M))
  int range_freq(int l, int r, const T &low, const T &high) const {
    assert(0 <= l && l <= r && r <= n);
    if (l == r || !(low < high))
      return 0;
    int id_l = (int)(lower_bound(vals.begin(), vals.end(), low) - vals.begin());
    int id_r = (int)(lower_bound(vals.begin(), vals.end(), high) - vals.begin());
    if (id_l >= id_r)
      return 0;
    return count_lt_id(l, r, id_r) - count_lt_id(l, r, id_l);
  }

  int count_range(int l, int r, const T &low, const T &high) const {
    return range_freq(l, r, low, high);
  }

  // [l, r) で low <= a_i <= high を満たす要素数 (O(log M))
  int count_range_closed(int l, int r, const T &low, const T &high) const {
    assert(0 <= l && l <= r && r <= n);
    if (l == r || high < low)
      return 0;
    int id_l = (int)(lower_bound(vals.begin(), vals.end(), low) - vals.begin());
    int id_r = (int)(upper_bound(vals.begin(), vals.end(), high) - vals.begin());
    if (id_l >= id_r)
      return 0;
    return count_lt_id(l, r, id_r) - count_lt_id(l, r, id_l);
  }

  // [l, r) で x 未満 (< x) の最大値 (O(log M))
  optional<T> prev_value(int l, int r, const T &x) const {
    int c = count_less(l, r, x);
    if (c == 0)
      return nullopt;
    return kth_smallest(l, r, c - 1);
  }

  // [l, r) で x 以下 (<= x) の最大値 (O(log M))
  optional<T> prev_or_equal(int l, int r, const T &x) const {
    int c = count_less_equal(l, r, x);
    if (c == 0)
      return nullopt;
    return kth_smallest(l, r, c - 1);
  }

  // [l, r) で x より大きい (> x) の最小値 (O(log M))
  optional<T> next_value(int l, int r, const T &x) const {
    int c = count_less_equal(l, r, x);
    if (c >= r - l)
      return nullopt;
    return kth_smallest(l, r, c);
  }

  // [l, r) で x 以上 (>= x) の最小値 (O(log M))
  optional<T> next_or_equal(int l, int r, const T &x) const {
    int c = count_less(l, r, x);
    if (c >= r - l)
      return nullopt;
    return kth_smallest(l, r, c);
  }

  // [l, r) 内で出現回数が多い上位 k 個の {値, 出現回数} を返す (O(k log M))
  // 出現回数が同じ場合は値が小さい方を優先する。
  vector<pair<T, int>> top_k_freq(int l, int r, int k) const {
    assert(0 <= l && l <= r && r <= n);
    assert(k >= 0);
    vector<pair<T, int>> res;
    if (l == r || k == 0)
      return res;

    struct State {
      int cnt, d, id, l, r, min_final_id;
    };
    struct Cmp {
      bool operator()(const State &a, const State &b) const {
        if (a.cnt != b.cnt)
          return a.cnt < b.cnt; // 出現回数が多い方を優先
        if (a.min_final_id != b.min_final_id)
          return a.min_final_id > b.min_final_id; // 値が小さい方を優先
        return a.d < b.d;
      }
    };

    priority_queue<State, vector<State>, Cmp> pq;
    pq.push({r - l, 0, 0, l, r, 0});

    while (!pq.empty() && (int)res.size() < k) {
      auto cur = pq.top();
      pq.pop();
      if (cur.d == log) {
        res.emplace_back(vals[cur.id], cur.cnt);
        continue;
      }
      int l0 = bv[cur.d].rank0(cur.l);
      int r0 = bv[cur.d].rank0(cur.r);
      int cnt0 = r0 - l0;
      int cnt1 = cur.cnt - cnt0;
      int nd = cur.d + 1;
      int shift = log - nd;
      if (cnt0 > 0) {
        int nid = cur.id << 1;
        pq.push({cnt0, nd, nid, l0, r0, nid << shift});
      }
      if (cnt1 > 0) {
        int nid = (cur.id << 1) | 1;
        int nl = mid[cur.d] + (cur.l - l0);
        int nr = mid[cur.d] + (cur.r - r0);
        pq.push({cnt1, nd, nid, nl, nr, nid << shift});
      }
    }
    return res;
  }

  // --- 総和クエリ (EnableSum == true のとき利用可能) ---

  // [l, r) の全要素の総和 (O(1))
  SumT sum_all(int l, int r) const {
    static_assert(EnableSum, "sum_all requires EnableSum == true.");
    assert(0 <= l && l <= r && r <= n);
    if (l == r)
      return SumT(0);
    return sum_mat[0][r] - sum_mat[0][l];
  }

  // [l, r) で x 未満 (< x) の要素の {個数, 総和} (O(log M))
  pair<int, SumT> count_and_sum_less(int l, int r, const T &x) const {
    static_assert(EnableSum, "count_and_sum_less requires EnableSum == true.");
    assert(0 <= l && l <= r && r <= n);
    if (l == r)
      return {0, SumT(0)};
    int upper_id = (int)(lower_bound(vals.begin(), vals.end(), x) - vals.begin());
    return count_and_sum_lt_id(l, r, upper_id);
  }

  // [l, r) で x 以下 (<= x) の要素の {個数, 総和} (O(log M))
  pair<int, SumT> count_and_sum_less_equal(int l, int r, const T &x) const {
    static_assert(EnableSum,
                  "count_and_sum_less_equal requires EnableSum == true.");
    assert(0 <= l && l <= r && r <= n);
    if (l == r)
      return {0, SumT(0)};
    int upper_id = (int)(upper_bound(vals.begin(), vals.end(), x) - vals.begin());
    return count_and_sum_lt_id(l, r, upper_id);
  }

  // [l, r) で low <= a_i < high の要素の {個数, 総和} (O(log M))
  pair<int, SumT> count_and_sum_range(int l, int r, const T &low,
                                      const T &high) const {
    static_assert(EnableSum, "count_and_sum_range requires EnableSum == true.");
    assert(0 <= l && l <= r && r <= n);
    if (l == r || !(low < high))
      return {0, SumT(0)};
    int id_l = (int)(lower_bound(vals.begin(), vals.end(), low) - vals.begin());
    int id_r = (int)(lower_bound(vals.begin(), vals.end(), high) - vals.begin());
    if (id_l >= id_r)
      return {0, SumT(0)};
    auto p_r = count_and_sum_lt_id(l, r, id_r);
    auto p_l = count_and_sum_lt_id(l, r, id_l);
    return {p_r.first - p_l.first, p_r.second - p_l.second};
  }

  SumT sum_less(int l, int r, const T &x) const {
    return count_and_sum_less(l, r, x).second;
  }

  SumT sum_less_equal(int l, int r, const T &x) const {
    return count_and_sum_less_equal(l, r, x).second;
  }

  SumT sum_greater(int l, int r, const T &x) const {
    return sum_all(l, r) - sum_less_equal(l, r, x);
  }

  SumT sum_greater_equal(int l, int r, const T &x) const {
    return sum_all(l, r) - sum_less(l, r, x);
  }

  SumT sum_range(int l, int r, const T &low, const T &high) const {
    return count_and_sum_range(l, r, low, high).second;
  }

  SumT sum_range_closed(int l, int r, const T &low, const T &high) const {
    static_assert(EnableSum, "sum_range_closed requires EnableSum == true.");
    assert(0 <= l && l <= r && r <= n);
    if (l == r || high < low)
      return SumT(0);
    int id_l = (int)(lower_bound(vals.begin(), vals.end(), low) - vals.begin());
    int id_r = (int)(upper_bound(vals.begin(), vals.end(), high) - vals.begin());
    if (id_l >= id_r)
      return SumT(0);
    return count_and_sum_lt_id(l, r, id_r).second -
           count_and_sum_lt_id(l, r, id_l).second;
  }

  // [l, r) の小さい方から k 個の総和 (0 <= k <= r - l, O(log M))
  SumT kth_smallest_sum(int l, int r, int k) const {
    static_assert(EnableSum, "kth_smallest_sum requires EnableSum == true.");
    assert(0 <= l && l <= r && r <= n);
    assert(0 <= k && k <= r - l);
    if (k == 0)
      return SumT(0);
    if (k == r - l)
      return sum_all(l, r);

    SumT ans(0);
    int rem = k;
    for (int d = 0; d < log; ++d) {
      if (rem == 0)
        break;
      int l0 = bv[d].rank0(l);
      int r0 = bv[d].rank0(r);
      int cnt0 = r0 - l0;
      if (rem <= cnt0) {
        l = l0;
        r = r0;
      } else {
        ans += sum_mat[d + 1][r0] - sum_mat[d + 1][l0];
        rem -= cnt0;
        l = mid[d] + (l - l0);
        r = mid[d] + (r - r0);
      }
    }
    if (rem > 0) {
      ans += sum_mat[log][l + rem] - sum_mat[log][l];
    }
    return ans;
  }

  // [l, r) の大きい方から k 個の総和 (0 <= k <= r - l, O(log M))
  SumT kth_largest_sum(int l, int r, int k) const {
    static_assert(EnableSum, "kth_largest_sum requires EnableSum == true.");
    assert(0 <= l && l <= r && r <= n);
    assert(0 <= k && k <= r - l);
    return sum_all(l, r) - kth_smallest_sum(l, r, (r - l) - k);
  }

private:
  int count_lt_id(int l, int r, int upper_id) const {
    if (upper_id <= 0)
      return 0;
    if (upper_id >= (int)vals.size())
      return r - l;
    int res = 0;
    for (int d = 0; d < log; ++d) {
      bool bit = (upper_id >> (log - 1 - d)) & 1;
      int l0 = bv[d].rank0(l);
      int r0 = bv[d].rank0(r);
      if (bit) {
        res += r0 - l0;
        l = mid[d] + (l - l0);
        r = mid[d] + (r - r0);
      } else {
        l = l0;
        r = r0;
      }
      if (l == r)
        break;
    }
    return res;
  }

  pair<int, SumT> count_and_sum_lt_id(int l, int r, int upper_id) const {
    if (upper_id <= 0)
      return {0, SumT(0)};
    if (upper_id >= (int)vals.size())
      return {r - l, sum_all(l, r)};
    int cnt = 0;
    SumT sum(0);
    for (int d = 0; d < log; ++d) {
      bool bit = (upper_id >> (log - 1 - d)) & 1;
      int l0 = bv[d].rank0(l);
      int r0 = bv[d].rank0(r);
      if (bit) {
        cnt += r0 - l0;
        sum += sum_mat[d + 1][r0] - sum_mat[d + 1][l0];
        l = mid[d] + (l - l0);
        r = mid[d] + (r - r0);
      } else {
        l = l0;
        r = r0;
      }
      if (l == r)
        break;
    }
    return {cnt, sum};
  }
};

// 生ビット版ウェーブレット行列 (Bit-Level Wavelet Matrix)
// 非負整数配列 (long long >= 0 や uint64_t) のビット表現をそのまま保持するため、
// 通常の k番目・頻度・範囲カウントに加えて、区間 XOR 最小値/最大値/k番目 (min_xor / max_xor / kth_xor) を O(log MAX_V) で計算できる。
template <typename Int = uint64_t> struct BitWaveletMatrix {
  static_assert(is_integral_v<Int>, "BitWaveletMatrix requires integral type.");
  using U = make_unsigned_t<Int>;
  static constexpr int MAX_BITS = (int)(sizeof(U) * 8);

  int n, log;
  vector<wm_internal::BitVector> bv;
  vector<int> mid;

  BitWaveletMatrix() : n(0), log(0) {}
  explicit BitWaveletMatrix(const vector<Int> &v) { build(v); }

  void build(const vector<Int> &v) {
    n = (int)v.size();
    bv.clear();
    mid.clear();
    log = 0;
    if (n == 0)
      return;

    U max_val = 0;
    vector<U> cur(n), nxt(n);
    for (int i = 0; i < n; ++i) {
      if constexpr (is_signed_v<Int>) {
        assert(v[i] >= 0);
      }
      cur[i] = static_cast<U>(v[i]);
      if (cur[i] > max_val)
        max_val = cur[i];
    }

    U tmp = max_val;
    while (tmp > 0) {
      log++;
      tmp >>= 1;
    }

    bv.resize(log);
    mid.resize(log);

    for (int d = 0; d < log; ++d) {
      bv[d] = wm_internal::BitVector(n);
      int shift = log - 1 - d;
      int zero_cnt = 0;
      for (int i = 0; i < n; ++i) {
        if ((cur[i] >> shift) & U(1)) {
          bv[d].set(i);
        } else {
          zero_cnt++;
        }
      }
      bv[d].build();
      mid[d] = zero_cnt;

      int z = 0, o = zero_cnt;
      for (int i = 0; i < n; ++i) {
        if ((cur[i] >> shift) & U(1)) {
          nxt[o++] = cur[i];
        } else {
          nxt[z++] = cur[i];
        }
      }
      cur.swap(nxt);
    }
  }

  int size() const { return n; }

  Int access(int i) const {
    assert(0 <= i && i < n);
    U res = 0;
    for (int d = 0; d < log; ++d) {
      bool bit = bv[d].access(i);
      if (bit) {
        res |= U(1) << (log - 1 - d);
        i = mid[d] + bv[d].rank1(i);
      } else {
        i = bv[d].rank0(i);
      }
    }
    return static_cast<Int>(res);
  }

  Int operator[](int i) const { return access(i); }

  // [l, r) で k 番目に小さい値 (0-indexed, O(log MAX_V))
  Int kth_smallest(int l, int r, int k) const {
    return kth_xor(l, r, k, Int(0));
  }

  // [l, r) で k 番目に大きい値 (0-indexed, O(log MAX_V))
  Int kth_largest(int l, int r, int k) const {
    assert(0 <= l && l < r && r <= n);
    assert(0 <= k && k < r - l);
    return kth_xor(l, r, (r - l - 1) - k, Int(0));
  }

  // [l, r) の各要素に xor_val を XOR した値のうち、k 番目に小さい値 (0-indexed, O(log MAX_V))
  Int kth_xor(int l, int r, int k, Int xor_val) const {
    assert(0 <= l && l < r && r <= n);
    assert(0 <= k && k < r - l);
    if constexpr (is_signed_v<Int>) {
      assert(xor_val >= 0);
    }
    U uxor = static_cast<U>(xor_val);
    U res = 0;
    if (log == 0) {
      res = uxor;
    } else if (log < MAX_BITS) {
      U low_mask = (U(1) << log) - 1;
      res = uxor & ~low_mask;
    }

    for (int d = 0; d < log; ++d) {
      int shift = log - 1 - d;
      bool xbit = (uxor >> shift) & U(1);
      int l0 = bv[d].rank0(l);
      int r0 = bv[d].rank0(r);
      int cnt0 = r0 - l0;
      int cnt1 = (r - l) - cnt0;

      if (!xbit) {
        if (k < cnt0) {
          l = l0;
          r = r0;
        } else {
          k -= cnt0;
          res |= U(1) << shift;
          l = mid[d] + (l - l0);
          r = mid[d] + (r - r0);
        }
      } else {
        if (k < cnt1) {
          l = mid[d] + (l - l0);
          r = mid[d] + (r - r0);
        } else {
          k -= cnt1;
          res |= U(1) << shift;
          l = l0;
          r = r0;
        }
      }
    }
    return static_cast<Int>(res);
  }

  // [l, r) における min_{l <= i < r} (A[i] ^ xor_val) (O(log MAX_V))
  Int min_xor(int l, int r, Int xor_val) const { return kth_xor(l, r, 0, xor_val); }

  // [l, r) における max_{l <= i < r} (A[i] ^ xor_val) (O(log MAX_V))
  Int max_xor(int l, int r, Int xor_val) const {
    assert(0 <= l && l < r && r <= n);
    return kth_xor(l, r, (r - l) - 1, xor_val);
  }

  // [l, r) で x に等しい (== x) の要素数 (O(log MAX_V))
  int count_equal(int l, int r, Int x) const {
    assert(0 <= l && l <= r && r <= n);
    if (l == r)
      return 0;
    if constexpr (is_signed_v<Int>) {
      if (x < 0)
        return 0;
    }
    U ux = static_cast<U>(x);
    if (log < MAX_BITS && (ux >> log) > 0)
      return 0;
    for (int d = 0; d < log; ++d) {
      bool bit = (ux >> (log - 1 - d)) & U(1);
      if (bit) {
        l = mid[d] + bv[d].rank1(l);
        r = mid[d] + bv[d].rank1(r);
      } else {
        l = bv[d].rank0(l);
        r = bv[d].rank0(r);
      }
      if (l == r)
        return 0;
    }
    return r - l;
  }

  // [l, r) で x 未満 (< x) の要素数 (O(log MAX_V))
  int count_less(int l, int r, Int x) const {
    assert(0 <= l && l <= r && r <= n);
    if (l == r)
      return 0;
    if constexpr (is_signed_v<Int>) {
      if (x <= 0)
        return 0;
    }
    U ux = static_cast<U>(x);
    if (log < MAX_BITS && (ux >> log) > 0)
      return r - l;
    if (log == 0)
      return 0;

    int res = 0;
    for (int d = 0; d < log; ++d) {
      bool bit = (ux >> (log - 1 - d)) & U(1);
      int l0 = bv[d].rank0(l);
      int r0 = bv[d].rank0(r);
      if (bit) {
        res += r0 - l0;
        l = mid[d] + (l - l0);
        r = mid[d] + (r - r0);
      } else {
        l = l0;
        r = r0;
      }
      if (l == r)
        break;
    }
    return res;
  }

  // [l, r) で low <= a_i < high の要素数 (O(log MAX_V))
  int range_freq(int l, int r, Int low, Int high) const {
    assert(0 <= l && l <= r && r <= n);
    if (l == r || low >= high)
      return 0;
    return count_less(l, r, high) - count_less(l, r, low);
  }
};
```

</details>

---

#### CHT (Convex Hull Trick: MonotoneCHT / DynamicCHT)
直線群 $y = ax + b$ に対する任意 $x$（または単調 $x$）での最小値 / 最大値クエリを処理する 2 種類の Convex Hull Trick をまとめたライブラリです。
- **ファイル**: `mylib/CHT.hpp`
- **含まれる構造体**:
  - **`MonotoneCHT<T, isMin>`** (`deque` ベース): 傾きが広義単調（昇順/降順両対応）のときに使用。`add(a, b)` 償却 $O(1)$、`query(x)` $O(\log N)$（非破壊）、`query_monotone_inc(x)` / `query_monotone_dec(x)` 償却 $O(1)$。単調性違反は `assert` で検知。
  - **`DynamicCHT<T, isMin>`** (`multiset` / `LineContainer` 方式): 傾き任意・クエリ任意で使用。`add(a, b)` / `query(x)` ともに $O(\log N)$。負数対応 `div_floor` と `__int128_t` 演算でオーバーフローを防止。

```cpp
#include "mylib/CHT.hpp"

// 1. 単調 CHT (傾きが広義単調、最小値クエリ)
MonotoneCHT<long long, true> mcht;
mcht.add(3, 10);
mcht.add(1, 2);
long long v1 = mcht.query(4);              // 任意 x: O(log N) 非破壊
long long v2 = mcht.query_monotone_inc(1); // 単調増加 x: 償却 O(1)

// 2. 動的 CHT (傾き任意・クエリ任意、最大値クエリ)
DynamicCHT<long long, false> dcht;
dcht.add(3, -1);
dcht.add(-2, 7);
long long mx = dcht.query(5);              // O(log N)
```

<details>
<summary><b>ソースコードを展開 (CHT.hpp)</b></summary>

```cpp
#pragma once
#include <cassert>
#include <cstdint>
#include <deque>
#include <functional>
#include <limits>
#include <set>
#include <type_traits>

using namespace std;

// ============================================================================
// 単調 Convex Hull Trick (MonotoneCHT / Deque ベース)
// ============================================================================
// 追加する直線の傾きが広義単調（昇順・降順のどちらにも対応）である場合に、
// 直線追加 y = ax + b および任意 x クエリ O(log N) / 単調 x クエリ償却 O(1) を処理する。
//
// テンプレート引数:
//   T     : 座標・傾き・切片の型 (デフォルト: long long)
//   isMin : true で最小値クエリ、false で最大値クエリ
//
// 構築・追加: add(a, b) 償却 O(1) (同一傾き重複は有利な方のみ残す。単調性違反は assert)
// クエリ    : query(x) O(log N) 非破壊 / query_monotone_inc(x), query_monotone_dec(x) 償却 O(1)
template <typename T = long long, bool isMin = true> struct MonotoneCHT {
  struct Line {
    T a, b;
  };

  using Wide = conditional_t<is_integral_v<T>, __int128_t, long double>;

  deque<Line> dq;
  bool has_last_a = false;
  T last_a = 0;
  int slope_dir = 0; // 0: 未定(同傾きのみ), +1: 広義単調増加, -1: 広義単調減少

  int size() const { return (int)dq.size(); }
  bool empty() const { return dq.empty(); }

  void clear() {
    dq.clear();
    has_last_a = false;
    last_a = 0;
    slope_dir = 0;
  }

  // 直線 y = ax + b を追加 (償却 O(1))
  void add(T a, T b) {
    if (has_last_a) {
      if (a > last_a) {
        assert(slope_dir != -1 && "MonotoneCHT: slope monotonicity violated (expected non-increasing)");
        slope_dir = 1;
      } else if (a < last_a) {
        assert(slope_dir != 1 && "MonotoneCHT: slope monotonicity violated (expected non-decreasing)");
        slope_dir = -1;
      }
    }
    has_last_a = true;
    last_a = a;

    Line nl{a, b};
    if (dq.empty()) {
      dq.push_back(nl);
      return;
    }

    if (slope_dir == 0) {
      // これまでの全直線が同じ傾きなので dq.size() == 1
      if (is_better_intercept(b, dq.back().b)) {
        dq.back().b = b;
      }
      return;
    }

    // 正規順序 (x -> -∞ が front、x -> +∞ が back):
    //   isMin == true  なら傾きは左から右へ狭義単調減少 (a1 > a2 > a3)
    //   isMin == false なら傾きは左から右へ狭義単調増加 (a1 < a2 < a3)
    bool push_back_side = (slope_dir == -1) ? isMin : !isMin;

    if (push_back_side) {
      if (a == dq.back().a) {
        if (!is_better_intercept(b, dq.back().b))
          return;
        dq.pop_back();
      }
      while (dq.size() >= 2 &&
             is_bad(dq[dq.size() - 2], dq[dq.size() - 1], nl)) {
        dq.pop_back();
      }
      dq.push_back(nl);
    } else {
      if (a == dq.front().a) {
        if (!is_better_intercept(b, dq.front().b))
          return;
        dq.pop_front();
      }
      while (dq.size() >= 2 && is_bad(nl, dq[0], dq[1])) {
        dq.pop_front();
      }
      dq.push_front(nl);
    }
  }

  // 任意の x に対する最適値を二分探索で返す (非破壊, O(log N))
  T query(T x) const {
    assert(!dq.empty());
    int lo = 0, hi = (int)dq.size() - 1;
    while (lo < hi) {
      int mid = lo + (hi - lo) / 2;
      if (is_better_or_eq(eval_wide(dq[mid + 1], x), eval_wide(dq[mid], x))) {
        lo = mid + 1;
      } else {
        hi = mid;
      }
    }
    return static_cast<T>(eval_wide(dq[lo], x));
  }

  // 広義単調増加するクエリ x に対する最適値を返す (破壊的, 償却 O(1))
  T query_monotone_inc(T x) {
    assert(!dq.empty());
    while (dq.size() >= 2 &&
           is_better_or_eq(eval_wide(dq[1], x), eval_wide(dq[0], x))) {
      dq.pop_front();
    }
    return static_cast<T>(eval_wide(dq.front(), x));
  }

  // 広義単調減少するクエリ x に対する最適値を返す (破壊的, 償却 O(1))
  T query_monotone_dec(T x) {
    assert(!dq.empty());
    while (dq.size() >= 2 &&
           is_better_or_eq(eval_wide(dq[dq.size() - 2], x),
                           eval_wide(dq.back(), x))) {
      dq.pop_back();
    }
    return static_cast<T>(eval_wide(dq.back(), x));
  }

private:
  static Wide eval_wide(const Line &l, T x) {
    return static_cast<Wide>(l.a) * static_cast<Wide>(x) +
           static_cast<Wide>(l.b);
  }

  static bool is_better_intercept(T b_new, T b_old) {
    if constexpr (isMin) {
      return b_new < b_old;
    } else {
      return b_new > b_old;
    }
  }

  static bool is_better_or_eq(Wide v1, Wide v2) {
    if constexpr (isMin) {
      return v1 <= v2;
    } else {
      return v1 >= v2;
    }
  }

  // 正規順序の連続3直線 l1, l2, l3 において l2 が不要か判定
  // isMin == true (a1 > a2 > a3) でも isMin == false (a1 < a2 < a3) でも
  // (a1 - a2) * (a2 - a3) > 0 が成立するため、共通の不等式で交点 x12 >= x23 を判定できる
  static bool is_bad(const Line &l1, const Line &l2, const Line &l3) {
    Wide lhs = (static_cast<Wide>(l2.b) - static_cast<Wide>(l1.b)) *
               (static_cast<Wide>(l2.a) - static_cast<Wide>(l3.a));
    Wide rhs = (static_cast<Wide>(l3.b) - static_cast<Wide>(l2.b)) *
               (static_cast<Wide>(l1.a) - static_cast<Wide>(l2.a));
    return lhs >= rhs;
  }
};

// ============================================================================
// 動的 Convex Hull Trick (DynamicCHT / LineContainer 方式)
// ============================================================================
// 追加する直線の傾き・クエリ x がともに任意順であっても動作する。
// multiset 上で上側包絡線（isMin == true 時は符号反転）を動的に管理する。
//
// テンプレート引数:
//   T     : 座標・傾き・切片の型 (デフォルト: long long)
//   isMin : true で最小値クエリ、false で最大値クエリ
//
// add(a, b) : 直線 y = ax + b を追加 O(log N)
// query(x)  : 任意の x に対する最適値を取得 O(log N)
template <typename T = long long, bool isMin = true> struct DynamicCHT {
  using ValT = conditional_t<is_integral_v<T>, __int128_t, long double>;

  static constexpr ValT inf_p() {
    if constexpr (is_integral_v<T>) {
      return static_cast<ValT>(1) << 120;
    } else {
      return numeric_limits<long double>::infinity();
    }
  }
  static constexpr ValT INF_P = inf_p();

  struct Line {
    ValT a;
    mutable ValT b, p;
    bool operator<(const Line &o) const { return a < o.a; }
    bool operator<(ValT x) const { return p < x; }
  };

  multiset<Line, less<>> lines;

  int size() const { return (int)lines.size(); }
  bool empty() const { return lines.empty(); }
  void clear() { lines.clear(); }

  // 直線 y = ax + b を追加 (O(log N))
  void add(T a, T b) {
    ValT ka = static_cast<ValT>(a);
    ValT kb = static_cast<ValT>(b);
    if constexpr (isMin) {
      ka = -ka;
      kb = -kb;
    }
    auto z = lines.insert({ka, kb, 0});
    auto y = z++;
    auto x = y;
    while (isect(y, z)) {
      z = lines.erase(z);
    }
    if (x != lines.begin() && isect(--x, y)) {
      isect(x, y = lines.erase(y));
    }
    while ((y = x) != lines.begin() && (--x)->p >= y->p) {
      isect(x, lines.erase(y));
    }
    if (lines.size() >= 2 && lines.begin()->p == -INF_P) {
      lines.erase(lines.begin());
    }
  }

  // 任意の x に対する最適値を取得 (O(log N))
  T query(T x) const {
    assert(!lines.empty());
    auto l = *lines.lower_bound(static_cast<ValT>(x));
    ValT res = l.a * static_cast<ValT>(x) + l.b;
    return static_cast<T>(isMin ? -res : res);
  }

private:
  // 負数でも正しく切り捨てる整数除算 floor(num / den)
  static ValT div_floor(ValT num, ValT den) {
    assert(den != 0);
    if constexpr (is_integral_v<T>) {
      return num / den - (((num < 0) != (den < 0)) && (num % den != 0));
    } else {
      return num / den;
    }
  }

  bool isect(typename multiset<Line, less<>>::iterator x,
             typename multiset<Line, less<>>::iterator y) {
    if (y == lines.end()) {
      x->p = INF_P;
      return false;
    }
    if (x->a == y->a) {
      x->p = (x->b > y->b) ? INF_P : -INF_P;
    } else {
      x->p = div_floor(y->b - x->b, x->a - y->a);
    }
    return x->p >= y->p;
  }
};
```

</details>

---

#### DynamicSegTree2D (動的2次元セグ木)
巨大な 2 次元座標範囲 `[XL, XR) × [YL, YR)`（例: $10^9 \times 10^9$ や負座標）に対して、必要なノードのみを動的生成しながら 1 点更新 (`set` / `apply`) と矩形領域クエリ (`prod`) を処理する可換モノイド対応 2D セグメント木です。
- **ファイル**: `mylib/DynamicSegTree2D.hpp`
- **計算量**: `set`, `apply`, `get`, `prod`: $O(\log X \log Y)$ / `all_prod`: $O(1)$

```cpp
#include "mylib/DynamicSegTree2D.hpp"

long long op(long long a, long long b) { return min(a, b); }
long long e() { return (long long)4e18; }

DynamicSegTree2D<long long, op, e> seg(1000000000LL, 1000000000LL);
seg.set(123456, 789012, 42);
seg.apply(500000, 500000, 10);
long long ans = seg.prod(0, 0, 1000000, 1000000);
```

<details>
<summary><b>ソースコードを展開 (DynamicSegTree2D.hpp)</b></summary>

```cpp
#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <vector>

using namespace std;

// 動的 2 次元セグメント木 (2D Dynamic Segment Tree / Sparse 2D Segment Tree)
// 座標範囲 [XL, XR) × [YL, YR) (例: 10^9 × 10^9 や負座標) に対して、
// オンデマンドにノードを生成しながら点更新・矩形領域クエリを O(log X * log Y) で処理する。
// 注意: 演算 op は可換 (op(a, b) == op(b, a)) である必要があります。
//
// S: 要素の型
// op: 2つの S を結合する可換演算
// e: 単位元を返す関数
template <class S, S (*op)(S, S), S (*e)()> struct DynamicSegTree2D {
  using Index = long long;

  struct YNode {
    S val;
    int left, right;
    YNode(S v) : val(v), left(-1), right(-1) {}
  };

  struct XNode {
    int left, right;
    int y_root;
    XNode() : left(-1), right(-1), y_root(-1) {}
  };

  Index XL, XR, YL, YR;
  vector<XNode> x_pool;
  vector<YNode> y_pool;
  int x_root;

  DynamicSegTree2D(Index max_x = (1LL << 30), Index max_y = (1LL << 30))
      : DynamicSegTree2D(0, max_x, 0, max_y) {}

  DynamicSegTree2D(Index xl, Index xr, Index yl, Index yr)
      : XL(xl), XR(xr), YL(yl), YR(yr), x_root(-1) {
    assert(xl <= xr && yl <= yr);
    clear();
  }

  void clear() {
    x_pool.clear();
    y_pool.clear();
    if (XL < XR && YL < YR) {
      x_root = new_x_node();
    } else {
      x_root = -1;
    }
  }

  void reserve(size_t x_cap, size_t y_cap) {
    x_pool.reserve(x_cap);
    y_pool.reserve(y_cap);
  }

  // (x, y) の値を val に置き換える (任意の可換モノイド対応, O(log X * log Y))
  void set(Index x, Index y, S val) {
    assert(XL <= x && x < XR && YL <= y && y < YR);
    set_x(x_root, XL, XR, x, y, val);
  }

  // (x, y) の値に val を作用: A[x][y] = op(A[x][y], val) (O(log X * log Y))
  void apply(Index x, Index y, S val) {
    assert(XL <= x && x < XR && YL <= y && y < YR);
    apply_x(x_root, XL, XR, x, y, val);
  }

  // (x, y) の値を取得 (O(log X * log Y))
  S get(Index x, Index y) const {
    assert(XL <= x && x < XR && YL <= y && y < YR);
    int xu = x_root;
    Index l = XL, r = XR;
    while (xu != -1 && !is_unit(l, r)) {
      Index m = midpoint(l, r);
      if (x < m) {
        xu = x_pool[xu].left;
        r = m;
      } else {
        xu = x_pool[xu].right;
        l = m;
      }
    }
    if (xu == -1)
      return e();
    return get_y(x_pool[xu].y_root, y);
  }

  // 矩形区間 [x1, x2) × [y1, y2) の総積を取得 (O(log X * log Y))
  S prod(Index x1, Index y1, Index x2, Index y2) const {
    if (x1 >= x2 || y1 >= y2)
      return e();
    assert(XL <= x1 && x2 <= XR && YL <= y1 && y2 <= YR);
    return prod_x(x_root, XL, XR, x1, x2, y1, y2);
  }

  // 全矩形領域 [XL, XR) × [YL, YR) の総積を取得 (O(1))
  S all_prod() const {
    if (x_root == -1 || x_pool[x_root].y_root == -1)
      return e();
    return y_pool[x_pool[x_root].y_root].val;
  }

  int x_node_count() const { return (int)x_pool.size(); }
  int y_node_count() const { return (int)y_pool.size(); }
  int size() const { return x_node_count() + y_node_count(); }

private:
  static inline bool is_unit(Index l, Index r) {
    return static_cast<uint64_t>(r) - static_cast<uint64_t>(l) == 1ULL;
  }

  static inline Index midpoint(Index l, Index r) {
    uint64_t diff = static_cast<uint64_t>(r) - static_cast<uint64_t>(l);
    return static_cast<Index>(static_cast<uint64_t>(l) + (diff >> 1));
  }

  int new_x_node() {
    x_pool.emplace_back();
    return (int)x_pool.size() - 1;
  }

  int new_y_node() {
    y_pool.emplace_back(e());
    return (int)y_pool.size() - 1;
  }

  S get_y(int yu, Index y) const {
    Index l = YL, r = YR;
    while (yu != -1 && !is_unit(l, r)) {
      Index m = midpoint(l, r);
      if (y < m) {
        yu = y_pool[yu].left;
        r = m;
      } else {
        yu = y_pool[yu].right;
        l = m;
      }
    }
    return (yu == -1 ? e() : y_pool[yu].val);
  }

  void update_y(int yu) {
    S lv = (y_pool[yu].left == -1 ? e() : y_pool[y_pool[yu].left].val);
    S rv = (y_pool[yu].right == -1 ? e() : y_pool[y_pool[yu].right].val);
    y_pool[yu].val = op(lv, rv);
  }

  int set_y(int yu, Index l, Index r, Index y, S val) {
    if (yu == -1)
      yu = new_y_node();
    if (is_unit(l, r)) {
      y_pool[yu].val = val;
      return yu;
    }
    Index m = midpoint(l, r);
    if (y < m) {
      int nxt = set_y(y_pool[yu].left, l, m, y, val);
      y_pool[yu].left = nxt;
    } else {
      int nxt = set_y(y_pool[yu].right, m, r, y, val);
      y_pool[yu].right = nxt;
    }
    update_y(yu);
    return yu;
  }

  int apply_y(int yu, Index l, Index r, Index y, S val) {
    if (yu == -1)
      yu = new_y_node();
    if (is_unit(l, r)) {
      y_pool[yu].val = op(y_pool[yu].val, val);
      return yu;
    }
    Index m = midpoint(l, r);
    if (y < m) {
      int nxt = apply_y(y_pool[yu].left, l, m, y, val);
      y_pool[yu].left = nxt;
    } else {
      int nxt = apply_y(y_pool[yu].right, m, r, y, val);
      y_pool[yu].right = nxt;
    }
    update_y(yu);
    return yu;
  }

  S prod_y(int yu, Index l, Index r, Index qy1, Index qy2) const {
    if (yu == -1 || qy2 <= l || r <= qy1)
      return e();
    if (qy1 <= l && r <= qy2)
      return y_pool[yu].val;
    Index m = midpoint(l, r);
    return op(prod_y(y_pool[yu].left, l, m, qy1, qy2),
              prod_y(y_pool[yu].right, m, r, qy1, qy2));
  }

  void set_x(int xu, Index l, Index r, Index x, Index y, S val) {
    if (is_unit(l, r)) {
      int ny = set_y(x_pool[xu].y_root, YL, YR, y, val);
      x_pool[xu].y_root = ny;
      return;
    }
    Index m = midpoint(l, r);
    if (x < m) {
      if (x_pool[xu].left == -1) {
        int nxt = new_x_node();
        x_pool[xu].left = nxt;
      }
      set_x(x_pool[xu].left, l, m, x, y, val);
    } else {
      if (x_pool[xu].right == -1) {
        int nxt = new_x_node();
        x_pool[xu].right = nxt;
      }
      set_x(x_pool[xu].right, m, r, x, y, val);
    }
    int lx = x_pool[xu].left, rx = x_pool[xu].right;
    S lv = (lx == -1 ? e() : get_y(x_pool[lx].y_root, y));
    S rv = (rx == -1 ? e() : get_y(x_pool[rx].y_root, y));
    int ny = set_y(x_pool[xu].y_root, YL, YR, y, op(lv, rv));
    x_pool[xu].y_root = ny;
  }

  void apply_x(int xu, Index l, Index r, Index x, Index y, S val) {
    int ny = apply_y(x_pool[xu].y_root, YL, YR, y, val);
    x_pool[xu].y_root = ny;
    if (is_unit(l, r))
      return;
    Index m = midpoint(l, r);
    if (x < m) {
      if (x_pool[xu].left == -1) {
        int nxt = new_x_node();
        x_pool[xu].left = nxt;
      }
      apply_x(x_pool[xu].left, l, m, x, y, val);
    } else {
      if (x_pool[xu].right == -1) {
        int nxt = new_x_node();
        x_pool[xu].right = nxt;
      }
      apply_x(x_pool[xu].right, m, r, x, y, val);
    }
  }

  S prod_x(int xu, Index l, Index r, Index qx1, Index qx2, Index qy1,
           Index qy2) const {
    if (xu == -1 || qx2 <= l || r <= qx1)
      return e();
    if (qx1 <= l && r <= qx2)
      return prod_y(x_pool[xu].y_root, YL, YR, qy1, qy2);
    Index m = midpoint(l, r);
    return op(prod_x(x_pool[xu].left, l, m, qx1, qx2, qy1, qy2),
              prod_x(x_pool[xu].right, m, r, qx1, qx2, qy1, qy2));
  }
};
```

</details>

---

#### LazyDynamicSegTree (遅延評価動的セグ木)
巨大な 1 次元座標範囲 `[L, R)`（$10^9$ や負座標）に対して、区間作用 (`apply(l, r, f)`)・区間取得 (`prod(l, r)`)・二分探索 (`max_right` / `min_left`) をオンデマンドに処理します。
`mapping(f, s, len)` に区間長 `len` が渡されるほか、省略可能な `init_node(l, r)` で未生成ノードの初期値（Range Add + Range Min の 0 初期化など）を指定できます。
- **ファイル**: `mylib/LazyDynamicSegTree.hpp`
- **計算量**: `set`, `get`, `apply`, `prod`, `max_right`, `min_left`: $O(\log(R - L))$ / `all_prod`: $O(1)$

```cpp
#include "mylib/LazyDynamicSegTree.hpp"

// Range Add + Range Sum の例
long long op(long long a, long long b) { return a + b; }
long long e() { return 0; }
long long mapping(long long f, long long s, long long len) { return s + f * len; }
long long composition(long long f, long long g) { return f + g; }
long long id() { return 0; }

LazyDynamicSegTree<long long, op, e, long long, mapping, composition, id> seg(0, 1000000000LL);
seg.apply(10, 100000000, 5);
long long s = seg.prod(0, 500);
```

<details>
<summary><b>ソースコードを展開 (LazyDynamicSegTree.hpp)</b></summary>

```cpp
#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <vector>

using namespace std;

// 遅延評価動的セグメント木 (Lazy Dynamic Segment Tree)
// 座標が 0 <= p < 10^9 や負値を含む巨大な範囲で、
// オンデマンドにノードを生成しながら区間作用 (Range Update) と区間取得 (Range Query)、
// およびセグ木上の二分探索 (max_right / min_left) を O(log(MAX_COORD)) で処理する。
//
// テンプレート引数:
//   S          : 要素の型
//   op         : S の結合演算
//   e          : S の単位元
//   F          : 作用素の型
//   mapping    : mapping(F f, S s, long long len) -> 区間長 len のノード値 s への作用
//   composition: composition(F f, F g) -> 先に g を適用し、その後に f を適用する合成作用素
//   id         : F の恒等写像
//   init_node  : (省略可) 未生成ノード [l, r) の初期値を返す関数 (Range Add + Range Min 等で 0 初期化したい場合に指定)
template <class S, S (*op)(S, S), S (*e)(), class F,
          S (*mapping)(F, S, long long), F (*composition)(F, F), F (*id)(),
          S (*init_node)(long long, long long) = nullptr>
struct LazyDynamicSegTree {
  using Index = long long;

  struct Node {
    S val;
    F lazy;
    int left, right;
    bool has_lazy;
    Node(S v, F lz)
        : val(v), lazy(lz), left(-1), right(-1), has_lazy(false) {}
  };

  Index L, R;
  vector<Node> pool;
  int root;

  LazyDynamicSegTree(Index max_range = (1LL << 30))
      : LazyDynamicSegTree(0, max_range) {}

  LazyDynamicSegTree(Index l, Index r) : L(l), R(r), root(-1) {
    assert(l <= r);
    clear();
  }

  void clear() {
    pool.clear();
    if (L < R) {
      root = new_node(L, R);
    } else {
      root = -1;
    }
  }

  void reserve(size_t cap) { pool.reserve(cap); }

  // p 番目の要素を x に更新 (O(log(MAX)))
  void set(Index p, S x) {
    assert(L <= p && p < R);
    set(root, L, R, p, x);
  }

  // p 番目の要素を取得 (O(log(MAX)))
  S get(Index p) {
    assert(L <= p && p < R);
    return get(root, L, R, p);
  }

  // p 番目の要素に作用素 f を適用 (O(log(MAX)))
  void apply(Index p, F f) {
    assert(L <= p && p < R);
    apply(root, L, R, p, p + 1, f);
  }

  // 半開区間 [l, r) に作用素 f を適用 (O(log(MAX)))
  void apply(Index l, Index r, F f) {
    if (l >= r)
      return;
    assert(L <= l && r <= R);
    apply(root, L, R, l, r, f);
  }

  // 半開区間 [l, r) の総積を取得 (O(log(MAX)))
  S prod(Index l, Index r) {
    if (l >= r)
      return e();
    assert(L <= l && r <= R);
    return prod(root, L, R, l, r);
  }

  // 全区間 [L, R) の総積を取得 (O(1))
  S all_prod() const { return root == -1 ? e() : pool[root].val; }

  // 二分探索: f(prod(l, r)) = true となる最大の r を求める (O(log(MAX)))
  template <class Pred> Index max_right(Index l, Pred f) {
    assert(L <= l && l <= R);
    assert(f(e()));
    if (l == R)
      return R;
    S current = e();
    return max_right(root, L, R, l, f, current);
  }

  // 二分探索: f(prod(l, r)) = true となる最小の l を求める (O(log(MAX)))
  template <class Pred> Index min_left(Index r, Pred f) {
    assert(L <= r && r <= R);
    assert(f(e()));
    if (r == L)
      return L;
    S current = e();
    return min_left(root, L, R, r, f, current);
  }

  int size() const { return (int)pool.size(); }

private:
  static inline bool is_unit(Index l, Index r) {
    return static_cast<uint64_t>(r) - static_cast<uint64_t>(l) == 1ULL;
  }

  static inline Index midpoint(Index l, Index r) {
    uint64_t diff = static_cast<uint64_t>(r) - static_cast<uint64_t>(l);
    return static_cast<Index>(static_cast<uint64_t>(l) + (diff >> 1));
  }

  static S default_val(Index l, Index r) {
    if constexpr (init_node != nullptr) {
      return init_node(l, r);
    } else {
      (void)l;
      (void)r;
      return e();
    }
  }

  int new_node(Index l, Index r) {
    pool.emplace_back(default_val(l, r), id());
    return (int)pool.size() - 1;
  }

  void all_apply(int u, Index l, Index r, F f) {
    pool[u].val = mapping(f, pool[u].val, r - l);
    if (!is_unit(l, r)) {
      if (pool[u].has_lazy) {
        pool[u].lazy = composition(f, pool[u].lazy);
      } else {
        pool[u].lazy = f;
        pool[u].has_lazy = true;
      }
    }
  }

  void push(int u, Index l, Index r) {
    if (is_unit(l, r))
      return;
    Index m = midpoint(l, r);
    if (pool[u].left == -1) {
      int nxt = new_node(l, m);
      pool[u].left = nxt;
    }
    if (pool[u].right == -1) {
      int nxt = new_node(m, r);
      pool[u].right = nxt;
    }
    if (pool[u].has_lazy) {
      all_apply(pool[u].left, l, m, pool[u].lazy);
      all_apply(pool[u].right, m, r, pool[u].lazy);
      pool[u].lazy = id();
      pool[u].has_lazy = false;
    }
  }

  void update(int u, Index l, Index m, Index r) {
    S lv = (pool[u].left == -1 ? default_val(l, m) : pool[pool[u].left].val);
    S rv = (pool[u].right == -1 ? default_val(m, r) : pool[pool[u].right].val);
    pool[u].val = op(lv, rv);
  }

  void set(int u, Index l, Index r, Index p, S x) {
    if (is_unit(l, r)) {
      pool[u].val = x;
      return;
    }
    push(u, l, r);
    Index m = midpoint(l, r);
    if (p < m) {
      set(pool[u].left, l, m, p, x);
    } else {
      set(pool[u].right, m, r, p, x);
    }
    update(u, l, m, r);
  }

  S get(int u, Index l, Index r, Index p) {
    if (u == -1)
      return default_val(p, p + 1);
    if (is_unit(l, r))
      return pool[u].val;
    if (pool[u].has_lazy)
      push(u, l, r);
    Index m = midpoint(l, r);
    if (p < m)
      return get(pool[u].left, l, m, p);
    else
      return get(pool[u].right, m, r, p);
  }

  void apply(int u, Index l, Index r, Index ql, Index qr, F f) {
    if (qr <= l || r <= ql)
      return;
    if (ql <= l && r <= qr) {
      all_apply(u, l, r, f);
      return;
    }
    push(u, l, r);
    Index m = midpoint(l, r);
    apply(pool[u].left, l, m, ql, qr, f);
    apply(pool[u].right, m, r, ql, qr, f);
    update(u, l, m, r);
  }

  S prod(int u, Index l, Index r, Index ql, Index qr) {
    if (qr <= l || r <= ql)
      return e();
    if (u == -1) {
      return default_val(max(l, ql), min(r, qr));
    }
    if (ql <= l && r <= qr)
      return pool[u].val;
    if (pool[u].has_lazy)
      push(u, l, r);
    Index m = midpoint(l, r);
    return op(prod(pool[u].left, l, m, ql, qr),
              prod(pool[u].right, m, r, ql, qr));
  }

  template <class Pred>
  Index max_right(int u, Index l, Index r, Index ql, Pred f, S &current) {
    if (r <= ql)
      return r;
    if (u == -1) {
      if constexpr (init_node == nullptr) {
        return r;
      } else {
        if (ql <= l) {
          S nxt = op(current, init_node(l, r));
          if (f(nxt)) {
            current = nxt;
            return r;
          }
          if (is_unit(l, r))
            return l;
        }
        Index m = midpoint(l, r);
        Index res = max_right(-1, l, m, ql, f, current);
        if (res < m)
          return res;
        return max_right(-1, m, r, ql, f, current);
      }
    }
    if (ql <= l) {
      S nxt = op(current, pool[u].val);
      if (f(nxt)) {
        current = nxt;
        return r;
      }
      if (is_unit(l, r))
        return l;
    }
    if (pool[u].has_lazy)
      push(u, l, r);
    Index m = midpoint(l, r);
    Index res = max_right(pool[u].left, l, m, ql, f, current);
    if (res < m)
      return res;
    return max_right(pool[u].right, m, r, ql, f, current);
  }

  template <class Pred>
  Index min_left(int u, Index l, Index r, Index qr, Pred f, S &current) {
    if (qr <= l)
      return l;
    if (u == -1) {
      if constexpr (init_node == nullptr) {
        return l;
      } else {
        if (r <= qr) {
          S nxt = op(init_node(l, r), current);
          if (f(nxt)) {
            current = nxt;
            return l;
          }
          if (is_unit(l, r))
            return r;
        }
        Index m = midpoint(l, r);
        Index res = min_left(-1, m, r, qr, f, current);
        if (res > m)
          return res;
        return min_left(-1, l, m, qr, f, current);
      }
    }
    if (r <= qr) {
      S nxt = op(pool[u].val, current);
      if (f(nxt)) {
        current = nxt;
        return l;
      }
      if (is_unit(l, r))
        return r;
    }
    if (pool[u].has_lazy)
      push(u, l, r);
    Index m = midpoint(l, r);
    Index res = min_left(pool[u].right, m, r, qr, f, current);
    if (res > m)
      return res;
    return min_left(pool[u].left, l, m, qr, f, current);
  }
};
```

</details>

---

#### LazyDynamicSegTree2D / LazyDynamicAddSum2D (遅延評価動的2次元セグ木)
用途に応じた 2 種類の動的 2 次元遅延データ構造を提供します。
- **ファイル**: `mylib/LazyDynamicSegTree2D.hpp`
- **含まれる構造体**:
  - **`LazyDynamicSegTree2D`**（動的四分木ベース）: Range Assign / Range Affine / Range Add + Min など任意の遅延作用素に対応。`mapping(f, s, h, w)` と省略可能な `init_node(xl, xr, yl, yr)` を持ちます。
  - **`LazyDynamicAddSum2D<T>`**（タグ永続型 2D セグ木のセグ木）: 矩形加算 + 矩形和に特化し、$10^9 \times 10^9$ の巨大座標や細長い矩形に対しても確実に 1 クエリ $O(\log X \log Y)$ で処理します。

```cpp
#include "mylib/LazyDynamicSegTree2D.hpp"

// 1. 矩形加算 + 矩形和 (10^9 × 10^9 でも常に高速)
LazyDynamicAddSum2D<long long> seg(1000000000LL, 1000000000LL);
seg.add(10, 20, 1000000, 2000000, 3);
long long total = seg.sum(0, 0, 500000, 500000);
```

<details>
<summary><b>ソースコードを展開 (LazyDynamicSegTree2D.hpp)</b></summary>

```cpp
#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <vector>

using namespace std;

// 1. 遅延評価動的 2 次元セグメント木 (動的四分木ベース / Lazy Dynamic Quadtree)
// 矩形区間 [x1, x2) × [y1, y2) に対する任意の遅延作用 (Range Assign, Range Affine,
// Range Add + Min/Max 等) と矩形集約クエリに対応します。
// ※ 矩形加算 + 矩形和だけを高速に処理したい場合は下の LazyDynamicAddSum2D を推奨します。
//
// mapping(F f, S s, long long h, long long w): 高さ h × 幅 w の矩形領域 s への作用
// init_node(xl, xr, yl, yr): (省略可) 未生成ノードの初期値
template <class S, S (*op)(S, S), S (*e)(), class F,
          S (*mapping)(F, S, long long, long long), F (*composition)(F, F),
          F (*id)(),
          S (*init_node)(long long, long long, long long, long long) = nullptr>
struct LazyDynamicSegTree2D {
  using Index = long long;

  struct Node {
    S val;
    F lazy;
    int ch[4];
    bool has_lazy;
    Node(S v, F lz)
        : val(v), lazy(lz), ch{-1, -1, -1, -1}, has_lazy(false) {}
  };

  Index XL, XR, YL, YR;
  vector<Node> pool;
  int root;

  LazyDynamicSegTree2D(Index max_x = (1LL << 15), Index max_y = (1LL << 15))
      : LazyDynamicSegTree2D(0, max_x, 0, max_y) {}

  LazyDynamicSegTree2D(Index xl, Index xr, Index yl, Index yr)
      : XL(xl), XR(xr), YL(yl), YR(yr), root(-1) {
    assert(xl <= xr && yl <= yr);
    clear();
  }

  void clear() {
    pool.clear();
    if (XL < XR && YL < YR) {
      root = new_node(XL, XR, YL, YR);
    } else {
      root = -1;
    }
  }

  void reserve(size_t cap) { pool.reserve(cap); }

  // (x, y) を val に更新
  void set(Index x, Index y, S val) {
    assert(XL <= x && x < XR && YL <= y && y < YR);
    set(root, XL, XR, YL, YR, x, y, val);
  }

  // (x, y) の値を取得
  S get(Index x, Index y) {
    assert(XL <= x && x < XR && YL <= y && y < YR);
    return get(root, XL, XR, YL, YR, x, y);
  }

  // 矩形区間 [x1, x2) × [y1, y2) に作用素 f を適用
  void apply(Index x1, Index y1, Index x2, Index y2, F f) {
    if (x1 >= x2 || y1 >= y2)
      return;
    assert(XL <= x1 && x2 <= XR && YL <= y1 && y2 <= YR);
    apply(root, XL, XR, YL, YR, x1, y1, x2, y2, f);
  }

  // 矩形区間 [x1, x2) × [y1, y2) の総積を取得
  S prod(Index x1, Index y1, Index x2, Index y2) {
    if (x1 >= x2 || y1 >= y2)
      return e();
    assert(XL <= x1 && x2 <= XR && YL <= y1 && y2 <= YR);
    return prod(root, XL, XR, YL, YR, x1, y1, x2, y2);
  }

  // 全矩形領域の総積を取得 (O(1))
  S all_prod() const { return root == -1 ? e() : pool[root].val; }

  int size() const { return (int)pool.size(); }

private:
  static inline bool is_unit(Index l, Index r) {
    return static_cast<uint64_t>(r) - static_cast<uint64_t>(l) == 1ULL;
  }

  static inline Index midpoint(Index l, Index r) {
    uint64_t diff = static_cast<uint64_t>(r) - static_cast<uint64_t>(l);
    return static_cast<Index>(static_cast<uint64_t>(l) + (diff >> 1));
  }

  static S default_val(Index xl, Index xr, Index yl, Index yr) {
    if constexpr (init_node != nullptr) {
      return init_node(xl, xr, yl, yr);
    } else {
      (void)xl;
      (void)xr;
      (void)yl;
      (void)yr;
      return e();
    }
  }

  int new_node(Index xl, Index xr, Index yl, Index yr) {
    pool.emplace_back(default_val(xl, xr, yl, yr), id());
    return (int)pool.size() - 1;
  }

  static void child_bounds(Index xl, Index xr, Index yl, Index yr, Index xs[2],
                           int &nx, Index ys[2], int &ny) {
    bool ux = is_unit(xl, xr), uy = is_unit(yl, yr);
    xs[0] = xl;
    xs[1] = ux ? xr : midpoint(xl, xr);
    nx = ux ? 1 : 2;
    ys[0] = yl;
    ys[1] = uy ? yr : midpoint(yl, yr);
    ny = uy ? 1 : 2;
  }

  void all_apply(int u, Index xl, Index xr, Index yl, Index yr, F f) {
    pool[u].val = mapping(f, pool[u].val, xr - xl, yr - yl);
    if (!(is_unit(xl, xr) && is_unit(yl, yr))) {
      if (pool[u].has_lazy) {
        pool[u].lazy = composition(f, pool[u].lazy);
      } else {
        pool[u].lazy = f;
        pool[u].has_lazy = true;
      }
    }
  }

  void push(int u, Index xl, Index xr, Index yl, Index yr) {
    if (is_unit(xl, xr) && is_unit(yl, yr))
      return;
    Index xs[2], ys[2];
    int nx, ny;
    child_bounds(xl, xr, yl, yr, xs, nx, ys, ny);

    for (int ix = 0; ix < nx; ++ix) {
      Index cxl = xs[ix], cxr = (ix + 1 < nx ? xs[ix + 1] : xr);
      for (int iy = 0; iy < ny; ++iy) {
        Index cyl = ys[iy], cyr = (iy + 1 < ny ? ys[iy + 1] : yr);
        int cid = ix * 2 + iy;
        if (pool[u].ch[cid] == -1) {
          int nxt = new_node(cxl, cxr, cyl, cyr);
          pool[u].ch[cid] = nxt;
        }
        if (pool[u].has_lazy) {
          all_apply(pool[u].ch[cid], cxl, cxr, cyl, cyr, pool[u].lazy);
        }
      }
    }
    pool[u].lazy = id();
    pool[u].has_lazy = false;
  }

  void update(int u, Index xl, Index xr, Index yl, Index yr) {
    Index xs[2], ys[2];
    int nx, ny;
    child_bounds(xl, xr, yl, yr, xs, nx, ys, ny);

    S res = e();
    bool first = true;
    for (int ix = 0; ix < nx; ++ix) {
      Index cxl = xs[ix], cxr = (ix + 1 < nx ? xs[ix + 1] : xr);
      for (int iy = 0; iy < ny; ++iy) {
        Index cyl = ys[iy], cyr = (iy + 1 < ny ? ys[iy + 1] : yr);
        int cid = ix * 2 + iy;
        int cu = pool[u].ch[cid];
        S cv = (cu == -1 ? default_val(cxl, cxr, cyl, cyr) : pool[cu].val);
        if (first) {
          res = cv;
          first = false;
        } else {
          res = op(res, cv);
        }
      }
    }
    pool[u].val = res;
  }

  void set(int u, Index xl, Index xr, Index yl, Index yr, Index x, Index y,
           S val) {
    if (is_unit(xl, xr) && is_unit(yl, yr)) {
      pool[u].val = val;
      return;
    }
    push(u, xl, xr, yl, yr);
    Index xs[2], ys[2];
    int nx, ny;
    child_bounds(xl, xr, yl, yr, xs, nx, ys, ny);

    int ix = (nx == 2 && x >= xs[1]) ? 1 : 0;
    int iy = (ny == 2 && y >= ys[1]) ? 1 : 0;
    Index cxl = xs[ix], cxr = (ix + 1 < nx ? xs[ix + 1] : xr);
    Index cyl = ys[iy], cyr = (iy + 1 < ny ? ys[iy + 1] : yr);
    set(pool[u].ch[ix * 2 + iy], cxl, cxr, cyl, cyr, x, y, val);
    update(u, xl, xr, yl, yr);
  }

  S get(int u, Index xl, Index xr, Index yl, Index yr, Index x, Index y) {
    if (u == -1)
      return default_val(x, x + 1, y, y + 1);
    if (is_unit(xl, xr) && is_unit(yl, yr))
      return pool[u].val;
    if (pool[u].has_lazy)
      push(u, xl, xr, yl, yr);
    Index xs[2], ys[2];
    int nx, ny;
    child_bounds(xl, xr, yl, yr, xs, nx, ys, ny);

    int ix = (nx == 2 && x >= xs[1]) ? 1 : 0;
    int iy = (ny == 2 && y >= ys[1]) ? 1 : 0;
    Index cxl = xs[ix], cxr = (ix + 1 < nx ? xs[ix + 1] : xr);
    Index cyl = ys[iy], cyr = (iy + 1 < ny ? ys[iy + 1] : yr);
    return get(pool[u].ch[ix * 2 + iy], cxl, cxr, cyl, cyr, x, y);
  }

  void apply(int u, Index xl, Index xr, Index yl, Index yr, Index qx1,
             Index qy1, Index qx2, Index qy2, F f) {
    if (qx2 <= xl || xr <= qx1 || qy2 <= yl || yr <= qy1)
      return;
    if (qx1 <= xl && xr <= qx2 && qy1 <= yl && yr <= qy2) {
      all_apply(u, xl, xr, yl, yr, f);
      return;
    }
    push(u, xl, xr, yl, yr);
    Index xs[2], ys[2];
    int nx, ny;
    child_bounds(xl, xr, yl, yr, xs, nx, ys, ny);

    for (int ix = 0; ix < nx; ++ix) {
      Index cxl = xs[ix], cxr = (ix + 1 < nx ? xs[ix + 1] : xr);
      for (int iy = 0; iy < ny; ++iy) {
        Index cyl = ys[iy], cyr = (iy + 1 < ny ? ys[iy + 1] : yr);
        apply(pool[u].ch[ix * 2 + iy], cxl, cxr, cyl, cyr, qx1, qy1, qx2, qy2,
              f);
      }
    }
    update(u, xl, xr, yl, yr);
  }

  S prod(int u, Index xl, Index xr, Index yl, Index yr, Index qx1, Index qy1,
         Index qx2, Index qy2) {
    if (qx2 <= xl || xr <= qx1 || qy2 <= yl || yr <= qy1)
      return e();
    if (u == -1) {
      return default_val(max(xl, qx1), min(xr, qx2), max(yl, qy1),
                         min(yr, qy2));
    }
    if (qx1 <= xl && xr <= qx2 && qy1 <= yl && yr <= qy2)
      return pool[u].val;
    if (pool[u].has_lazy)
      push(u, xl, xr, yl, yr);

    Index xs[2], ys[2];
    int nx, ny;
    child_bounds(xl, xr, yl, yr, xs, nx, ys, ny);

    S res = e();
    bool first = true;
    for (int ix = 0; ix < nx; ++ix) {
      Index cxl = xs[ix], cxr = (ix + 1 < nx ? xs[ix + 1] : xr);
      for (int iy = 0; iy < ny; ++iy) {
        Index cyl = ys[iy], cyr = (iy + 1 < ny ? ys[iy + 1] : yr);
        S cv = prod(pool[u].ch[ix * 2 + iy], cxl, cxr, cyl, cyr, qx1, qy1,
                    qx2, qy2);
        if (first) {
          res = cv;
          first = false;
        } else {
          res = op(res, cv);
        }
      }
    }
    return res;
  }
};

// 2. 矩形加算・矩形和特化 タグ永続型動的 2 次元セグメント木 (LazyDynamicAddSum2D)
// 10^9 × 10^9 以上の巨大座標や細長い矩形に対しても、1 クエリあたり必ず O(log X * log Y) で
// 矩形加算 (add) と矩形総和 (sum) を処理できる (push 不要のため高速かつ省メモリ)。
template <typename T = long long> struct LazyDynamicAddSum2D {
  using Index = long long;

  struct YNode {
    T add_tag;
    T sub_sum;
    int left, right;
    YNode() : add_tag(0), sub_sum(0), left(-1), right(-1) {}
  };

  struct XNode {
    int left, right;
    int y_tag_root;
    int y_sub_root;
    XNode() : left(-1), right(-1), y_tag_root(-1), y_sub_root(-1) {}
  };

  Index XL, XR, YL, YR;
  vector<XNode> x_pool;
  vector<YNode> y_pool;
  int x_root;

  LazyDynamicAddSum2D(Index max_x = (1LL << 30), Index max_y = (1LL << 30))
      : LazyDynamicAddSum2D(0, max_x, 0, max_y) {}

  LazyDynamicAddSum2D(Index xl, Index xr, Index yl, Index yr)
      : XL(xl), XR(xr), YL(yl), YR(yr), x_root(-1) {
    assert(xl <= xr && yl <= yr);
    clear();
  }

  void clear() {
    x_pool.clear();
    y_pool.clear();
    if (XL < XR && YL < YR) {
      x_root = new_x_node();
    } else {
      x_root = -1;
    }
  }

  void reserve(size_t x_cap, size_t y_cap) {
    x_pool.reserve(x_cap);
    y_pool.reserve(y_cap);
  }

  // 矩形区間 [x1, x2) × [y1, y2) の全要素に val を加算 (O(log X * log Y))
  void add(Index x1, Index y1, Index x2, Index y2, T val) {
    if (x1 >= x2 || y1 >= y2 || val == T(0))
      return;
    assert(XL <= x1 && x2 <= XR && YL <= y1 && y2 <= YR);
    add_x(x_root, XL, XR, x1, x2, y1, y2, val);
  }

  // 矩形区間 [x1, x2) × [y1, y2) の総和を取得 (O(log X * log Y))
  T sum(Index x1, Index y1, Index x2, Index y2) const {
    if (x1 >= x2 || y1 >= y2)
      return T(0);
    assert(XL <= x1 && x2 <= XR && YL <= y1 && y2 <= YR);
    return sum_x(x_root, XL, XR, x1, x2, y1, y2);
  }

  // 1 点 (x, y) の値を取得 (O(log X * log Y))
  T get(Index x, Index y) const {
    assert(XL <= x && x < XR && YL <= y && y < YR);
    return sum(x, y, x + 1, y + 1);
  }

  // 全矩形領域の総和を取得 (O(log Y))
  T all_sum() const {
    if (x_root == -1)
      return T(0);
    return sum_x(x_root, XL, XR, XL, XR, YL, YR);
  }

  int x_node_count() const { return (int)x_pool.size(); }
  int y_node_count() const { return (int)y_pool.size(); }
  int size() const { return x_node_count() + y_node_count(); }

private:
  static inline Index midpoint(Index l, Index r) {
    uint64_t diff = static_cast<uint64_t>(r) - static_cast<uint64_t>(l);
    return static_cast<Index>(static_cast<uint64_t>(l) + (diff >> 1));
  }

  int new_x_node() {
    x_pool.emplace_back();
    return (int)x_pool.size() - 1;
  }

  int new_y_node() {
    y_pool.emplace_back();
    return (int)y_pool.size() - 1;
  }

  int add_y(int yu, Index l, Index r, Index qy1, Index qy2, T val) {
    if (qy2 <= l || r <= qy1)
      return yu;
    if (yu == -1)
      yu = new_y_node();
    if (qy1 <= l && r <= qy2) {
      y_pool[yu].add_tag += val;
      return yu;
    }
    Index ov = min(r, qy2) - max(l, qy1);
    y_pool[yu].sub_sum += val * static_cast<T>(ov);
    Index m = midpoint(l, r);
    int nl = add_y(y_pool[yu].left, l, m, qy1, qy2, val);
    y_pool[yu].left = nl;
    int nr = add_y(y_pool[yu].right, m, r, qy1, qy2, val);
    y_pool[yu].right = nr;
    return yu;
  }

  T sum_y(int yu, Index l, Index r, Index qy1, Index qy2) const {
    if (yu == -1 || qy2 <= l || r <= qy1)
      return T(0);
    Index ov = min(r, qy2) - max(l, qy1);
    T res = y_pool[yu].add_tag * static_cast<T>(ov);
    if (qy1 <= l && r <= qy2) {
      return res + y_pool[yu].sub_sum;
    }
    Index m = midpoint(l, r);
    res += sum_y(y_pool[yu].left, l, m, qy1, qy2);
    res += sum_y(y_pool[yu].right, m, r, qy1, qy2);
    return res;
  }

  void add_x(int xu, Index l, Index r, Index qx1, Index qx2, Index qy1,
             Index qy2, T val) {
    if (qx2 <= l || r <= qx1)
      return;
    if (qx1 <= l && r <= qx2) {
      int nt = add_y(x_pool[xu].y_tag_root, YL, YR, qy1, qy2, val);
      x_pool[xu].y_tag_root = nt;
      return;
    }
    Index ov = min(r, qx2) - max(l, qx1);
    int ns = add_y(x_pool[xu].y_sub_root, YL, YR, qy1, qy2,
                   val * static_cast<T>(ov));
    x_pool[xu].y_sub_root = ns;

    Index m = midpoint(l, r);
    if (qx1 < m) {
      if (x_pool[xu].left == -1) {
        int nxt = new_x_node();
        x_pool[xu].left = nxt;
      }
      add_x(x_pool[xu].left, l, m, qx1, qx2, qy1, qy2, val);
    }
    if (m < qx2) {
      if (x_pool[xu].right == -1) {
        int nxt = new_x_node();
        x_pool[xu].right = nxt;
      }
      add_x(x_pool[xu].right, m, r, qx1, qx2, qy1, qy2, val);
    }
  }

  T sum_x(int xu, Index l, Index r, Index qx1, Index qx2, Index qy1,
          Index qy2) const {
    if (xu == -1 || qx2 <= l || r <= qx1)
      return T(0);
    Index ov = min(r, qx2) - max(l, qx1);
    T res = static_cast<T>(ov) * sum_y(x_pool[xu].y_tag_root, YL, YR, qy1, qy2);
    if (qx1 <= l && r <= qx2) {
      return res + sum_y(x_pool[xu].y_sub_root, YL, YR, qy1, qy2);
    }
    Index m = midpoint(l, r);
    res += sum_x(x_pool[xu].left, l, m, qx1, qx2, qy1, qy2);
    res += sum_x(x_pool[xu].right, m, r, qx1, qx2, qy1, qy2);
    return res;
  }
};
```

</details>

---

#### LazyPersistentSegTree (完全永続遅延セグ木)
ACL の `lazy_segtree` と同一の型シグネチャで、過去バージョンの保持・分岐・`copy_range`（別バージョンの区間コピー）までサポートする完全永続遅延セグメント木です。
Copy-on-Push 方式により更新 (`apply`, `set`, `copy_range`) は $O(\log N)$ の新ノード生成のみで過去の全バージョンを破壊せず、参照 (`get`, `prod`, `max_right`, `min_left`) は一切ノードを増やさず `const` で $O(\log N)$ 動作します。
- **ファイル**: `mylib/LazyPersistentSegTree.hpp`
- **計算量**: `build` $O(N)$ / `set`, `apply`, `copy_range`, `get`, `prod`, `max_right`, `min_left` $O(\log N)$ / `all_prod` $O(1)$

```cpp
#include "mylib/LazyPersistentSegTree.hpp"

struct S { long long sum, len; };
struct F { long long a, b; }; // x -> a*x + b

S op(S x, S y) { return {x.sum + y.sum, x.len + y.len}; }
S e() { return {0, 0}; }
S mapping(F f, S s) { return {f.a * s.sum + f.b * s.len, s.len}; }
F composition(F f, F g) { return {f.a * g.a, f.a * g.b + f.b}; }
F id() { return {1, 0}; }

LazyPersistentSegTree<S, op, e, F, mapping, composition, id> pst;
int v0 = pst.build(init_vec);
int v1 = pst.apply(v0, 2, 8, {2, 1});       // v0 は壊れない
int v2 = pst.copy_range(v1, v0, 3, 6);        // v1 の [3, 6) を v0 の [3, 6) で置換
long long ans0 = pst.prod(v0, 0, 10).sum;     // v0 参照
long long ans2 = pst.prod(v2, 0, 10).sum;     // v2 参照
```

<details>
<summary><b>ソースコードを展開 (LazyPersistentSegTree.hpp)</b></summary>

```cpp
#pragma once
#include <algorithm>
#include <cassert>
#include <vector>

using namespace std;

// 完全永続遅延セグメント木 (Fully Persistent Lazy Segment Tree - ACL lazy_segtree 互換)
// Copy-on-Push 方式により、任意の過去バージョンに対して区間作用・1点更新・区間コピーを行い
// 新しい根ノードのインデックス (version) を O(log N) で返す。
// get / prod / max_right / min_left の参照系クエリは一切ノードを生成しない (const, 空間 O(1))。
//
// テンプレート引数:
//   S          : 要素の型
//   op         : 2つの S を結合する演算
//   e          : 単位元を返す関数
//   F          : 作用素の型
//   mapping    : mapping(F f, S s)
//   composition: composition(F f, F g) (先に g を適用し、その後に f を適用)
//   id         : 恒等写像を返す関数
template <class S, S (*op)(S, S), S (*e)(), class F, S (*mapping)(F, S),
          F (*composition)(F, F), F (*id)()>
struct LazyPersistentSegTree {
  struct Node {
    S val;
    F lazy;
    int left, right;
    bool has_lazy;
    Node(S v, F lz, int l, int r, bool hl)
        : val(v), lazy(lz), left(l), right(r), has_lazy(hl) {}
  };

  int n;
  vector<Node> pool;

  LazyPersistentSegTree() : n(0) {}
  explicit LazyPersistentSegTree(int n) : n(n) { assert(n >= 0); }

  void reserve(size_t cap) { pool.reserve(cap); }
  void clear() {
    n = 0;
    pool.clear();
  }

  int size() const { return n; }
  int node_count() const { return (int)pool.size(); }

  // 初期配列 v から初期バージョン (根ノードID) を O(N) で構築
  int build(const vector<S> &v) {
    n = (int)v.size();
    if (n == 0)
      return -1;
    return build_rec(0, n, v);
  }

  // 空 (すべて e()) の初期バージョン (根ノードID) を作成 (O(N))
  int build_empty(int size) {
    assert(size >= 0);
    n = size;
    if (n == 0)
      return -1;
    return build_empty_rec(0, n);
  }

  // version root をベースに A[p] = x とした新しい根IDを返す (O(log N))
  int set(int root, int p, S x) {
    assert(0 <= p && p < n);
    assert(root != -1);
    return set_rec(root, 0, n, p, x);
  }

  // version root をベースに A[p] = mapping(f, A[p]) とした新しい根IDを返す (O(log N))
  int apply(int root, int p, F f) {
    assert(0 <= p && p < n);
    return apply(root, p, p + 1, f);
  }

  // version root をベースに区間 [l, r) に作用素 f を適用した新しい根IDを返す (O(log N))
  int apply(int root, int l, int r, F f) {
    assert(0 <= l && l <= r && r <= n);
    if (l == r)
      return root;
    assert(root != -1);
    return apply_rec(root, 0, n, l, r, f);
  }

  // version dst_root の区間 [l, r) を src_root の同じ区間で上書きした新しい根IDを返す (O(log N))
  int copy_range(int dst_root, int src_root, int l, int r) {
    assert(0 <= l && l <= r && r <= n);
    if (l == r)
      return dst_root;
    assert(dst_root != -1 && src_root != -1);
    return copy_rec(dst_root, src_root, 0, n, l, r);
  }

  // version root における A[p] を取得 (ノード生成なし, O(log N))
  S get(int root, int p) const {
    assert(0 <= p && p < n);
    assert(root != -1);
    int u = root;
    int l = 0, r = n;
    bool has_acc = false;
    F acc = id();
    while (r - l > 1) {
      if (pool[u].has_lazy) {
        acc = has_acc ? composition(acc, pool[u].lazy) : pool[u].lazy;
        has_acc = true;
      }
      int m = l + (r - l) / 2;
      if (p < m) {
        u = pool[u].left;
        r = m;
      } else {
        u = pool[u].right;
        l = m;
      }
    }
    return has_acc ? mapping(acc, pool[u].val) : pool[u].val;
  }

  // version root における半開区間 [l, r) の総積を取得 (ノード生成なし, O(log N))
  S prod(int root, int l, int r) const {
    assert(0 <= l && l <= r && r <= n);
    if (l == r)
      return e();
    assert(root != -1);
    return prod_rec(root, 0, n, l, r, false, id());
  }

  // version root の全区間の総積を取得 (O(1))
  S all_prod(int root) const {
    if (n == 0 || root == -1)
      return e();
    return pool[root].val;
  }

  // version root 上での二分探索: f(prod(root, l, r)) = true となる最大の r (O(log N))
  template <class Pred> int max_right(int root, int l, Pred f) const {
    assert(0 <= l && l <= n);
    assert(f(e()));
    if (l == n)
      return n;
    assert(root != -1);
    S current = e();
    return max_right_rec(root, 0, n, l, f, current, false, id());
  }

  // version root 上での二分探索: f(prod(root, l, r)) = true となる最小の l (O(log N))
  template <class Pred> int min_left(int root, int r, Pred f) const {
    assert(0 <= r && r <= n);
    assert(f(e()));
    if (r == 0)
      return 0;
    assert(root != -1);
    S current = e();
    return min_left_rec(root, 0, n, r, f, current, false, id());
  }

private:
  int make_leaf(S val) {
    pool.emplace_back(val, id(), -1, -1, false);
    return (int)pool.size() - 1;
  }

  int make_node(int lc, int rc) {
    S val = op(pool[lc].val, pool[rc].val);
    pool.emplace_back(val, id(), lc, rc, false);
    return (int)pool.size() - 1;
  }

  int build_rec(int l, int r, const vector<S> &v) {
    if (r - l == 1)
      return make_leaf(v[l]);
    int m = l + (r - l) / 2;
    int lc = build_rec(l, m, v);
    int rc = build_rec(m, r, v);
    return make_node(lc, rc);
  }

  int build_empty_rec(int l, int r) {
    if (r - l == 1)
      return make_leaf(e());
    int m = l + (r - l) / 2;
    int lc = build_empty_rec(l, m);
    int rc = build_empty_rec(m, r);
    return make_node(lc, rc);
  }

  int clone_apply(int u, F f) {
    Node nd = pool[u]; // pool 拡張前に値コピー
    nd.val = mapping(f, nd.val);
    if (nd.left != -1) {
      nd.lazy = nd.has_lazy ? composition(f, nd.lazy) : f;
      nd.has_lazy = true;
    }
    pool.push_back(nd);
    return (int)pool.size() - 1;
  }

  pair<int, int> clone_push(int u) {
    int lc = pool[u].left;
    int rc = pool[u].right;
    bool hl = pool[u].has_lazy;
    if (!hl)
      return {lc, rc};
    F lz = pool[u].lazy;
    int nlc = clone_apply(lc, lz);
    int nrc = clone_apply(rc, lz);
    return {nlc, nrc};
  }

  int set_rec(int u, int l, int r, int p, S x) {
    if (r - l == 1)
      return make_leaf(x);
    auto [lc, rc] = clone_push(u);
    int m = l + (r - l) / 2;
    if (p < m) {
      lc = set_rec(lc, l, m, p, x);
    } else {
      rc = set_rec(rc, m, r, p, x);
    }
    return make_node(lc, rc);
  }

  int apply_rec(int u, int l, int r, int ql, int qr, F f) {
    if (qr <= l || r <= ql)
      return u;
    if (ql <= l && r <= qr)
      return clone_apply(u, f);
    auto [lc, rc] = clone_push(u);
    int m = l + (r - l) / 2;
    int nlc = apply_rec(lc, l, m, ql, qr, f);
    int nrc = apply_rec(rc, m, r, ql, qr, f);
    return make_node(nlc, nrc);
  }

  int copy_rec(int du, int su, int l, int r, int ql, int qr) {
    if (qr <= l || r <= ql)
      return du;
    if (ql <= l && r <= qr)
      return su;
    auto [dlc, drc] = clone_push(du);
    auto [slc, src] = clone_push(su);
    int m = l + (r - l) / 2;
    int nlc = copy_rec(dlc, slc, l, m, ql, qr);
    int nrc = copy_rec(drc, src, m, r, ql, qr);
    return make_node(nlc, nrc);
  }

  void combine_acc(int u, bool has_acc, const F &acc, bool &out_has,
                   F &out_acc) const {
    if (!pool[u].has_lazy) {
      out_has = has_acc;
      out_acc = acc;
    } else if (!has_acc) {
      out_has = true;
      out_acc = pool[u].lazy;
    } else {
      out_has = true;
      out_acc = composition(acc, pool[u].lazy);
    }
  }

  S prod_rec(int u, int l, int r, int ql, int qr, bool has_acc, F acc) const {
    if (qr <= l || r <= ql)
      return e();
    if (ql <= l && r <= qr)
      return has_acc ? mapping(acc, pool[u].val) : pool[u].val;
    bool nhas = false;
    F nacc = id();
    combine_acc(u, has_acc, acc, nhas, nacc);
    int m = l + (r - l) / 2;
    return op(prod_rec(pool[u].left, l, m, ql, qr, nhas, nacc),
              prod_rec(pool[u].right, m, r, ql, qr, nhas, nacc));
  }

  template <class Pred>
  int max_right_rec(int u, int l, int r, int ql, Pred f, S &current,
                    bool has_acc, F acc) const {
    if (r <= ql)
      return r;
    if (ql <= l) {
      S v = has_acc ? mapping(acc, pool[u].val) : pool[u].val;
      S nxt = op(current, v);
      if (f(nxt)) {
        current = nxt;
        return r;
      }
      if (r - l == 1)
        return l;
    }
    bool nhas = false;
    F nacc = id();
    combine_acc(u, has_acc, acc, nhas, nacc);
    int m = l + (r - l) / 2;
    int res = max_right_rec(pool[u].left, l, m, ql, f, current, nhas, nacc);
    if (res < m)
      return res;
    return max_right_rec(pool[u].right, m, r, ql, f, current, nhas, nacc);
  }

  template <class Pred>
  int min_left_rec(int u, int l, int r, int qr, Pred f, S &current,
                   bool has_acc, F acc) const {
    if (qr <= l)
      return l;
    if (r <= qr) {
      S v = has_acc ? mapping(acc, pool[u].val) : pool[u].val;
      S nxt = op(v, current);
      if (f(nxt)) {
        current = nxt;
        return l;
      }
      if (r - l == 1)
        return r;
    }
    bool nhas = false;
    F nacc = id();
    combine_acc(u, has_acc, acc, nhas, nacc);
    int m = l + (r - l) / 2;
    int res = min_left_rec(pool[u].right, m, r, qr, f, current, nhas, nacc);
    if (res > m)
      return res;
    return min_left_rec(pool[u].left, l, m, qr, f, current, nhas, nacc);
  }
};
```

</details>

---

#### PersistentSegTree2D (完全永続2次元セグ木)
巨大な 2 次元座標範囲 `[XL, XR) × [YL, YR)`（負座標や $10^9$ 級対応）に対して、過去のあらゆるバージョン (root ID) を保持したまま 1 点更新 (`set` / `apply`) と矩形領域クエリ (`prod`) を $O(\log X \log Y)$ で処理します。参照クエリは一切ノードを生成しません。
- **ファイル**: `mylib/PersistentSegTree2D.hpp`
- **計算量**: `build` $O(HW \log H)$ / `set`, `apply`, `get`, `prod` $O(\log X \log Y)$ / `all_prod` $O(1)$

```cpp
#include "mylib/PersistentSegTree2D.hpp"

long long op(long long a, long long b) { return a + b; }
long long e() { return 0; }

PersistentSegTree2D<long long, op, e> pst(1000000000LL, 1000000000LL);
int v0 = pst.empty_root();
int v1 = pst.apply(v0, 10, 20, 5);
int v2 = pst.set(v1, 10, 20, 12);
long long a1 = pst.prod(v1, 0, 0, 100, 100); // 5
long long a2 = pst.prod(v2, 0, 0, 100, 100); // 12
```

<details>
<summary><b>ソースコードを展開 (PersistentSegTree2D.hpp)</b></summary>

```cpp
#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <vector>

using namespace std;

// 完全永続 2 次元セグメント木 (Fully Persistent 2D Segment Tree)
// 座標範囲 [XL, XR) × [YL, YR) (例: 10^9 × 10^9 や負座標) に対して、
// 過去のあらゆるバージョン (root ID) を保持したまま 1 点更新 (set / apply) と
// 矩形領域クエリ (prod) を O(log X * log Y) で処理する。参照クエリはノードを生成しない。
// 注意: 演算 op は可換 (op(a, b) == op(b, a)) である必要があります。
//
// S: 要素の型
// op: 2つの S を結合する可換演算
// e: 単位元を返す関数
template <class S, S (*op)(S, S), S (*e)()> struct PersistentSegTree2D {
  using Index = long long;

  struct YNode {
    S val;
    int left, right;
    YNode(S v, int l, int r) : val(v), left(l), right(r) {}
  };

  struct XNode {
    int left, right;
    int y_root;
    XNode(int l, int r, int yr) : left(l), right(r), y_root(yr) {}
  };

  Index XL, XR, YL, YR;
  vector<XNode> x_pool;
  vector<YNode> y_pool;

  PersistentSegTree2D(Index max_x = (1LL << 30), Index max_y = (1LL << 30))
      : PersistentSegTree2D(0, max_x, 0, max_y) {}

  PersistentSegTree2D(Index xl, Index xr, Index yl, Index yr)
      : XL(xl), XR(xr), YL(yl), YR(yr) {
    assert(xl <= xr && yl <= yr);
  }

  // 空 (すべて e()) の初期バージョン (根ノードID = -1) を返す
  int empty_root() const { return -1; }

  void clear() {
    x_pool.clear();
    y_pool.clear();
  }

  void reserve(size_t x_cap, size_t y_cap) {
    x_pool.reserve(x_cap);
    y_pool.reserve(y_cap);
  }

  // 2次元配列 v から初期バージョンを O(HW log H) で構築 (座標範囲も [0, H) × [0, W) に設定)
  int build(const vector<vector<S>> &v) {
    XL = 0;
    XR = (Index)v.size();
    YL = 0;
    YR = (XR == 0 ? 0 : (Index)v[0].size());
    if (XL == XR || YL == YR)
      return -1;
    for (Index i = 1; i < XR; ++i) {
      assert((Index)v[i].size() == YR);
    }
    return build_x(0, XR, v);
  }

  // version root の (x, y) を val に置き換えた新しい根IDを返す (O(log X * log Y))
  int set(int root, Index x, Index y, S val) {
    assert(XL <= x && x < XR && YL <= y && y < YR);
    return set_x(root, XL, XR, x, y, val);
  }

  // version root の (x, y) に val を作用 (A[x][y] = op(A[x][y], val)) した新しい根IDを返す (O(log X * log Y))
  int apply(int root, Index x, Index y, S val) {
    assert(XL <= x && x < XR && YL <= y && y < YR);
    return apply_x(root, XL, XR, x, y, val);
  }

  // version root における (x, y) を取得 (ノード生成なし, O(log X * log Y))
  S get(int root, Index x, Index y) const {
    assert(XL <= x && x < XR && YL <= y && y < YR);
    int xu = root;
    Index l = XL, r = XR;
    while (xu != -1 && !is_unit(l, r)) {
      Index m = midpoint(l, r);
      if (x < m) {
        xu = x_pool[xu].left;
        r = m;
      } else {
        xu = x_pool[xu].right;
        l = m;
      }
    }
    if (xu == -1)
      return e();
    return get_y(x_pool[xu].y_root, y);
  }

  // version root における矩形区間 [x1, x2) × [y1, y2) の総積を取得 (ノード生成なし, O(log X * log Y))
  S prod(int root, Index x1, Index y1, Index x2, Index y2) const {
    if (x1 >= x2 || y1 >= y2)
      return e();
    assert(XL <= x1 && x2 <= XR && YL <= y1 && y2 <= YR);
    return prod_x(root, XL, XR, x1, x2, y1, y2);
  }

  // version root の全矩形領域の総積を取得 (O(1))
  S all_prod(int root) const {
    if (root == -1 || x_pool[root].y_root == -1)
      return e();
    return y_pool[x_pool[root].y_root].val;
  }

  int x_node_count() const { return (int)x_pool.size(); }
  int y_node_count() const { return (int)y_pool.size(); }
  int node_count() const { return x_node_count() + y_node_count(); }

private:
  static inline bool is_unit(Index l, Index r) {
    return static_cast<uint64_t>(r) - static_cast<uint64_t>(l) == 1ULL;
  }

  static inline Index midpoint(Index l, Index r) {
    uint64_t diff = static_cast<uint64_t>(r) - static_cast<uint64_t>(l);
    return static_cast<Index>(static_cast<uint64_t>(l) + (diff >> 1));
  }

  int make_x_node(int l, int r, int yr) {
    x_pool.emplace_back(l, r, yr);
    return (int)x_pool.size() - 1;
  }

  int make_y_node(S val, int l, int r) {
    y_pool.emplace_back(val, l, r);
    return (int)y_pool.size() - 1;
  }

  int merge_y_build(int lu, int ru) {
    if (lu == -1)
      return ru;
    if (ru == -1)
      return lu;
    S val = op(y_pool[lu].val, y_pool[ru].val);
    int ll = y_pool[lu].left, lr = y_pool[lu].right;
    int rl = y_pool[ru].left, rr = y_pool[ru].right;
    if (ll == -1 && lr == -1 && rl == -1 && rr == -1) {
      return make_y_node(val, -1, -1);
    }
    int nl = merge_y_build(ll, rl);
    int nr = merge_y_build(lr, rr);
    return make_y_node(val, nl, nr);
  }

  int build_y(Index l, Index r, const vector<S> &row) {
    if (is_unit(l, r))
      return make_y_node(row[l], -1, -1);
    Index m = midpoint(l, r);
    int lc = build_y(l, m, row);
    int rc = build_y(m, r, row);
    S val = op(y_pool[lc].val, y_pool[rc].val);
    return make_y_node(val, lc, rc);
  }

  int build_x(Index l, Index r, const vector<vector<S>> &v) {
    if (is_unit(l, r)) {
      int yr = build_y(YL, YR, v[l]);
      return make_x_node(-1, -1, yr);
    }
    Index m = midpoint(l, r);
    int lc = build_x(l, m, v);
    int rc = build_x(m, r, v);
    int yr = merge_y_build(x_pool[lc].y_root, x_pool[rc].y_root);
    return make_x_node(lc, rc, yr);
  }

  S get_y(int yu, Index y) const {
    Index l = YL, r = YR;
    while (yu != -1 && !is_unit(l, r)) {
      Index m = midpoint(l, r);
      if (y < m) {
        yu = y_pool[yu].left;
        r = m;
      } else {
        yu = y_pool[yu].right;
        l = m;
      }
    }
    return (yu == -1 ? e() : y_pool[yu].val);
  }

  int set_y(int yu, Index l, Index r, Index y, S val) {
    if (is_unit(l, r))
      return make_y_node(val, -1, -1);
    int lc = (yu == -1 ? -1 : y_pool[yu].left);
    int rc = (yu == -1 ? -1 : y_pool[yu].right);
    Index m = midpoint(l, r);
    if (y < m) {
      lc = set_y(lc, l, m, y, val);
    } else {
      rc = set_y(rc, m, r, y, val);
    }
    S lv = (lc == -1 ? e() : y_pool[lc].val);
    S rv = (rc == -1 ? e() : y_pool[rc].val);
    return make_y_node(op(lv, rv), lc, rc);
  }

  int apply_y(int yu, Index l, Index r, Index y, S val) {
    if (is_unit(l, r)) {
      S cur = (yu == -1 ? e() : y_pool[yu].val);
      return make_y_node(op(cur, val), -1, -1);
    }
    int lc = (yu == -1 ? -1 : y_pool[yu].left);
    int rc = (yu == -1 ? -1 : y_pool[yu].right);
    Index m = midpoint(l, r);
    if (y < m) {
      lc = apply_y(lc, l, m, y, val);
    } else {
      rc = apply_y(rc, m, r, y, val);
    }
    S lv = (lc == -1 ? e() : y_pool[lc].val);
    S rv = (rc == -1 ? e() : y_pool[rc].val);
    return make_y_node(op(lv, rv), lc, rc);
  }

  S prod_y(int yu, Index l, Index r, Index qy1, Index qy2) const {
    if (yu == -1 || qy2 <= l || r <= qy1)
      return e();
    if (qy1 <= l && r <= qy2)
      return y_pool[yu].val;
    Index m = midpoint(l, r);
    return op(prod_y(y_pool[yu].left, l, m, qy1, qy2),
              prod_y(y_pool[yu].right, m, r, qy1, qy2));
  }

  int set_x(int xu, Index l, Index r, Index x, Index y, S val) {
    int lc = (xu == -1 ? -1 : x_pool[xu].left);
    int rc = (xu == -1 ? -1 : x_pool[xu].right);
    int yr = (xu == -1 ? -1 : x_pool[xu].y_root);
    if (is_unit(l, r)) {
      int nyr = set_y(yr, YL, YR, y, val);
      return make_x_node(-1, -1, nyr);
    }
    Index m = midpoint(l, r);
    if (x < m) {
      lc = set_x(lc, l, m, x, y, val);
    } else {
      rc = set_x(rc, m, r, x, y, val);
    }
    S lv = (lc == -1 ? e() : get_y(x_pool[lc].y_root, y));
    S rv = (rc == -1 ? e() : get_y(x_pool[rc].y_root, y));
    int nyr = set_y(yr, YL, YR, y, op(lv, rv));
    return make_x_node(lc, rc, nyr);
  }

  int apply_x(int xu, Index l, Index r, Index x, Index y, S val) {
    int lc = (xu == -1 ? -1 : x_pool[xu].left);
    int rc = (xu == -1 ? -1 : x_pool[xu].right);
    int yr = (xu == -1 ? -1 : x_pool[xu].y_root);
    int nyr = apply_y(yr, YL, YR, y, val);
    if (is_unit(l, r))
      return make_x_node(-1, -1, nyr);
    Index m = midpoint(l, r);
    if (x < m) {
      lc = apply_x(lc, l, m, x, y, val);
    } else {
      rc = apply_x(rc, m, r, x, y, val);
    }
    return make_x_node(lc, rc, nyr);
  }

  S prod_x(int xu, Index l, Index r, Index qx1, Index qx2, Index qy1,
           Index qy2) const {
    if (xu == -1 || qx2 <= l || r <= qx1)
      return e();
    if (qx1 <= l && r <= qx2)
      return prod_y(x_pool[xu].y_root, YL, YR, qy1, qy2);
    Index m = midpoint(l, r);
    return op(prod_x(x_pool[xu].left, l, m, qx1, qx2, qy1, qy2),
              prod_x(x_pool[xu].right, m, r, qx1, qx2, qy1, qy2));
  }
};
```

</details>

---

#### LazyPersistentSegTree2D / LazyPersistentAddSum2D (完全永続遅延2次元セグ木)
過去の全バージョンを保持しながら 2 次元矩形更新・矩形集約を行う 2 種類のライブラリを収録しています（参照クエリはノード消費 0）。
- **ファイル**: `mylib/LazyPersistentSegTree2D.hpp`
- **含まれる構造体**:
  - **`LazyPersistentSegTree2D`**（永続四分木 + Copy-on-Push）: Range Assign / Range Affine / Range Add + Min など任意の遅延作用素や `copy_rect` に対応。
  - **`LazyPersistentAddSum2D<T>`**（完全永続タグ永続型 2D セグ木）: 矩形加算 + 矩形和に特化し、巨大座標や細長い矩形でも確実に 1 クエリ $O(\log X \log Y)$ で動作します。

```cpp
#include "mylib/LazyPersistentSegTree2D.hpp"

LazyPersistentAddSum2D<long long> pst(1000000000LL, 1000000000LL);
int v0 = pst.empty_root();
int v1 = pst.add(v0, 10, 20, 1000, 2000, 3);
int v2 = pst.add(v0, 50, 50, 200, 200, 7); // v0 から別分岐
long long s1 = pst.sum(v1, 0, 0, 500, 500);
long long s2 = pst.sum(v2, 0, 0, 500, 500);
```

<details>
<summary><b>ソースコードを展開 (LazyPersistentSegTree2D.hpp)</b></summary>

```cpp
#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <vector>

using namespace std;

// 1. 完全永続遅延 2 次元セグメント木 (永続四分木 + Copy-on-Push)
// 過去バージョンをすべて保持したまま、矩形区間 [x1, x2) × [y1, y2) への任意の遅延作用
// (Range Assign, Range Affine, Range Add + Min/Max 等) と copy_rect を処理する。
// 参照クエリ (get / prod / all_prod) はノードを生成しない (const)。
// ※ 矩形加算 + 矩形和だけを高速に処理したい場合は下の LazyPersistentAddSum2D を推奨。
template <class S, S (*op)(S, S), S (*e)(), class F,
          S (*mapping)(F, S, long long, long long), F (*composition)(F, F),
          F (*id)(),
          S (*init_node)(long long, long long, long long, long long) = nullptr>
struct LazyPersistentSegTree2D {
  using Index = long long;

  struct Node {
    S val;
    F lazy;
    int ch[4];
    bool has_lazy;
    Node(S v, F lz, int c0, int c1, int c2, int c3, bool hl)
        : val(v), lazy(lz), ch{c0, c1, c2, c3}, has_lazy(hl) {}
  };

  Index XL, XR, YL, YR;
  vector<Node> pool;

  LazyPersistentSegTree2D(Index max_x = (1LL << 15), Index max_y = (1LL << 15))
      : LazyPersistentSegTree2D(0, max_x, 0, max_y) {}

  LazyPersistentSegTree2D(Index xl, Index xr, Index yl, Index yr)
      : XL(xl), XR(xr), YL(yl), YR(yr) {
    assert(xl <= xr && yl <= yr);
  }

  int empty_root() const { return -1; }
  void clear() { pool.clear(); }
  void reserve(size_t cap) { pool.reserve(cap); }
  int node_count() const { return (int)pool.size(); }

  // version root の (x, y) を val に更新した新しい根IDを返す
  int set(int root, Index x, Index y, S val) {
    assert(XL <= x && x < XR && YL <= y && y < YR);
    return set_rec(root, XL, XR, YL, YR, x, y, val);
  }

  // version root の矩形区間 [x1, x2) × [y1, y2) に作用素 f を適用した新しい根IDを返す
  int apply(int root, Index x1, Index y1, Index x2, Index y2, F f) {
    if (x1 >= x2 || y1 >= y2)
      return root;
    assert(XL <= x1 && x2 <= XR && YL <= y1 && y2 <= YR);
    return apply_rec(root, XL, XR, YL, YR, x1, y1, x2, y2, f);
  }

  // version dst_root の矩形 [x1, x2) × [y1, y2) を src_root の同じ矩形で置き換えた新しい根IDを返す
  int copy_rect(int dst_root, int src_root, Index x1, Index y1, Index x2,
                Index y2) {
    if (x1 >= x2 || y1 >= y2)
      return dst_root;
    assert(XL <= x1 && x2 <= XR && YL <= y1 && y2 <= YR);
    return copy_rec(dst_root, src_root, XL, XR, YL, YR, x1, y1, x2, y2);
  }

  // version root における (x, y) を取得 (ノード生成なし)
  S get(int root, Index x, Index y) const {
    assert(XL <= x && x < XR && YL <= y && y < YR);
    int u = root;
    Index xl = XL, xr = XR, yl = YL, yr = YR;
    bool has_acc = false;
    F acc = id();
    while (u != -1 && !(is_unit(xl, xr) && is_unit(yl, yr))) {
      if (pool[u].has_lazy) {
        acc = has_acc ? composition(acc, pool[u].lazy) : pool[u].lazy;
        has_acc = true;
      }
      Index xs[2], ys[2];
      int nx, ny;
      child_bounds(xl, xr, yl, yr, xs, nx, ys, ny);
      int ix = (nx == 2 && x >= xs[1]) ? 1 : 0;
      int iy = (ny == 2 && y >= ys[1]) ? 1 : 0;
      xl = xs[ix];
      xr = (ix + 1 < nx ? xs[ix + 1] : xr);
      yl = ys[iy];
      yr = (iy + 1 < ny ? ys[iy + 1] : yr);
      u = pool[u].ch[ix * 2 + iy];
    }
    if (u == -1) {
      S base = default_val(x, x + 1, y, y + 1);
      return has_acc ? mapping(acc, base, 1, 1) : base;
    }
    return has_acc ? mapping(acc, pool[u].val, 1, 1) : pool[u].val;
  }

  // version root における矩形区間 [x1, x2) × [y1, y2) の総積を取得 (ノード生成なし)
  S prod(int root, Index x1, Index y1, Index x2, Index y2) const {
    if (x1 >= x2 || y1 >= y2)
      return e();
    assert(XL <= x1 && x2 <= XR && YL <= y1 && y2 <= YR);
    return prod_rec(root, XL, XR, YL, YR, x1, y1, x2, y2, false, id());
  }

  // version root の全矩形領域の総積を取得 (O(1))
  S all_prod(int root) const {
    if (XL >= XR || YL >= YR)
      return e();
    if (root == -1)
      return default_val(XL, XR, YL, YR);
    return pool[root].val;
  }

private:
  static inline bool is_unit(Index l, Index r) {
    return static_cast<uint64_t>(r) - static_cast<uint64_t>(l) == 1ULL;
  }

  static inline Index midpoint(Index l, Index r) {
    uint64_t diff = static_cast<uint64_t>(r) - static_cast<uint64_t>(l);
    return static_cast<Index>(static_cast<uint64_t>(l) + (diff >> 1));
  }

  static S default_val(Index xl, Index xr, Index yl, Index yr) {
    if constexpr (init_node != nullptr) {
      return init_node(xl, xr, yl, yr);
    } else {
      (void)xl;
      (void)xr;
      (void)yl;
      (void)yr;
      return e();
    }
  }

  static void child_bounds(Index xl, Index xr, Index yl, Index yr, Index xs[2],
                           int &nx, Index ys[2], int &ny) {
    bool ux = is_unit(xl, xr), uy = is_unit(yl, yr);
    xs[0] = xl;
    xs[1] = ux ? xr : midpoint(xl, xr);
    nx = ux ? 1 : 2;
    ys[0] = yl;
    ys[1] = uy ? yr : midpoint(yl, yr);
    ny = uy ? 1 : 2;
  }

  int make_leaf(S val) {
    pool.emplace_back(val, id(), -1, -1, -1, -1, false);
    return (int)pool.size() - 1;
  }

  int make_node(Index xl, Index xr, Index yl, Index yr, const int c[4]) {
    Index xs[2], ys[2];
    int nx, ny;
    child_bounds(xl, xr, yl, yr, xs, nx, ys, ny);

    S res = e();
    bool first = true;
    for (int ix = 0; ix < nx; ++ix) {
      Index cxl = xs[ix], cxr = (ix + 1 < nx ? xs[ix + 1] : xr);
      for (int iy = 0; iy < ny; ++iy) {
        Index cyl = ys[iy], cyr = (iy + 1 < ny ? ys[iy + 1] : yr);
        int cu = c[ix * 2 + iy];
        S cv = (cu == -1 ? default_val(cxl, cxr, cyl, cyr) : pool[cu].val);
        if (first) {
          res = cv;
          first = false;
        } else {
          res = op(res, cv);
        }
      }
    }
    pool.emplace_back(res, id(), c[0], c[1], c[2], c[3], false);
    return (int)pool.size() - 1;
  }

  int clone_apply(int u, Index xl, Index xr, Index yl, Index yr, F f) {
    Node nd = (u == -1) ? Node(default_val(xl, xr, yl, yr), id(), -1, -1, -1,
                               -1, false)
                        : pool[u];
    nd.val = mapping(f, nd.val, xr - xl, yr - yl);
    if (!(is_unit(xl, xr) && is_unit(yl, yr))) {
      nd.lazy = nd.has_lazy ? composition(f, nd.lazy) : f;
      nd.has_lazy = true;
    }
    pool.push_back(nd);
    return (int)pool.size() - 1;
  }

  void clone_push(int u, Index xl, Index xr, Index yl, Index yr, int out_c[4]) {
    if (u == -1) {
      out_c[0] = out_c[1] = out_c[2] = out_c[3] = -1;
      return;
    }
    int c[4] = {pool[u].ch[0], pool[u].ch[1], pool[u].ch[2], pool[u].ch[3]};
    bool hl = pool[u].has_lazy;
    if (!hl) {
      for (int k = 0; k < 4; ++k)
        out_c[k] = c[k];
      return;
    }
    F lz = pool[u].lazy;
    Index xs[2], ys[2];
    int nx, ny;
    child_bounds(xl, xr, yl, yr, xs, nx, ys, ny);
    for (int k = 0; k < 4; ++k)
      out_c[k] = -1;
    for (int ix = 0; ix < nx; ++ix) {
      Index cxl = xs[ix], cxr = (ix + 1 < nx ? xs[ix + 1] : xr);
      for (int iy = 0; iy < ny; ++iy) {
        Index cyl = ys[iy], cyr = (iy + 1 < ny ? ys[iy + 1] : yr);
        int cid = ix * 2 + iy;
        out_c[cid] = clone_apply(c[cid], cxl, cxr, cyl, cyr, lz);
      }
    }
  }

  int set_rec(int u, Index xl, Index xr, Index yl, Index yr, Index x, Index y,
              S val) {
    if (is_unit(xl, xr) && is_unit(yl, yr))
      return make_leaf(val);
    int c[4];
    clone_push(u, xl, xr, yl, yr, c);
    Index xs[2], ys[2];
    int nx, ny;
    child_bounds(xl, xr, yl, yr, xs, nx, ys, ny);

    int ix = (nx == 2 && x >= xs[1]) ? 1 : 0;
    int iy = (ny == 2 && y >= ys[1]) ? 1 : 0;
    Index cxl = xs[ix], cxr = (ix + 1 < nx ? xs[ix + 1] : xr);
    Index cyl = ys[iy], cyr = (iy + 1 < ny ? ys[iy + 1] : yr);
    int cid = ix * 2 + iy;
    c[cid] = set_rec(c[cid], cxl, cxr, cyl, cyr, x, y, val);
    return make_node(xl, xr, yl, yr, c);
  }

  int apply_rec(int u, Index xl, Index xr, Index yl, Index yr, Index qx1,
                Index qy1, Index qx2, Index qy2, F f) {
    if (qx2 <= xl || xr <= qx1 || qy2 <= yl || yr <= qy1)
      return u;
    if (qx1 <= xl && xr <= qx2 && qy1 <= yl && yr <= qy2)
      return clone_apply(u, xl, xr, yl, yr, f);

    int c[4];
    clone_push(u, xl, xr, yl, yr, c);
    Index xs[2], ys[2];
    int nx, ny;
    child_bounds(xl, xr, yl, yr, xs, nx, ys, ny);

    for (int ix = 0; ix < nx; ++ix) {
      Index cxl = xs[ix], cxr = (ix + 1 < nx ? xs[ix + 1] : xr);
      for (int iy = 0; iy < ny; ++iy) {
        Index cyl = ys[iy], cyr = (iy + 1 < ny ? ys[iy + 1] : yr);
        int cid = ix * 2 + iy;
        c[cid] =
            apply_rec(c[cid], cxl, cxr, cyl, cyr, qx1, qy1, qx2, qy2, f);
      }
    }
    return make_node(xl, xr, yl, yr, c);
  }

  int copy_rec(int du, int su, Index xl, Index xr, Index yl, Index yr,
               Index qx1, Index qy1, Index qx2, Index qy2) {
    if (qx2 <= xl || xr <= qx1 || qy2 <= yl || yr <= qy1)
      return du;
    if (qx1 <= xl && xr <= qx2 && qy1 <= yl && yr <= qy2)
      return su;

    int dc[4], sc[4];
    clone_push(du, xl, xr, yl, yr, dc);
    clone_push(su, xl, xr, yl, yr, sc);
    Index xs[2], ys[2];
    int nx, ny;
    child_bounds(xl, xr, yl, yr, xs, nx, ys, ny);

    for (int ix = 0; ix < nx; ++ix) {
      Index cxl = xs[ix], cxr = (ix + 1 < nx ? xs[ix + 1] : xr);
      for (int iy = 0; iy < ny; ++iy) {
        Index cyl = ys[iy], cyr = (iy + 1 < ny ? ys[iy + 1] : yr);
        int cid = ix * 2 + iy;
        dc[cid] = copy_rec(dc[cid], sc[cid], cxl, cxr, cyl, cyr, qx1, qy1, qx2,
                           qy2);
      }
    }
    return make_node(xl, xr, yl, yr, dc);
  }

  S prod_rec(int u, Index xl, Index xr, Index yl, Index yr, Index qx1,
             Index qy1, Index qx2, Index qy2, bool has_acc, F acc) const {
    if (qx2 <= xl || xr <= qx1 || qy2 <= yl || yr <= qy1)
      return e();
    if (u == -1) {
      Index cxl = max(xl, qx1), cxr = min(xr, qx2);
      Index cyl = max(yl, qy1), cyr = min(yr, qy2);
      S base = default_val(cxl, cxr, cyl, cyr);
      return has_acc ? mapping(acc, base, cxr - cxl, cyr - cyl) : base;
    }
    if (qx1 <= xl && xr <= qx2 && qy1 <= yl && yr <= qy2) {
      return has_acc ? mapping(acc, pool[u].val, xr - xl, yr - yl)
                     : pool[u].val;
    }
    bool nhas = has_acc;
    F nacc = acc;
    if (pool[u].has_lazy) {
      nacc = has_acc ? composition(acc, pool[u].lazy) : pool[u].lazy;
      nhas = true;
    }

    Index xs[2], ys[2];
    int nx, ny;
    child_bounds(xl, xr, yl, yr, xs, nx, ys, ny);

    S res = e();
    bool first = true;
    for (int ix = 0; ix < nx; ++ix) {
      Index cxl = xs[ix], cxr = (ix + 1 < nx ? xs[ix + 1] : xr);
      for (int iy = 0; iy < ny; ++iy) {
        Index cyl = ys[iy], cyr = (iy + 1 < ny ? ys[iy + 1] : yr);
        S cv = prod_rec(pool[u].ch[ix * 2 + iy], cxl, cxr, cyl, cyr, qx1, qy1,
                        qx2, qy2, nhas, nacc);
        if (first) {
          res = cv;
          first = false;
        } else {
          res = op(res, cv);
        }
      }
    }
    return res;
  }
};

// 2. 矩形加算・矩形和特化 完全永続タグ永続型 2 次元セグメント木 (LazyPersistentAddSum2D)
// 巨大座標・細長い矩形を含む過去の全バージョンに対して、矩形加算 (add -> 新しい根ID) と
// 矩形和 (sum) をどちらも 1 クエリ必ず O(log X * log Y) で処理する。参照はノードを生成しない。
template <typename T = long long> struct LazyPersistentAddSum2D {
  using Index = long long;

  struct YNode {
    T add_tag;
    T sub_sum;
    int left, right;
    YNode(T tag, T sub, int l, int r)
        : add_tag(tag), sub_sum(sub), left(l), right(r) {}
  };

  struct XNode {
    int left, right;
    int y_tag_root;
    int y_sub_root;
    XNode(int l, int r, int yt, int ys)
        : left(l), right(r), y_tag_root(yt), y_sub_root(ys) {}
  };

  Index XL, XR, YL, YR;
  vector<XNode> x_pool;
  vector<YNode> y_pool;

  LazyPersistentAddSum2D(Index max_x = (1LL << 30), Index max_y = (1LL << 30))
      : LazyPersistentAddSum2D(0, max_x, 0, max_y) {}

  LazyPersistentAddSum2D(Index xl, Index xr, Index yl, Index yr)
      : XL(xl), XR(xr), YL(yl), YR(yr) {
    assert(xl <= xr && yl <= yr);
  }

  int empty_root() const { return -1; }

  void clear() {
    x_pool.clear();
    y_pool.clear();
  }

  void reserve(size_t x_cap, size_t y_cap) {
    x_pool.reserve(x_cap);
    y_pool.reserve(y_cap);
  }

  // version root の矩形 [x1, x2) × [y1, y2) に val を加算した新しい根IDを返す (O(log X * log Y))
  int add(int root, Index x1, Index y1, Index x2, Index y2, T val) {
    if (x1 >= x2 || y1 >= y2 || val == T(0))
      return root;
    assert(XL <= x1 && x2 <= XR && YL <= y1 && y2 <= YR);
    return add_x(root, XL, XR, x1, x2, y1, y2, val);
  }

  // version root における矩形 [x1, x2) × [y1, y2) の総和を取得 (ノード生成なし, O(log X * log Y))
  T sum(int root, Index x1, Index y1, Index x2, Index y2) const {
    if (x1 >= x2 || y1 >= y2)
      return T(0);
    assert(XL <= x1 && x2 <= XR && YL <= y1 && y2 <= YR);
    return sum_x(root, XL, XR, x1, x2, y1, y2);
  }

  // version root における 1 点 (x, y) を取得 (O(log X * log Y))
  T get(int root, Index x, Index y) const {
    assert(XL <= x && x < XR && YL <= y && y < YR);
    return sum(root, x, y, x + 1, y + 1);
  }

  T all_sum(int root) const {
    if (XL >= XR || YL >= YR)
      return T(0);
    return sum_x(root, XL, XR, XL, XR, YL, YR);
  }

  int x_node_count() const { return (int)x_pool.size(); }
  int y_node_count() const { return (int)y_pool.size(); }
  int node_count() const { return x_node_count() + y_node_count(); }

private:
  static inline Index midpoint(Index l, Index r) {
    uint64_t diff = static_cast<uint64_t>(r) - static_cast<uint64_t>(l);
    return static_cast<Index>(static_cast<uint64_t>(l) + (diff >> 1));
  }

  int add_y(int yu, Index l, Index r, Index qy1, Index qy2, T val) {
    if (qy2 <= l || r <= qy1)
      return yu;
    T tag = (yu == -1 ? T(0) : y_pool[yu].add_tag);
    T sub = (yu == -1 ? T(0) : y_pool[yu].sub_sum);
    int lc = (yu == -1 ? -1 : y_pool[yu].left);
    int rc = (yu == -1 ? -1 : y_pool[yu].right);
    if (qy1 <= l && r <= qy2) {
      y_pool.emplace_back(tag + val, sub, lc, rc);
      return (int)y_pool.size() - 1;
    }
    Index ov = min(r, qy2) - max(l, qy1);
    sub += val * static_cast<T>(ov);
    Index m = midpoint(l, r);
    lc = add_y(lc, l, m, qy1, qy2, val);
    rc = add_y(rc, m, r, qy1, qy2, val);
    y_pool.emplace_back(tag, sub, lc, rc);
    return (int)y_pool.size() - 1;
  }

  T sum_y(int yu, Index l, Index r, Index qy1, Index qy2) const {
    if (yu == -1 || qy2 <= l || r <= qy1)
      return T(0);
    Index ov = min(r, qy2) - max(l, qy1);
    T res = y_pool[yu].add_tag * static_cast<T>(ov);
    if (qy1 <= l && r <= qy2)
      return res + y_pool[yu].sub_sum;
    Index m = midpoint(l, r);
    res += sum_y(y_pool[yu].left, l, m, qy1, qy2);
    res += sum_y(y_pool[yu].right, m, r, qy1, qy2);
    return res;
  }

  int add_x(int xu, Index l, Index r, Index qx1, Index qx2, Index qy1,
            Index qy2, T val) {
    if (qx2 <= l || r <= qx1)
      return xu;
    int lc = (xu == -1 ? -1 : x_pool[xu].left);
    int rc = (xu == -1 ? -1 : x_pool[xu].right);
    int yt = (xu == -1 ? -1 : x_pool[xu].y_tag_root);
    int ys = (xu == -1 ? -1 : x_pool[xu].y_sub_root);
    if (qx1 <= l && r <= qx2) {
      yt = add_y(yt, YL, YR, qy1, qy2, val);
      x_pool.emplace_back(lc, rc, yt, ys);
      return (int)x_pool.size() - 1;
    }
    Index ov = min(r, qx2) - max(l, qx1);
    ys = add_y(ys, YL, YR, qy1, qy2, val * static_cast<T>(ov));
    Index m = midpoint(l, r);
    lc = add_x(lc, l, m, qx1, qx2, qy1, qy2, val);
    rc = add_x(rc, m, r, qx1, qx2, qy1, qy2, val);
    x_pool.emplace_back(lc, rc, yt, ys);
    return (int)x_pool.size() - 1;
  }

  T sum_x(int xu, Index l, Index r, Index qx1, Index qx2, Index qy1,
          Index qy2) const {
    if (xu == -1 || qx2 <= l || r <= qx1)
      return T(0);
    Index ov = min(r, qx2) - max(l, qx1);
    T res =
        static_cast<T>(ov) * sum_y(x_pool[xu].y_tag_root, YL, YR, qy1, qy2);
    if (qx1 <= l && r <= qx2)
      return res + sum_y(x_pool[xu].y_sub_root, YL, YR, qy1, qy2);
    Index m = midpoint(l, r);
    res += sum_x(x_pool[xu].left, l, m, qx1, qx2, qy1, qy2);
    res += sum_x(x_pool[xu].right, m, r, qx1, qx2, qy1, qy2);
    return res;
  }
};
```

</details>

---

#### SegTreeBeats (Segment Tree Beats・区間chmin/chmax/add/update + min/max/sum)
通常の遅延セグ木では扱えない **区間 $A_i \leftarrow \min(A_i, x)$ (`range_chmin`)・区間 $A_i \leftarrow \max(A_i, x)$ (`range_chmax`)** に加え、**区間加算 (`range_add`)・区間代入 (`range_update`)・1点代入 (`set`)** と **区間和・区間最小・区間最大・1点取得** を同時に処理します。内部状態はすべて `private:` にカプセル化されています。
- **ファイル**: `mylib/SegTreeBeats.hpp`
- **計算量**:
  - 構築: $O(N)$
  - `range_chmin` / `range_chmax` / `range_add` / `range_update`: ならし $O(\log N)$（`chmin`/`chmax` と `add` を混在させると最悪 ならし $O(\log^2 N)$）
  - `range_sum` / `range_min` / `range_max` / `get`: $O(\log N)$、`all_sum` / `all_min` / `all_max`: $O(1)$

```cpp
#include "mylib/SegTreeBeats.hpp"

vector<long long> a = {3, 1, 4, 1, 5};
SegTreeBeats beats(a);

beats.range_chmin(0, 4, 2);   // {2, 1, 2, 1, 5}
beats.range_chmax(1, 5, 3);   // {2, 3, 3, 3, 5}
beats.range_add(0, 5, 10);    // {12, 13, 13, 13, 15}
long long s = beats.range_sum(0, 5); // 66
long long mn = beats.range_min(0, 3); // 12
```

<details>
<summary><b>ソースコードを展開 (SegTreeBeats.hpp)</b></summary>

```cpp
#pragma once
#include <algorithm>
#include <cassert>
#include <vector>

struct SegTreeBeats {
private:
  static constexpr long long INF = (1LL << 61);

  int n_ = 0;
  std::vector<long long> sum_, max1_, max2_, min1_, min2_, lazy_add_;
  std::vector<int> max_c_, min_c_;

  void init_arrays(int n) {
    n_ = n;
    int sz = 4 * std::max(1, n);
    sum_.assign(sz, 0);
    max1_.assign(sz, 0);
    max2_.assign(sz, -INF);
    min1_.assign(sz, 0);
    min2_.assign(sz, INF);
    lazy_add_.assign(sz, 0);
    max_c_.assign(sz, 0);
    min_c_.assign(sz, 0);
  }

  void pull(int u) {
    int l = u << 1, r = u << 1 | 1;
    sum_[u] = sum_[l] + sum_[r];

    if (max1_[l] > max1_[r]) {
      max1_[u] = max1_[l];
      max_c_[u] = max_c_[l];
      max2_[u] = std::max(max2_[l], max1_[r]);
    } else if (max1_[l] < max1_[r]) {
      max1_[u] = max1_[r];
      max_c_[u] = max_c_[r];
      max2_[u] = std::max(max1_[l], max2_[r]);
    } else {
      max1_[u] = max1_[l];
      max_c_[u] = max_c_[l] + max_c_[r];
      max2_[u] = std::max(max2_[l], max2_[r]);
    }

    if (min1_[l] < min1_[r]) {
      min1_[u] = min1_[l];
      min_c_[u] = min_c_[l];
      min2_[u] = std::min(min2_[l], min1_[r]);
    } else if (min1_[l] > min1_[r]) {
      min1_[u] = min1_[r];
      min_c_[u] = min_c_[r];
      min2_[u] = std::min(min1_[l], min2_[r]);
    } else {
      min1_[u] = min1_[l];
      min_c_[u] = min_c_[l] + min_c_[r];
      min2_[u] = std::min(min2_[l], min2_[r]);
    }
  }

  void apply_assign_node(int u, int len, long long v) {
    sum_[u] = v * len;
    max1_[u] = min1_[u] = v;
    max2_[u] = -INF;
    min2_[u] = INF;
    max_c_[u] = min_c_[u] = len;
    lazy_add_[u] = 0;
  }

  void apply_add_node(int u, int len, long long x) {
    sum_[u] += x * len;
    max1_[u] += x;
    if (max2_[u] != -INF) max2_[u] += x;
    min1_[u] += x;
    if (min2_[u] != INF) min2_[u] += x;
    lazy_add_[u] += x;
  }

  void apply_chmin_node(int u, int len, long long x) {
    if (x >= max1_[u]) return;
    if (max1_[u] == min1_[u]) {
      apply_assign_node(u, len, x);
      return;
    }
    sum_[u] += (x - max1_[u]) * max_c_[u];
    if (min2_[u] == max1_[u]) min2_[u] = x;
    max1_[u] = x;
  }

  void apply_chmax_node(int u, int len, long long x) {
    if (x <= min1_[u]) return;
    if (max1_[u] == min1_[u]) {
      apply_assign_node(u, len, x);
      return;
    }
    sum_[u] += (x - min1_[u]) * min_c_[u];
    if (max2_[u] == min1_[u]) max2_[u] = x;
    min1_[u] = x;
  }

  void push(int u, int l, int r) {
    if (r - l <= 1) {
      lazy_add_[u] = 0;
      return;
    }
    int mid = (l + r) >> 1;
    int lc = u << 1, rc = u << 1 | 1;
    if (max1_[u] == min1_[u]) {
      apply_assign_node(lc, mid - l, max1_[u]);
      apply_assign_node(rc, r - mid, max1_[u]);
      lazy_add_[u] = 0;
      return;
    }
    if (lazy_add_[u] != 0) {
      apply_add_node(lc, mid - l, lazy_add_[u]);
      apply_add_node(rc, r - mid, lazy_add_[u]);
      lazy_add_[u] = 0;
    }
    if (max1_[u] < max1_[lc]) apply_chmin_node(lc, mid - l, max1_[u]);
    if (max1_[u] < max1_[rc]) apply_chmin_node(rc, r - mid, max1_[u]);
    if (min1_[u] > min1_[lc]) apply_chmax_node(lc, mid - l, min1_[u]);
    if (min1_[u] > min1_[rc]) apply_chmax_node(rc, r - mid, min1_[u]);
  }

  void build_vec(int u, int l, int r, const std::vector<long long> &v) {
    lazy_add_[u] = 0;
    if (r - l == 1) {
      apply_assign_node(u, 1, v[l]);
      return;
    }
    int mid = (l + r) >> 1;
    build_vec(u << 1, l, mid, v);
    build_vec(u << 1 | 1, mid, r, v);
    pull(u);
  }

  void build_val(int u, int l, int r, long long val) {
    apply_assign_node(u, r - l, val);
    if (r - l == 1) return;
    int mid = (l + r) >> 1;
    build_val(u << 1, l, mid, val);
    build_val(u << 1 | 1, mid, r, val);
  }

  void update_chmin(int u, int l, int r, int ql, int qr, long long x) {
    if (qr <= l || r <= ql || max1_[u] <= x) return;
    if (ql <= l && r <= qr && max2_[u] < x) {
      apply_chmin_node(u, r - l, x);
      return;
    }
    push(u, l, r);
    int mid = (l + r) >> 1;
    update_chmin(u << 1, l, mid, ql, qr, x);
    update_chmin(u << 1 | 1, mid, r, ql, qr, x);
    pull(u);
  }

  void update_chmax(int u, int l, int r, int ql, int qr, long long x) {
    if (qr <= l || r <= ql || min1_[u] >= x) return;
    if (ql <= l && r <= qr && x < min2_[u]) {
      apply_chmax_node(u, r - l, x);
      return;
    }
    push(u, l, r);
    int mid = (l + r) >> 1;
    update_chmax(u << 1, l, mid, ql, qr, x);
    update_chmax(u << 1 | 1, mid, r, ql, qr, x);
    pull(u);
  }

  void update_add(int u, int l, int r, int ql, int qr, long long x) {
    if (qr <= l || r <= ql) return;
    if (ql <= l && r <= qr) {
      apply_add_node(u, r - l, x);
      return;
    }
    push(u, l, r);
    int mid = (l + r) >> 1;
    update_add(u << 1, l, mid, ql, qr, x);
    update_add(u << 1 | 1, mid, r, ql, qr, x);
    pull(u);
  }

  void update_assign(int u, int l, int r, int ql, int qr, long long x) {
    if (qr <= l || r <= ql) return;
    if (ql <= l && r <= qr) {
      apply_assign_node(u, r - l, x);
      return;
    }
    push(u, l, r);
    int mid = (l + r) >> 1;
    update_assign(u << 1, l, mid, ql, qr, x);
    update_assign(u << 1 | 1, mid, r, ql, qr, x);
    pull(u);
  }

  long long query_sum(int u, int l, int r, int ql, int qr) {
    if (qr <= l || r <= ql) return 0;
    if (ql <= l && r <= qr) return sum_[u];
    push(u, l, r);
    int mid = (l + r) >> 1;
    return query_sum(u << 1, l, mid, ql, qr) +
           query_sum(u << 1 | 1, mid, r, ql, qr);
  }

  long long query_min(int u, int l, int r, int ql, int qr) {
    if (qr <= l || r <= ql) return INF;
    if (ql <= l && r <= qr) return min1_[u];
    push(u, l, r);
    int mid = (l + r) >> 1;
    return std::min(query_min(u << 1, l, mid, ql, qr),
                    query_min(u << 1 | 1, mid, r, ql, qr));
  }

  long long query_max(int u, int l, int r, int ql, int qr) {
    if (qr <= l || r <= ql) return -INF;
    if (ql <= l && r <= qr) return max1_[u];
    push(u, l, r);
    int mid = (l + r) >> 1;
    return std::max(query_max(u << 1, l, mid, ql, qr),
                    query_max(u << 1 | 1, mid, r, ql, qr));
  }

public:
  SegTreeBeats() = default;
  explicit SegTreeBeats(int n) { build(n); }
  explicit SegTreeBeats(const std::vector<long long> &v) { build(v); }

  void build(int n, long long val = 0) {
    assert(n >= 0);
    init_arrays(n);
    if (n > 0) build_val(1, 0, n_, val);
  }

  void build(const std::vector<long long> &v) {
    init_arrays((int)v.size());
    if (n_ > 0) build_vec(1, 0, n_, v);
  }

  int size() const { return n_; }

  void range_chmin(int l, int r, long long x) {
    assert(0 <= l && l <= r && r <= n_);
    if (l < r) update_chmin(1, 0, n_, l, r, x);
  }

  void range_chmax(int l, int r, long long x) {
    assert(0 <= l && l <= r && r <= n_);
    if (l < r) update_chmax(1, 0, n_, l, r, x);
  }

  void range_add(int l, int r, long long x) {
    assert(0 <= l && l <= r && r <= n_);
    if (l < r && x != 0) update_add(1, 0, n_, l, r, x);
  }

  void range_update(int l, int r, long long x) {
    assert(0 <= l && l <= r && r <= n_);
    if (l < r) update_assign(1, 0, n_, l, r, x);
  }

  void set(int p, long long x) {
    assert(0 <= p && p < n_);
    update_assign(1, 0, n_, p, p + 1, x);
  }

  long long range_sum(int l, int r) {
    assert(0 <= l && l <= r && r <= n_);
    if (l == r) return 0;
    return query_sum(1, 0, n_, l, r);
  }

  long long range_min(int l, int r) {
    assert(0 <= l && l <= r && r <= n_);
    if (l == r) return INF;
    return query_min(1, 0, n_, l, r);
  }

  long long range_max(int l, int r) {
    assert(0 <= l && l <= r && r <= n_);
    if (l == r) return -INF;
    return query_max(1, 0, n_, l, r);
  }

  long long get(int p) {
    assert(0 <= p && p < n_);
    return query_sum(1, 0, n_, p, p + 1);
  }

  long long all_sum() const { return n_ == 0 ? 0 : sum_[1]; }
  long long all_min() const { return n_ == 0 ? INF : min1_[1]; }
  long long all_max() const { return n_ == 0 ? -INF : max1_[1]; }
};
```

</details>

---

#### SqrtTree (O(1) クエリ・O(√N) 点更新モノイド木)
ACL `segtree` と同一の `template <class S, S (*op)(S, S), S (*e)()>` で任意のモノイド演算（非可換可・冪等性不要）を扱い、**構築 $O(N \log \log N)$・区間取得 $O(1)$・1 点更新 $O(\sqrt{N})$** を両立するデータ構造です。クエリ回数が更新回数に対して非常に多いケースに適しています（内部実装は `private:` に隠蔽されています）。
- **ファイル**: `mylib/SqrtTree.hpp`
- **計算量**:
  - 構築 (`build`): $O(N \log \log N)$
  - 区間積 (`prod` / `all_prod`)・1 点取得 (`get`): **$O(1)$**
  - 1 点更新 (`set`): **$O(\sqrt{N})$**

```cpp
#include "mylib/SqrtTree.hpp"

long long op_add(long long a, long long b) { return a + b; }
long long e_zero() { return 0LL; }

vector<long long> a = {1, 2, 3, 4, 5};
SqrtTree<long long, op_add, e_zero> st(a);

long long s1 = st.prod(1, 4); // 9 (O(1))
st.set(2, 10);                // O(√N)
long long s2 = st.prod(1, 4); // 16 (O(1))
```

<details>
<summary><b>ソースコードを展開 (SqrtTree.hpp)</b></summary>

```cpp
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
```

</details>

---

#### CircularLazySegTree (円環遅延セグ木・O(1)回転シフト対応)
ACL `atcoder::lazy_segtree` と完全同一のテンプレート引数 `<S, op, e, F, mapping, composition, id>` で動作する円環上の遅延評価セグメント木です。  
$l > r$ の跨ぎ区間・負や $N$ 以上の位置引数を自動正規化し、非可換モノイド (`op`) でも結合順を正しく保ちます。さらに `rotate_left(k)` / `rotate_right(k)` による配列全体の回転シフトを $O(1)$ で処理し、`max_right_len` / `min_left_len` による円環上の二分探索（長さ $0 \sim N$）にも対応しています。
- **ファイル**: `mylib/CircularLazySegTree.hpp`
- **計算量**: 構築・`to_vector` $O(N)$、回転シフト $O(1)$、点/区間 `apply`・`prod`・`max_right_len`・`min_left_len` $O(\log N)$

```cpp
#include "mylib/CircularLazySegTree.hpp"

// ACL lazy_segtree と同じ 7 引数をそのまま渡せる
CircularLazySegTree<S, op, e, F, mapping, composition, id> seg(init);

seg.apply(l, r, f);           // 半開 [l, r) (l > r なら N を跨いで [l, N) と [0, r))
seg.apply_closed(l, r, f);    // 閉区間 [l, r] (l == r で 1 点, r == l-1 で全周)
seg.apply_len(start, len, f); // start から時計回りに len 個 (len >= N で全周 1 回)
seg.rotate_left(3);           // 配列全体を左に 3 回転 (O(1))
seg.rotate_right(2);          // 配列全体を右に 2 回転 (O(1))
S x = seg.prod(l, r);         // 跨ぎ区間も op(前半, 後半) の順で正しく集約
int len = seg.max_right_len(start, [&](S v) { return pred(v); }); // 最大長 (0..N)
```

<details>
<summary><b>ソースコードを展開 (CircularLazySegTree.hpp)</b></summary>

```cpp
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
```

</details>

---

### 2. 文字列 (Strings)

#### DoubleRollingHash (安全なダブルローリングハッシュ・点更新対応)
$2^{61}-1$（メルセンヌ素数）を法とし、実行時に安全な乱数基数を生成する耐撃墜性（Anti-Hack）の高いローリングハッシュです。
静的文字列に対する $O(1)$ ハッシュ取得・LCP計算に加え、セグメント木連携による**点更新クエリ ($O(\log N)$)** や**回文判定**、**1文字変更仮定ハッシュ計算 ($O(1)$)** をサポートしています。
- **ファイル**: `mylib/DoubleRollingHash.hpp`
- **計算量**: 
  - 構築: $O(N)$
  - 区間ハッシュ `get(l, r)`: 更新前 $O(1)$、点更新後 $O(\log N)$
  - 点更新 `set(idx, c)` / `update(idx, c)`: $O(\log N)$
  - 1文字変更仮定 `get_with_change(l, r, idx, c)`: $O(1)$
  - 回文判定 `is_palindrome(l, r)` / 反転ハッシュ `get_reversed(l, r)`: $O(\log N)$
  - 最長共通接頭辞 (LCP): $O(\log N)$

```cpp
#include "mylib/DoubleRollingHash.hpp"

string s = "abracadabra";
DoubleRollingHash rh(s); // using RollingHash = DoubleRollingHash; も利用可能

// [l, r) のハッシュ値を取得 (更新前は O(1))
auto h1 = rh.get(0, 4); // "abra"
auto h2 = rh.get(7, 11); // "abra"
assert(h1 == h2);

// 1. 点更新クエリ: 位置 idx の文字を変更 (O(log N))
rh.set(0, 'o'); // "obracadabra"
assert(rh.get(0, 4) != h1);

// 2. 変更仮定クエリ: 実際には変更せず、位置 idx を変更した場合のハッシュ値を O(1) で取得
auto h_hypo = rh.get_with_change(0, 4, 0, 'a'); // 位置 0 を 'a' に戻したと仮定
assert(h_hypo == h1);

// 3. 回文判定クエリ: 区間 [l, r) が回文か判定 (O(log N))
DoubleRollingHash pal("abacaba");
assert(pal.is_palindrome(0, 7)); // true
pal.set(3, 'x'); // "abaxaba"
assert(pal.is_palindrome(0, 7)); // true
pal.set(1, 'z'); // "azaxaba"
assert(!pal.is_palindrome(0, 7)); // false

// 4. LCP (最長共通接頭辞) の長さを二分探索で取得
int len = rh.lcp(rh, 1, 8); // s[1...] と s[8...] の LCP
```

<details>
<summary><b>ソースコードを展開 (DoubleRollingHash.hpp)</b></summary>

```cpp
#pragma once
#include <algorithm>
#include <cassert>
#include <chrono>
#include <cstdint>
#include <random>
#include <string>
#include <utility>
#include <vector>

using namespace std;

struct DoubleRollingHash {
  static const uint64_t mod = (1ULL << 61) - 1;
  uint64_t base1, base2;
  vector<uint64_t> hash1, power1;
  vector<uint64_t> hash2, power2;
  vector<uint64_t> origin;
  int n;

  struct SegNode {
    uint64_t h1, h2;
    uint64_t rh1, rh2;
    int len;
  };
  vector<SegNode> seg;
  int seg_sz;
  bool seg_built;

  static inline uint64_t mul(uint64_t a, uint64_t b) {
    __uint128_t t = (__uint128_t)a * b;
    t = (t >> 61) + (t & mod);
    if (t >= mod)
      t -= mod;
    return (uint64_t)t;
  }

  static inline uint64_t generate_base() {
    static mt19937_64 mt(
        chrono::steady_clock::now().time_since_epoch().count());
    uniform_int_distribution<uint64_t> rand(2, mod - 2);
    return rand(mt);
  }

  static inline pair<uint64_t, uint64_t> get_default_bases() {
    static uint64_t b1 = 0, b2 = 0;
    if (b1 == 0) {
      b1 = generate_base();
      b2 = generate_base();
      while (b1 == b2) {
        b2 = generate_base();
      }
    }
    return {b1, b2};
  }

  DoubleRollingHash()
      : base1(0), base2(0), n(0), seg_sz(0), seg_built(false) {}

  DoubleRollingHash(const string &s) {
    auto [b1, b2] = get_default_bases();
    init(s, b1, b2);
  }

  DoubleRollingHash(const string &s, uint64_t b1, uint64_t b2) {
    init(s, b1, b2);
  }

  template <typename T> DoubleRollingHash(const vector<T> &v) {
    auto [b1, b2] = get_default_bases();
    init(v, b1, b2);
  }

  template <typename T>
  DoubleRollingHash(const vector<T> &v, uint64_t b1, uint64_t b2) {
    init(v, b1, b2);
  }

  void init(const string &s, uint64_t b1, uint64_t b2) {
    vector<uint64_t> v(s.begin(), s.end());
    init(v, b1, b2);
  }

  template <typename T>
  void init(const vector<T> &v, uint64_t b1, uint64_t b2) {
    base1 = b1;
    base2 = b2;
    n = v.size();
    origin.resize(n);
    for (int i = 0; i < n; i++) {
      origin[i] = (uint64_t)v[i] % mod;
    }

    hash1.assign(n + 1, 0);
    power1.assign(n + 1, 1);
    hash2.assign(n + 1, 0);
    power2.assign(n + 1, 1);

    for (int i = 0; i < n; i++) {
      uint64_t val = origin[i];
      hash1[i + 1] = mul(hash1[i], base1) + val;
      if (hash1[i + 1] >= mod)
        hash1[i + 1] -= mod;
      power1[i + 1] = mul(power1[i], base1);

      hash2[i + 1] = mul(hash2[i], base2) + val;
      if (hash2[i + 1] >= mod)
        hash2[i + 1] -= mod;
      power2[i + 1] = mul(power2[i], base2);
    }
    seg_built = false;
  }

  pair<uint64_t, uint64_t> get(int l, int r) const {
    assert(0 <= l && l <= r && r <= n);
    if (l == r)
      return {0, 0};
    if (!seg_built) {
      uint64_t res1 = hash1[r] + mod - mul(hash1[l], power1[r - l]);
      if (res1 >= mod)
        res1 -= mod;

      uint64_t res2 = hash2[r] + mod - mul(hash2[l], power2[r - l]);
      if (res2 >= mod)
        res2 -= mod;

      return {res1, res2};
    }

    SegNode L_res{0, 0, 0, 0, 0}, R_res{0, 0, 0, 0, 0};
    int L = l + seg_sz, R = r + seg_sz;
    while (L < R) {
      if (L & 1)
        L_res = merge_node(L_res, seg[L++]);
      if (R & 1)
        R_res = merge_node(seg[--R], R_res);
      L >>= 1;
      R >>= 1;
    }
    SegNode total = merge_node(L_res, R_res);
    return {total.h1, total.h2};
  }

  template <typename T> void set(int idx, T val) {
    assert(0 <= idx && idx < n);
    ensure_seg_tree();
    uint64_t v = (uint64_t)val % mod;
    origin[idx] = v;
    int k = seg_sz + idx;
    seg[k] = make_leaf(v);
    k >>= 1;
    while (k > 0) {
      seg[k] = merge_node(seg[2 * k], seg[2 * k + 1]);
      k >>= 1;
    }
  }

  template <typename T> void update(int idx, T val) { set(idx, val); }

  template <typename T>
  pair<uint64_t, uint64_t> get_with_change(int l, int r, int idx,
                                          T new_val) const {
    assert(0 <= l && l <= r && r <= n);
    auto [h1, h2] = get(l, r);
    if (idx < l || idx >= r)
      return {h1, h2};

    uint64_t old_v = origin[idx];
    uint64_t new_v = (uint64_t)new_val % mod;
    int shift = r - 1 - idx;

    uint64_t diff1 = mul((new_v + mod - old_v) % mod, power1[shift]);
    h1 += diff1;
    if (h1 >= mod)
      h1 -= mod;

    uint64_t diff2 = mul((new_v + mod - old_v) % mod, power2[shift]);
    h2 += diff2;
    if (h2 >= mod)
      h2 -= mod;

    return {h1, h2};
  }

  pair<uint64_t, uint64_t> get_reversed(int l, int r) {
    assert(0 <= l && l <= r && r <= n);
    if (l == r)
      return {0, 0};
    ensure_seg_tree();
    SegNode L_res{0, 0, 0, 0, 0}, R_res{0, 0, 0, 0, 0};
    int L = l + seg_sz, R = r + seg_sz;
    while (L < R) {
      if (L & 1)
        L_res = merge_node(L_res, seg[L++]);
      if (R & 1)
        R_res = merge_node(seg[--R], R_res);
      L >>= 1;
      R >>= 1;
    }
    SegNode total = merge_node(L_res, R_res);
    return {total.rh1, total.rh2};
  }

  bool is_palindrome(int l, int r) {
    if (l >= r)
      return true;
    return get(l, r) == get_reversed(l, r);
  }

  pair<uint64_t, uint64_t> concat(pair<uint64_t, uint64_t> h1,
                                 pair<uint64_t, uint64_t> h2, int len2) const {
    uint64_t res1 = mul(h1.first, power1[len2]) + h2.first;
    if (res1 >= mod)
      res1 -= mod;

    uint64_t res2 = mul(h1.second, power2[len2]) + h2.second;
    if (res2 >= mod)
      res2 -= mod;

    return {res1, res2};
  }

  int lcp(const DoubleRollingHash &other, int l1 = 0, int l2 = 0) const {
    int max_len = min(n - l1, other.n - l2);
    int low = 0, high = max_len + 1;
    while (high - low > 1) {
      int mid = (low + high) / 2;
      if (get(l1, l1 + mid) == other.get(l2, l2 + mid)) {
        low = mid;
      } else {
        high = mid;
      }
    }
    return low;
  }

private:
  SegNode make_leaf(uint64_t val) const {
    val %= mod;
    return {val, val, val, val, 1};
  }

  SegNode merge_node(const SegNode &L, const SegNode &R) const {
    if (L.len == 0)
      return R;
    if (R.len == 0)
      return L;

    uint64_t h1 = mul(L.h1, power1[R.len]) + R.h1;
    if (h1 >= mod)
      h1 -= mod;
    uint64_t h2 = mul(L.h2, power2[R.len]) + R.h2;
    if (h2 >= mod)
      h2 -= mod;

    uint64_t rh1 = mul(R.rh1, power1[L.len]) + L.rh1;
    if (rh1 >= mod)
      rh1 -= mod;
    uint64_t rh2 = mul(R.rh2, power2[L.len]) + L.rh2;
    if (rh2 >= mod)
      rh2 -= mod;

    return {h1, h2, rh1, rh2, L.len + R.len};
  }

  void ensure_seg_tree() {
    if (seg_built)
      return;
    seg_sz = 1;
    while (seg_sz < n)
      seg_sz <<= 1;
    seg.assign(2 * seg_sz, {0, 0, 0, 0, 0});
    for (int i = 0; i < n; i++) {
      seg[seg_sz + i] = make_leaf(origin[i]);
    }
    for (int i = seg_sz - 1; i >= 1; i--) {
      seg[i] = merge_node(seg[2 * i], seg[2 * i + 1]);
    }
    seg_built = true;
  }
};

using RollingHash = DoubleRollingHash;

```

</details>

---

#### DynamicStringTreap (動的文字列平衡二分木)
文字列に対する任意位置への文字挿入・削除・更新・取得、および半開区間 $[l, r)$ 内に出現する異なる文字種数（小文字アルファベット）を $O(\log N)$ で処理します。
- **ファイル**: `mylib/DynamicStringTreap.hpp`
- **計算量**: 各種更新・クエリ $O(\log N)$

```cpp
#include "mylib/DynamicStringTreap.hpp"

DynamicStringTreap treap("atcoder");
treap.insert(2, 'x');                  // 2 文字目の直後に 'x' を挿入
treap.erase(0);                        // 0 文字目を削除
treap.set(1, 'z');                     // 1 文字目を 'z' に変更
char c = treap.get(3);                 // 3 文字目を取得
int distinct = treap.count_distinct(0, treap.size()); // 含まれる文字種数を取得
string str = treap.to_string();        // 全体文字列の復元
```

<details>
<summary><b>ソースコードを展開 (DynamicStringTreap.hpp)</b></summary>

```cpp
#pragma once
#include <cassert>
#include <chrono>
#include <cstdint>
#include <iostream>
#include <random>
#include <string>
#include <vector>

using namespace std;

// 動的文字列平衡二分木 (Dynamic String Treap)
// 文字列に対する任意位置への文字挿入・削除・更新・取得、
// および区間内の異なる文字種数 (アルファベット小文字 'a'-'z') のカウントを O(log N) で処理する。
struct DynamicStringTreap {
  struct Node {
    char val;
    uint32_t priority;
    int size;
    int mask; // 出現文字のビットマスク (1 << (c - 'a'))
    int l, r; // 0 を null 扱いとするインデックス
  };

  vector<Node> tree;
  int root = 0;

  static inline uint32_t xor128() {
    static uint32_t x = 123456789, y = 362436069, z = 521288629,
                    w = 88675123;
    uint32_t t = x ^ (x << 11);
    x = y;
    y = z;
    z = w;
    return w = (w ^ (w >> 19)) ^ (t ^ (t >> 8));
  }

  int new_node(char c) {
    int idx = tree.size();
    int mask = 0;
    if (c >= 'a' && c <= 'z') {
      mask = 1 << (c - 'a');
    }
    tree.push_back({c, xor128(), 1, mask, 0, 0});
    return idx;
  }

  void update(int t) {
    if (!t)
      return;
    tree[t].size = 1 + tree[tree[t].l].size + tree[tree[t].r].size;
    int m = 0;
    if (tree[t].val >= 'a' && tree[t].val <= 'z') {
      m = 1 << (tree[t].val - 'a');
    }
    tree[t].mask = m | tree[tree[t].l].mask | tree[tree[t].r].mask;
  }

  // [0, k) と [k, n) に分割
  void split(int t, int k, int &l, int &r) {
    if (!t) {
      l = r = 0;
      return;
    }
    int left_sz = tree[tree[t].l].size;
    if (k <= left_sz) {
      split(tree[t].l, k, l, tree[t].l);
      r = t;
      update(r);
    } else {
      split(tree[t].r, k - left_sz - 1, tree[t].r, r);
      l = t;
      update(l);
    }
  }

  // l と r を結合
  void merge(int &t, int l, int r) {
    if (!l || !r) {
      t = l ? l : r;
      return;
    }
    if (tree[l].priority > tree[r].priority) {
      merge(tree[l].r, tree[l].r, r);
      t = l;
    } else {
      merge(tree[r].l, l, tree[r].l);
      t = r;
    }
    update(t);
  }

  DynamicStringTreap() {
    clear();
  }

  explicit DynamicStringTreap(const string &s) {
    clear();
    tree.reserve(s.size() + 1);
    for (char c : s) {
      merge(root, root, new_node(c));
    }
  }

  void clear() {
    tree.clear();
    // 0 番ノードは null (ダミー) として確保
    tree.push_back({'\0', 0, 0, 0, 0, 0});
    root = 0;
  }

  int size() const { return tree[root].size; }
  bool empty() const { return size() == 0; }

  // i 番目の文字の直後に c を挿入 (i=0 のときは先頭に挿入) (O(log N))
  void insert(int i, char c) {
    assert(0 <= i && i <= size());
    int l = 0, r = 0;
    split(root, i, l, r);
    merge(l, l, new_node(c));
    merge(root, l, r);
  }

  // 末尾に文字 c を追加 (O(log N))
  void push_back(char c) { insert(size(), c); }

  // i 文字目を c に変更 (0-indexed) (O(log N))
  void set(int i, char c) {
    assert(0 <= i && i < size());
    int l = 0, m = 0, r = 0;
    split(root, i, l, r);
    split(r, 1, m, r);
    tree[m].val = c;
    update(m);
    merge(r, m, r);
    merge(root, l, r);
  }

  // i 文字目を取得 (0-indexed) (O(log N))
  char get(int i) {
    assert(0 <= i && i < size());
    int l = 0, m = 0, r = 0;
    split(root, i, l, r);
    split(r, 1, m, r);
    char res = tree[m].val;
    merge(r, m, r);
    merge(root, l, r);
    return res;
  }

  // i 文字目を削除 (0-indexed) (O(log N))
  void erase(int i) {
    assert(0 <= i && i < size());
    int l = 0, m = 0, r = 0;
    split(root, i, l, r);
    split(r, 1, m, r);
    // m (i文字目) はマージせずに破棄
    merge(root, l, r);
  }

  // 区間 [l, r) の文字種類数を取得 (0-indexed, 半開区間) (O(log N))
  int count_distinct(int l, int r) {
    if (l >= r || !root)
      return 0;
    assert(0 <= l && r <= size());
    int left_part = 0, mid = 0, right_part = 0;
    split(root, r, left_part, right_part);
    split(left_part, l, left_part, mid);

    int res = __builtin_popcount(tree[mid].mask);

    merge(left_part, left_part, mid);
    merge(root, left_part, right_part);
    return res;
  }

  // 現在の文字列全体を取得 (O(N))
  string to_string() {
    string res;
    res.reserve(size());
    dfs_dump(root, res);
    return res;
  }

  // 部分文字列 [l, r) を取得 (O(log N + (r - l)))
  string substr(int l, int r) {
    if (l >= r || !root)
      return "";
    assert(0 <= l && r <= size());
    int left_part = 0, mid = 0, right_part = 0;
    split(root, r, left_part, right_part);
    split(left_part, l, left_part, mid);

    string res;
    res.reserve(r - l);
    dfs_dump(mid, res);

    merge(left_part, left_part, mid);
    merge(root, left_part, right_part);
    return res;
  }

private:
  void dfs_dump(int t, string &res) const {
    if (!t)
      return;
    dfs_dump(tree[t].l, res);
    res += tree[t].val;
    dfs_dump(tree[t].r, res);
  }
};
```

</details>

---

#### Trie / MapTrie
プレフィックス木（Trie木）。小文字アルファベット用の高速な `Trie` と、任意のキー型を扱える `MapTrie<T>` を提供します。
- **ファイル**: `mylib/Trie.hpp`
- **計算量**: 挿入・検索 $O(|S|)$ または $O(|S| \log \Sigma)$

```cpp
#include "mylib/Trie.hpp"

// 小文字アルファベット用
Trie trie;
trie.add("apple");
trie.add("apply");
trie.build_aho_corasick(); // 必要に応じて Aho-Corasick マッチングオートマトンを構築

// 汎用型プレフィックス木 (例: 数列の辞書)
MapTrie<long long> mt;
mt.insert(vector<long long>{1, 5, 10});
```

<details>
<summary><b>ソースコードを展開 (Trie.hpp)</b></summary>

```cpp
#pragma once
#include <bits/stdc++.h>

using namespace std;

// T: 扱う値の型 (long long や int など)
template <typename T = long long> struct MapTrie {
  struct Node {
    map<T, int> nex;    // 遷移先（mapなので自動でキーの昇順＝辞書順になる）
    vector<int> accept; // このノードを終端とする数列のIDを格納
    int pass = 0;       // このノードを通過した回数
  };

  vector<Node> nodes;
  vector<int> id_to_node; // 数列ID -> Trie木上のノードID のマッピング

  // コンストラクタ（最大ノード数を渡してMLE/TLEを防止）
  MapTrie(int max_nodes = 300005) {
    nodes.reserve(max_nodes);
    id_to_node.reserve(max_nodes);

    nodes.emplace_back();    // 根ノード (ノードID: 0)
    id_to_node.push_back(0); // 初期状態 (数列ID: 0) は根ノードにいる
  }

  // 【操作1】既存の数列(parent_id)の末尾に値(val)を追加し、新しい数列(new_id)とする
  void append(int parent_id, T val, int new_id) {
    assert(0 <= parent_id && parent_id < (int)id_to_node.size());
    int cur = id_to_node[parent_id];
    assert(cur != -1);

    // 遷移先がなければ新しくノードを作る
    if (!nodes[cur].nex.count(val)) {
      int next_id = nodes.size();
      nodes[cur].nex[val] = next_id;
      nodes.emplace_back();
    }

    int nex_node = nodes[cur].nex[val];
    nodes[nex_node].pass++;
    nodes[nex_node].accept.push_back(new_id); // 添え字の小さい順に追加される

    // id_to_node のサイズを自動拡張して記録
    if (new_id >= (int)id_to_node.size()) {
      id_to_node.resize(new_id + 1, -1);
    }
    id_to_node[new_id] = nex_node;
  }

  // 【操作2】配列を丸ごと追加する（普通のTrie木としての使い方）
  void insert(const vector<T> &seq, int seq_id) {
    int cur = 0;
    nodes[0].pass++;
    for (const auto &val : seq) {
      if (!nodes[cur].nex.count(val)) {
        int next_id = nodes.size();
        nodes[cur].nex[val] = next_id;
        nodes.emplace_back();
      }
      cur = nodes[cur].nex[val];
      nodes[cur].pass++;
    }
    nodes[cur].accept.push_back(seq_id);
    if (seq_id >= (int)id_to_node.size()) {
      id_to_node.resize(seq_id + 1, -1);
    }
    id_to_node[seq_id] = cur;
  }

  // 内部用のDFS関数（辞書順に数列IDを回収）
  void dfs(int cur, vector<int> &res) const {
    for (int seq_id : nodes[cur].accept) {
      res.push_back(seq_id);
    }
    for (const auto &[val, nex_node] : nodes[cur].nex) {
      dfs(nex_node, res);
    }
  }

  // 辞書順に並べた数列のIDリストを取得
  vector<int> get_lexicographical_order() const {
    vector<int> res;
    res.reserve(nodes.size());
    dfs(0, res);
    return res;
  }
};

// 小文字アルファベット 'a'-'z' 用の Trie木 / Aho-Corasick 多相オートマトン
struct Trie {
  struct Node {
    vector<int> next;
    int fail = 0;
    bool isOk = true; // パターン終端でない(禁止文字列を含まない)フラグ
    int count = 0;   // このノードを終端とするパターンの個数
    Node() {
      next.assign(26, -1);
    }
  };

  vector<Node> nodes;
  int root = 0;

  Trie() { nodes.emplace_back(); }

  // 文字列パターンの追加
  void add(const string &s) {
    int id = 0;
    for (char c : s) {
      int idx = c - 'a';
      if (nodes[id].next[idx] == -1) {
        int next_id = nodes.size();
        nodes[id].next[idx] = next_id;
        nodes.emplace_back();
      }
      id = nodes[id].next[idx];
    }
    nodes[id].isOk = false;
    nodes[id].count++;
  }

  // Aho-Corasick automaton の構築 (fail辺と遷移関数の補完)
  void build() {
    queue<int> que;
    for (int i = 0; i < 26; i++) {
      if (nodes[0].next[i] != -1) {
        que.push(nodes[0].next[i]);
      } else {
        nodes[0].next[i] = 0;
      }
    }

    while (!que.empty()) {
      int t = que.front();
      que.pop();

      for (int i = 0; i < 26; i++) {
        if (nodes[t].next[i] != -1) {
          int v = nodes[t].next[i];
          nodes[v].fail = nodes[nodes[t].fail].next[i];
          nodes[v].isOk &= nodes[nodes[v].fail].isOk;
          nodes[v].count += nodes[nodes[v].fail].count;
          que.push(v);
        } else {
          nodes[t].next[i] = nodes[nodes[t].fail].next[i];
        }
      }
    }
  }

  // 文字列 text 内に登録されたいずれかのパターンが含まれているか判定
  bool contains_any(const string &text) const {
    int now = 0;
    for (char c : text) {
      now = nodes[now].next[c - 'a'];
      if (!nodes[now].isOk)
        return true;
    }
    return false;
  }
};
```

</details>

---

#### Manacher (最長回文半径・部分回文 $O(1)$ 判定)
文字列および `vector<T>`（センチネル値不要）に対し、各中心の最長回文半径（奇数長・偶数長の両方）を線形で求めます。構築後の任意区間 `[l, r)` の回文判定 `is_palindrome(l, r)` を $O(1)$ で行えるほか、回文総数や各始点/終点における最長回文長も取得できます。
- **ファイル**: `mylib/Manacher.hpp`
- **計算量**: 構築 $O(N)$、任意区間回文判定 $O(1)$、`count_palindromes` / `longest_palindrome` / `max_len_starting_at` / `max_len_ending_at` $O(N)$

```cpp
#include "mylib/Manacher.hpp"

Manacher man("abacaba");
bool ok = man.is_palindrome(0, 7);       // true
auto [l, r] = man.longest_palindrome();  // {0, 7}
long long total = man.count_palindromes();
auto start_max = man.max_len_starting_at();
```

<details>
<summary><b>ソースコードを展開 (Manacher.hpp)</b></summary>

```cpp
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
```

</details>

---

#### SuffixAutomaton / MapSuffixAutomaton (接尾辞オートマトン・SAM)
文字列や汎用列 `vector<T>` の全部分文字列を DAG として保持する接尾辞オートマトンです。異なる部分文字列数のオンライン取得、パターン存在判定・出現回数・初回出現位置、2文字列の最長共通部分文字列 (LCS)、辞書順 $k$ 番目部分文字列、Suffix Link Tree（本質的に逆向き文字列の Suffix Tree と同型）を提供します。`Trie` / `MapTrie` と同じく、用途に合わせて 2 種類を使い分けられます（内部状態やキャッシュはどちらも `private:` に隠蔽されています）。

> 詳細な仕組み・具体例・全 API 表・応用レシピ集（Multiple LCS / 最小循環シフト / 重複あり辞書順 $k$ 番目 / $S[l,r)$ 出現回数クエリなど）は **[`suffix_automaton.md`](suffix_automaton.md)** を参照してください。

- **`SuffixAutomaton<SIGMA = 26, BASE = 'a'>`**: 固定長配列 (`std::array<int, SIGMA>`) を使う高速版。デフォルトで英小文字 (`'a'`〜`'z'`) を $O(1)$ 遷移・構築 $O(N)$ で処理します（`SuffixAutomaton<26, 'A'>` や `SuffixAutomaton<10, '0'>` 等も可）。
- **`MapSuffixAutomaton<T = char>`**: `std::map<T, int>` を使う汎用版。任意の文字種混在 `std::string` や整数列 `std::vector<int>` に対応します。

- **ファイル**: `mylib/SuffixAutomaton.hpp`
- **主な API**:
  - 構築・基本情報: `reserve(n)`, `clear()`, `extend(c)`（追加後の状態 ID を返す）, `extend(s)`, `length()`, `state_count()`, `distinct_substrings()`
  - クエリ: `contains(p)`, `count_occurrences(p)`（空列は `n+1`）, `first_occurrence(p)`（0-indexed 開始位置）, `longest_common_substring(t)`（`{len, pos_in_sam, pos_in_t}`）, `kth_distinct_substring(k)` / `kth_distinct_substring_vec(k)`（1-indexed）
  - 状態・DP アクセサ: `topo_order()`（`len` 昇順）, `suffix_link_tree()`, `state_len(v)`, `state_min_len(v)`, `state_link(v)`, `state_occ(v)`（`v==0` は `n`）, `state_first_pos(v)`（0-indexed 終了位置）, `state_next(v, ch)`, `state_transitions(v)`
- **計算量**:
  - 構築 (`extend`): 固定配列版 $O(N)$（クローン時はサイズ $|\Sigma|$ コピー）、`Map` 版 $O(N \log |\Sigma|)$
  - `distinct_substrings`: $O(1)$
  - `contains` / `first_occurrence` / `count_occurrences`: 固定配列版 $O(|P|)$ / `Map` 版 $O(|P| \log |\Sigma|)$（初回 `count_occurrences` / `state_occ` 時に内部キャッシュを $O(N)$ で構築）
  - `longest_common_substring(t)`: 固定配列版 $O(|t|)$ / `Map` 版 $O(|t| \log |\Sigma|)$
  - `kth_distinct_substring(k)`: 前計算 $O(N |\Sigma|)$ / クエリ $O(|\text{ans}|)$（`Map` 版は $O(|\text{ans}| \log |\Sigma|)$）
- **注意点**: `extend()` 後は内部キャッシュが無効化されるため、逐次 `extend()` しながら `count_occurrences` / `state_occ` / `kth_distinct_substring` を呼ぶと $O(N^2)$ になります（`distinct_substrings()` はオンライン $O(1)$）。

```cpp
#include "mylib/SuffixAutomaton.hpp"

// 1. 英小文字高速版 (std::array<int, 26>)
SuffixAutomaton sam("ababa");
long long kinds = sam.distinct_substrings();                // 9
long long cnt = sam.count_occurrences("aba");               // 2
int pos = sam.first_occurrence("ba");                       // 1
auto [len, p1, p2] = sam.longest_common_substring("babab"); // {4, 1, 0}
std::string kth = sam.kth_distinct_substring(3);            // "aba"

// 2. 汎用 std::map 版 (文字種不問 / 数列 vector<T> も可)
MapSuffixAutomaton<int> msam(std::vector<int>{10, -5, 10, -5, 20});
long long vcnt = msam.count_occurrences(std::vector<int>{10, -5}); // 2
```

<details>
<summary><b>ソースコードを展開 (SuffixAutomaton.hpp)</b></summary>

```cpp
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
```

</details>

---

### 3. グラフ・木 (Graphs & Trees)

#### Dijkstra (単一始点最短経路)
非負重み付きグラフ・グリッドに対する最短経路法です。従来の簡易関数 `dijkstra(g, start)` に加え、多始点・経路復元 (`Dijkstra<T>`, `dijkstra_with_path`) やグリッド版 (`dijkstra_grid`) も提供します。
- **ファイル**: `mylib/Dijkstra.hpp`
- **計算量**: $O((V + E) \log V)$（到達不可ノードは `-1` を返す）

```cpp
#include "mylib/Dijkstra.hpp"

// 1. 簡易関数 (従来互換)
vector<vector<pair<int, long long>>> g(n);
g[u].push_back({v, cost});
vector<long long> dist = dijkstra(g, 0); // 始点 0 からの最短距離

// 2. 構造体版 (経路復元・多始点・任意型 T)
Dijkstra<long long> dij(n);
dij.add_edge(u, v, cost);
dij.run(0);
auto path = dij.get_path(goal); // {0, ..., goal}

// 3. グリッド版
auto gdist = dijkstra_grid(grid, {sx, sy}, '#');
```

<details>
<summary><b>ソースコードを展開 (Dijkstra.hpp)</b></summary>

```cpp
#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <functional>
#include <optional>
#include <queue>
#include <string>
#include <utility>
#include <vector>

using namespace std;

// ============================================================================
// ダイクストラ法 (Dijkstra's Algorithm) O((V + E) log V)
// ============================================================================
// 【主な機能】
// 1. 簡易関数 (互換 API):
//    - dijkstra(g, start_pos) / dijkstra(g, starts): 各頂点への最短距離 (未到達は -1)
//    - dijkstra_with_path(g, start_pos): {dist, prev_node} を返す
//    - dijkstra_grid(...): グリッド上のダイクストラ法 (任意コスト・4/8方向対応)
//
// 2. Dijkstra<T> 構造体 (デフォルト T = long long):
//    - run(start) / run(starts) / get_path(target) / get_path_edges(target)
//    - is_reachable(v) / dist(v) / get_dist_optional(v) / dists()
// ============================================================================

template <typename T = long long> struct Dijkstra {
  struct Edge {
    int from;
    int to;
    T cost;
    int id;
  };

private:
  int n_;
  vector<Edge> edges_;
  vector<vector<int>> adj_;
  vector<T> dist_;
  vector<uint8_t> reached_;
  vector<int> parent_;
  vector<int> parent_edge_;

public:
  explicit Dijkstra(int n = 0) : n_(n), adj_(n) { assert(n >= 0); }

  explicit Dijkstra(const vector<vector<pair<int, T>>> &g)
      : n_((int)g.size()), adj_(g.size()) {
    for (int u = 0; u < n_; ++u) {
      for (const auto &p : g[u]) {
        add_edge(u, p.first, p.second);
      }
    }
  }

  int add_edge(int from, int to, T cost) {
    assert(0 <= from && from < n_);
    assert(0 <= to && to < n_);
    assert(cost >= 0);
    int id = (int)edges_.size();
    edges_.push_back({from, to, cost, id});
    adj_[from].push_back(id);
    return id;
  }

  void add_undirected_edge(int u, int v, T cost) {
    add_edge(u, v, cost);
    add_edge(v, u, cost);
  }

  void clear(int new_n = -1) {
    if (new_n >= 0) {
      assert(new_n >= 0);
      n_ = new_n;
    }
    edges_.clear();
    adj_.assign(n_, {});
    dist_.clear();
    reached_.clear();
    parent_.clear();
    parent_edge_.clear();
  }

  int num_vertices() const { return n_; }
  int num_edges() const { return (int)edges_.size(); }

  const vector<T> &run(int start = 0) {
    if (n_ == 0)
      return run(vector<int>{});
    assert(0 <= start && start < n_);
    return run(vector<int>{start});
  }

  const vector<T> &run(const vector<int> &starts) {
    dist_.assign(n_, (T)-1);
    reached_.assign(n_, 0);
    parent_.assign(n_, -1);
    parent_edge_.assign(n_, -1);

    using P = pair<T, int>;
    priority_queue<P, vector<P>, greater<P>> todo;
    for (int s : starts) {
      assert(0 <= s && s < n_);
      if (!reached_[s]) {
        reached_[s] = 1;
        dist_[s] = 0;
        todo.push({(T)0, s});
      }
    }

    while (!todo.empty()) {
      auto [c, u] = todo.top();
      todo.pop();
      if (c > dist_[u])
        continue;

      for (int eid : adj_[u]) {
        const auto &e = edges_[eid];
        int v = e.to;
        T nc = c + e.cost;
        if (!reached_[v] || nc < dist_[v]) {
          reached_[v] = 1;
          dist_[v] = nc;
          parent_[v] = u;
          parent_edge_[v] = e.id;
          todo.push({nc, v});
        }
      }
    }
    return dist_;
  }

  bool is_reachable(int v) const {
    assert(0 <= v && v < n_);
    return !reached_.empty() && reached_[v] != 0;
  }

  T dist(int v) const {
    assert(0 <= v && v < n_);
    assert(!dist_.empty());
    return dist_[v];
  }

  T operator[](int v) const { return dist(v); }
  const vector<T> &dists() const { return dist_; }

  optional<T> get_dist_optional(int v) const {
    if (!is_reachable(v))
      return nullopt;
    return dist_[v];
  }

  vector<int> get_path(int target) const {
    if (!is_reachable(target))
      return {};
    vector<int> path;
    for (int cur = target; cur != -1; cur = parent_[cur]) {
      path.push_back(cur);
    }
    reverse(path.begin(), path.end());
    return path;
  }

  vector<int> get_path_edges(int target) const {
    if (!is_reachable(target))
      return {};
    vector<int> path_edges;
    for (int cur = target; parent_[cur] != -1; cur = parent_[cur]) {
      path_edges.push_back(parent_edge_[cur]);
    }
    reverse(path_edges.begin(), path_edges.end());
    return path_edges;
  }
};

// ダイクストラ法 (単一始点最短経路)
// g: 隣接リスト g[from] = {{to, cost}, ...}
// start_pos: 始点
// 戻り値: 各頂点への最短距離 (到達不可は -1)
inline vector<long long>
dijkstra(const vector<vector<pair<int, long long>>> &g, int start_pos) {
  int n = (int)g.size();
  vector<long long> dist(n, -1);
  if (n == 0)
    return dist;
  assert(0 <= start_pos && start_pos < n);

  using P = pair<long long, int>;
  priority_queue<P, vector<P>, greater<P>> todo;
  dist[start_pos] = 0;
  todo.push({0, start_pos});

  while (!todo.empty()) {
    auto [c, p] = todo.top();
    todo.pop();
    if (c > dist[p]) {
      continue;
    }
    for (const auto &edge : g[p]) {
      int to = edge.first;
      long long cost = edge.second;
      assert(cost >= 0);
      long long nc = c + cost;
      if (dist[to] == -1 || nc < dist[to]) {
        dist[to] = nc;
        todo.push({nc, to});
      }
    }
  }
  return dist;
}

// 多始点ダイクストラ法
inline vector<long long>
dijkstra(const vector<vector<pair<int, long long>>> &g,
         const vector<int> &starts) {
  Dijkstra<long long> dij(g);
  return dij.run(starts);
}

// スペルミス互換用エイリアス
inline vector<long long> dijksta(const vector<vector<pair<int, long long>>> &g,
                                 int start_pos) {
  return dijkstra(g, start_pos);
}

// 経路復元用 prev_node 付きダイクストラ ({dist, prev_node} を返す)
inline pair<vector<long long>, vector<int>>
dijkstra_with_path(const vector<vector<pair<int, long long>>> &g,
                   int start_pos) {
  int n = (int)g.size();
  vector<long long> dist(n, -1);
  vector<int> prev_node(n, -1);
  if (n == 0)
    return {dist, prev_node};
  assert(0 <= start_pos && start_pos < n);

  using P = pair<long long, int>;
  priority_queue<P, vector<P>, greater<P>> todo;
  dist[start_pos] = 0;
  todo.push({0, start_pos});

  while (!todo.empty()) {
    auto [c, p] = todo.top();
    todo.pop();
    if (c > dist[p])
      continue;
    for (const auto &edge : g[p]) {
      int to = edge.first;
      long long cost = edge.second;
      assert(cost >= 0);
      long long nc = c + cost;
      if (dist[to] == -1 || nc < dist[to]) {
        dist[to] = nc;
        prev_node[to] = p;
        todo.push({nc, to});
      }
    }
  }
  return {dist, prev_node};
}

// --- グリッド版ダイクストラ法 ---
// step_cost(x, y, nx, ny) -> T: 0 以上なら移動コスト、負なら通行不可
template <typename T = long long, typename StepCost>
inline vector<vector<T>> dijkstra_grid(int h, int w,
                                       const vector<pair<int, int>> &starts,
                                       StepCost step_cost, int dirs = 4) {
  assert(h >= 0 && w >= 0);
  assert(dirs == 4 || dirs == 8);
  vector<vector<T>> dist(h, vector<T>(w, (T)-1));
  vector<vector<uint8_t>> reached(h, vector<uint8_t>(w, 0));
  if (h == 0 || w == 0)
    return dist;

  static constexpr int dx8[8] = {1, 0, -1, 0, 1, 1, -1, -1};
  static constexpr int dy8[8] = {0, 1, 0, -1, 1, -1, 1, -1};

  using P = pair<T, pair<int, int>>;
  priority_queue<P, vector<P>, greater<P>> todo;
  for (auto [sx, sy] : starts) {
    assert(0 <= sx && sx < h && 0 <= sy && sy < w);
    if (!reached[sx][sy]) {
      reached[sx][sy] = 1;
      dist[sx][sy] = 0;
      todo.push({(T)0, {sx, sy}});
    }
  }

  while (!todo.empty()) {
    auto [c, pos] = todo.top();
    auto [x, y] = pos;
    todo.pop();
    if (c > dist[x][y])
      continue;

    for (int k = 0; k < dirs; ++k) {
      int nx = x + dx8[k];
      int ny = y + dy8[k];
      if (nx < 0 || nx >= h || ny < 0 || ny >= w)
        continue;
      T w_step = (T)step_cost(x, y, nx, ny);
      if (w_step < 0)
        continue;
      T nc = c + w_step;
      if (!reached[nx][ny] || nc < dist[nx][ny]) {
        reached[nx][ny] = 1;
        dist[nx][ny] = nc;
        todo.push({nc, {nx, ny}});
      }
    }
  }
  return dist;
}

template <typename T = long long, typename StepCost>
inline vector<vector<T>> dijkstra_grid(int h, int w, pair<int, int> start,
                                       StepCost step_cost, int dirs = 4) {
  return dijkstra_grid<T>(h, w, vector<pair<int, int>>{start}, step_cost, dirs);
}

inline vector<vector<long long>>
dijkstra_grid(const vector<string> &grid, pair<int, int> start,
              char wall = '#', long long step = 1, int dirs = 4) {
  int h = (int)grid.size();
  int w = (h == 0) ? 0 : (int)grid[0].size();
  auto step_cost = [&](int, int, int nx, int ny) -> long long {
    return (grid[nx][ny] == wall) ? -1LL : step;
  };
  return dijkstra_grid<long long>(h, w, start, step_cost, dirs);
}
```

</details>

---

#### ZeroOneBFS (01-BFS・重み0/1最短経路)
辺の重みが 0 または 1 のみのグラフやグリッドにおいて、`deque` を用いて $O(V + E)$ で最短距離・最短経路を求めるライブラリです。多始点・経路復元・グリッド版（壁破壊コスト 1 や通行コスト 0/1 等）に対応します。
- **ファイル**: `mylib/ZeroOneBFS.hpp`
- **計算量**: $O(V + E)$（未到達は `-1`）

```cpp
#include "mylib/ZeroOneBFS.hpp"

// 1. グラフ版
ZeroOneBFS<long long> bfs(n);
bfs.add_edge(u, v, 0); // コスト 0
bfs.add_edge(u, w, 1); // コスト 1
bfs.run(0);
long long d = bfs.dist(goal);
auto path = bfs.get_path(goal);

// 2. 簡易関数版 / グリッド版
auto d_vec = zero_one_bfs(g, 0);
auto gdist = zero_one_bfs_grid(grid, {sx, sy}, '.'); // '.' がコスト0, それ以外がコスト1
```

<details>
<summary><b>ソースコードを展開 (ZeroOneBFS.hpp)</b></summary>

```cpp
#pragma once
#include <algorithm>
#include <cassert>
#include <deque>
#include <optional>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

using namespace std;

// ============================================================================
// 01-BFS (辺の重みが 0 または 1 のみのグラフに対する最短経路 O(V + E))
// ============================================================================
// 【主な機能】
// 1. ZeroOneBFS<T> (デフォルト T = long long):
//    - add_edge(from, to, w) / add_undirected_edge(u, v, w) (w は 0 または 1)
//    - run(start) / run(starts): 単一始点・多始点 01-BFS (到達不可は dist == -1)
//    - is_reachable(v), dist(v), get_dist_optional(v), dists()
//    - get_path(target), get_path_edges(target): 最短経路復元
//
// 2. 簡易関数:
//    - zero_one_bfs(g, start) / zero_one_bfs(g, starts)
//    - zero_one_bfs_with_path(g, start): {dist, prev_node} を返す
//    - zero_one_bfs_grid(...): グリッド上の 01-BFS (壁破壊や方向コスト 0/1 等)
//
// 使用例:
//   ZeroOneBFS<> bfs(n);
//   bfs.add_edge(u, v, w); // w in {0, 1}
//   bfs.run(0);
//   auto d = bfs.dist(goal);       // 未到達は -1
//   auto path = bfs.get_path(goal); // {0, ..., goal}
//
//   // 簡易関数版 (dijkstra 互換)
//   auto dist = zero_one_bfs(g, 0);
// ============================================================================

template <typename T = long long> struct ZeroOneBFS {
  struct Edge {
    int from;
    int to;
    int cost;
    int id;
  };

private:
  int n_;
  vector<Edge> edges_;
  vector<vector<int>> adj_;
  vector<T> dist_;
  vector<uint8_t> reached_;
  vector<int> parent_;
  vector<int> parent_edge_;

public:
  explicit ZeroOneBFS(int n = 0) : n_(n), adj_(n) { assert(n >= 0); }

  template <typename W>
  explicit ZeroOneBFS(const vector<vector<pair<int, W>>> &g)
      : n_((int)g.size()), adj_(g.size()) {
    for (int u = 0; u < n_; ++u) {
      for (const auto &p : g[u]) {
        add_edge(u, p.first, (int)p.second);
      }
    }
  }

  int add_edge(int from, int to, int cost) {
    assert(0 <= from && from < n_);
    assert(0 <= to && to < n_);
    assert(cost == 0 || cost == 1);
    int id = (int)edges_.size();
    edges_.push_back({from, to, cost, id});
    adj_[from].push_back(id);
    return id;
  }

  void add_undirected_edge(int u, int v, int cost) {
    add_edge(u, v, cost);
    add_edge(v, u, cost);
  }

  void clear(int new_n = -1) {
    if (new_n >= 0) {
      assert(new_n >= 0);
      n_ = new_n;
    }
    edges_.clear();
    adj_.assign(n_, {});
    dist_.clear();
    reached_.clear();
    parent_.clear();
    parent_edge_.clear();
  }

  int num_vertices() const { return n_; }
  int num_edges() const { return (int)edges_.size(); }

  const vector<T> &run(int start = 0) {
    if (n_ == 0)
      return run(vector<int>{});
    assert(0 <= start && start < n_);
    return run(vector<int>{start});
  }

  const vector<T> &run(const vector<int> &starts) {
    dist_.assign(n_, (T)-1);
    reached_.assign(n_, 0);
    parent_.assign(n_, -1);
    parent_edge_.assign(n_, -1);

    deque<pair<T, int>> todo;
    for (int s : starts) {
      assert(0 <= s && s < n_);
      if (!reached_[s]) {
        reached_[s] = 1;
        dist_[s] = 0;
        todo.push_back({(T)0, s});
      }
    }

    while (!todo.empty()) {
      auto [c, u] = todo.front();
      todo.pop_front();
      if (c != dist_[u])
        continue;

      for (int eid : adj_[u]) {
        const auto &e = edges_[eid];
        int v = e.to;
        T nc = c + (T)e.cost;
        if (!reached_[v] || nc < dist_[v]) {
          reached_[v] = 1;
          dist_[v] = nc;
          parent_[v] = u;
          parent_edge_[v] = e.id;
          if (e.cost == 0) {
            todo.push_front({nc, v});
          } else {
            todo.push_back({nc, v});
          }
        }
      }
    }
    return dist_;
  }

  bool is_reachable(int v) const {
    assert(0 <= v && v < n_);
    return !reached_.empty() && reached_[v] != 0;
  }

  T dist(int v) const {
    assert(0 <= v && v < n_);
    assert(!dist_.empty());
    return dist_[v];
  }

  T operator[](int v) const { return dist(v); }
  const vector<T> &dists() const { return dist_; }

  optional<T> get_dist_optional(int v) const {
    if (!is_reachable(v))
      return nullopt;
    return dist_[v];
  }

  vector<int> get_path(int target) const {
    if (!is_reachable(target))
      return {};
    vector<int> path;
    for (int cur = target; cur != -1; cur = parent_[cur]) {
      path.push_back(cur);
    }
    reverse(path.begin(), path.end());
    return path;
  }

  vector<int> get_path_edges(int target) const {
    if (!is_reachable(target))
      return {};
    vector<int> path_edges;
    for (int cur = target; parent_[cur] != -1; cur = parent_[cur]) {
      path_edges.push_back(parent_edge_[cur]);
    }
    reverse(path_edges.begin(), path_edges.end());
    return path_edges;
  }
};

// --- 簡易呼び出し関数 ---
template <typename W = long long>
inline vector<long long>
zero_one_bfs(const vector<vector<pair<int, W>>> &g, int start = 0) {
  ZeroOneBFS<long long> bfs(g);
  return bfs.run(start);
}

template <typename W = long long>
inline vector<long long>
zero_one_bfs(const vector<vector<pair<int, W>>> &g, const vector<int> &starts) {
  ZeroOneBFS<long long> bfs(g);
  return bfs.run(starts);
}

template <typename W = long long>
inline pair<vector<long long>, vector<int>>
zero_one_bfs_with_path(const vector<vector<pair<int, W>>> &g, int start = 0) {
  int n = (int)g.size();
  vector<long long> dist(n, -1);
  vector<int> prev_node(n, -1);
  if (n == 0)
    return {dist, prev_node};
  assert(0 <= start && start < n);

  deque<pair<long long, int>> todo;
  dist[start] = 0;
  todo.push_back({0, start});

  while (!todo.empty()) {
    auto [c, u] = todo.front();
    todo.pop_front();
    if (c != dist[u])
      continue;
    for (const auto &edge : g[u]) {
      int to = edge.first;
      int w = (int)edge.second;
      assert(w == 0 || w == 1);
      long long nc = c + w;
      if (dist[to] == -1 || nc < dist[to]) {
        dist[to] = nc;
        prev_node[to] = u;
        if (w == 0)
          todo.push_front({nc, to});
        else
          todo.push_back({nc, to});
      }
    }
  }
  return {dist, prev_node};
}

// --- グリッド版 01-BFS ---
// step_cost(x, y, nx, ny) -> int: 0 (push_front), 1 (push_back), -1 (通行不可)
template <typename T = long long, typename StepCost>
inline vector<vector<T>> zero_one_bfs_grid(int h, int w,
                                           const vector<pair<int, int>> &starts,
                                           StepCost step_cost, int dirs = 4) {
  assert(h >= 0 && w >= 0);
  assert(dirs == 4 || dirs == 8);
  vector<vector<T>> dist(h, vector<T>(w, (T)-1));
  if (h == 0 || w == 0)
    return dist;

  static constexpr int dx8[8] = {1, 0, -1, 0, 1, 1, -1, -1};
  static constexpr int dy8[8] = {0, 1, 0, -1, 1, -1, 1, -1};

  deque<pair<T, pair<int, int>>> todo;
  for (auto [sx, sy] : starts) {
    assert(0 <= sx && sx < h && 0 <= sy && sy < w);
    if (dist[sx][sy] == (T)-1) {
      dist[sx][sy] = 0;
      todo.push_back({(T)0, {sx, sy}});
    }
  }

  while (!todo.empty()) {
    auto [c, pos] = todo.front();
    auto [x, y] = pos;
    todo.pop_front();
    if (c != dist[x][y])
      continue;

    for (int k = 0; k < dirs; ++k) {
      int nx = x + dx8[k];
      int ny = y + dy8[k];
      if (nx < 0 || nx >= h || ny < 0 || ny >= w)
        continue;
      int w_step = (int)step_cost(x, y, nx, ny);
      if (w_step < 0)
        continue;
      assert(w_step == 0 || w_step == 1);
      T nc = c + (T)w_step;
      if (dist[nx][ny] == (T)-1 || nc < dist[nx][ny]) {
        dist[nx][ny] = nc;
        if (w_step == 0)
          todo.push_front({nc, {nx, ny}});
        else
          todo.push_back({nc, {nx, ny}});
      }
    }
  }
  return dist;
}

template <typename T = long long, typename StepCost>
inline vector<vector<T>> zero_one_bfs_grid(int h, int w, pair<int, int> start,
                                           StepCost step_cost, int dirs = 4) {
  return zero_one_bfs_grid<T>(h, w, vector<pair<int, int>>{start}, step_cost,
                              dirs);
}

// 文字グリッド版 (cost0_ch への移動はコスト 0、それ以外はコスト 1、blocked_ch は進入不可)
inline vector<vector<long long>>
zero_one_bfs_grid(const vector<string> &grid, pair<int, int> start,
                  char cost0_ch = '.', char blocked_ch = '\0', int dirs = 4) {
  int h = (int)grid.size();
  int w = (h == 0) ? 0 : (int)grid[0].size();
  auto step_cost = [&](int, int, int nx, int ny) -> int {
    char ch = grid[nx][ny];
    if (blocked_ch != '\0' && ch == blocked_ch)
      return -1;
    return (ch == cost0_ch) ? 0 : 1;
  };
  return zero_one_bfs_grid<long long>(h, w, start, step_cost, dirs);
}
```

</details>

---

#### BellmanFord (多機能ベルマンフォード法)
負の重みを持つ有向・無向グラフに対する単一始点・多始点最短経路、到達可能な負閉路の影響を受ける頂点 (`-INF`) の厳密判定、最長経路 (`+INF` 判定)、SPFA、単純閉路の復元、辺数制約付き最短・最長路、最小/最大平均重み閉路 (Karp のアルゴリズム)、および Johnson のポテンシャル・全点対最短経路 (APSP) を包括的に提供します。（差分制約系 / 牛ゲー専用ライブラリは [`DifferenceConstraints.hpp`](#differenceconstraints-差分制約系牛ゲー) として独立しています）
- **ファイル**: `mylib/BellmanFord.hpp`
- **計算量**:
  - ベルマンフォード法 (`run` / `run_max` / `run_all_sources`): $O(VE)$
  - SPFA (`run_spfa` / `run_spfa_max`): 平均 $O(E)$ (疎グラフ)、FIFO キューにより最悪 $O(VE)$ 保証
  - 辺数制約付きウォーク (`*_k_edges`): $O(k(V + E))$
  - 最小/最大平均重み閉路 (`min_mean_cycle` / `max_mean_cycle`): $O(VE)$
  - 全点対最短経路 (`all_pairs_shortest_path`, Johnson法): $O(VE + VE \log V)$

**主なクラスと機能:**
- `BellmanFord<T>` (既定 `T = long long`, `int` / `double` / `__int128_t` 対応)
  - コンストラクタ: `BellmanFord(n, eps = 0)` / `BellmanFord(g, eps = 0)` / `BellmanFord(n, edges, eps = 0)` (`vector<tuple<int, int, T>>`)
  - 実行系 (最短路): `run(start)` / `run(starts)` / `run_all_sources()` / `run_with_init(init_dist)`
  - 実行系 (最長路): `run_max(start)` / `run_max(starts)` / `run_max_with_init(init_dist)`
  - 実行系 (SPFA): `run_spfa(start, find_all_unbounded = false)` / `run_spfa(starts, ...)` / `run_spfa_all_sources(...)` / `run_spfa_with_init(...)` / `run_spfa_max(...)`
  - 状態・距離参照: `dist(v)` (`bf[v]`), `get_dist_optional(v)`, `is_reachable(v)`, `has_finite_dist(v)`, `is_neg_inf(v)`, `is_pos_inf(v)`, `has_negative_cycle()`, `has_positive_cycle()`, `get_unbounded_vertices()`, `get_neg_inf_vertices()`
  - 経路・閉路復元: `get_path(t)`, `get_path_edges(t)`, `get_cycle()`, `get_cycle_edges()`, `find_negative_cycle(start)`, `find_any_negative_cycle()`
  - 辺数制約路: `shortest_path_at_most_k_edges(...)`, `shortest_path_exact_k_edges(...)`, `longest_path_at_most_k_edges(...)`, `longest_path_exact_k_edges(...)`
  - 平均重み閉路: `min_mean_cycle(reconstruct_cycle = true)`, `max_mean_cycle(...)` (`MeanCycleResult`: 整数重み時は既約分数 `num / den` で誤差なし比較可能、`cycle` / `cycle_edges` 復元付き)
  - グラフ操作・APSP: `reversed()`, `compute_potentials()`, `all_pairs_shortest_path()`
- `bellman_ford(g, start)`: `Dijkstra.hpp` と同じ隣接リスト形式から直接実行して `BellmanFord<T>` オブジェクトを返す簡易ラッパ

**使用例:**
```cpp
// 1. 基本の最短経路 & 負閉路 (-INF) 判定・復元
BellmanFord<long long> bf(n);
bf.add_edge(0, 1, 4);
bf.add_edge(1, 2, -5);
bf.add_edge(2, 1, 2); // 1 <-> 2 はコスト -3 の負閉路

bool no_neg_cycle = bf.run(0);
if (bf.is_neg_inf(target)) {
    cout << "-INF\n";
    auto cyc = bf.get_cycle(); // 負閉路の頂点列 [..., x, ..., x]
} else if (bf.has_finite_dist(target)) {
    cout << bf.dist(target) << "\n";
    auto path = bf.get_path(target); // [0, ..., target]
}

// 2. 最小平均重み閉路・辺数制約路・Johnson APSP
auto mc = bf.min_mean_cycle(); // mc.has_cycle, mc.num, mc.den, mc.value, mc.cycle
auto dist_k = bf.shortest_path_at_most_k_edges(0, 3);
auto apsp = bf.all_pairs_shortest_path(); // 負閉路があれば nullopt
```

<details>
<summary><b>ソースコードを展開 (BellmanFord.hpp)</b></summary>

```cpp
#pragma once
#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <queue>
#include <tuple>
#include <type_traits>
#include <utility>
#include <vector>

using namespace std;

// ============================================================================
// 多機能ベルマンフォード法・SPFA・最小平均閉路ライブラリ (BellmanFord)
// ============================================================================
// 【概要】
// 負の重みを持つ有向/無向グラフに対する単一始点・多始点最短経路、負閉路検出と復元、
// 到達可能な負閉路の影響を受ける頂点 (-INF) の厳密判定、最長経路 (+INF 判定対応)、
// SPFA、辺数制約付き最短経路、最小/最大平均重み閉路 (Karp のアルゴリズム)、
// Johnson のポテンシャル計算・全点対最短経路 (APSP) をひとつのヘッダで提供します。
// (※ 差分制約系 / 牛ゲー専用ライブラリは DifferenceConstraints.hpp に独立)
//
// 【主な機能】
// 1. BellmanFord<T> (デフォルト T = long long):
//    - run(start) / run(starts) / run_all_sources() / run_with_init(init_dist)
//    - run_max(start) / run_max(starts) (最長経路 / 最大スコア、+INF 判定対応)
//    - run_spfa(...) / run_spfa_max(...) (FIFOキュー高速化・O(VE)最悪保証)
//    - 厳密な状態管理: is_reachable(v), is_neg_inf(v), is_pos_inf(v), has_finite_dist(v)
//    - 最短/最長経路の復元: get_path(t), get_path_edges(t)
//    - 負閉路/正閉路の検出と単純閉路の復元: get_cycle(), get_cycle_edges(),
//      find_negative_cycle(start), find_any_negative_cycle()
//    - 辺数制限最短・最長路:
//      shortest_path_at_most_k_edges(start, k), shortest_path_exact_k_edges(start, k)
//    - 最小/最大平均重み閉路 (Karp の O(VE) アルゴリズム + 整数誤差なし既約分数 & 閉路復元):
//      min_mean_cycle(), max_mean_cycle()
//    - グラフ反転・ポテンシャル・全点対最短路:
//      reversed(), compute_potentials(), all_pairs_shortest_path()
//
// 2. 簡易関数:
//    - bellman_ford(g, start): 隣接リストから即座に実行済みの BellmanFord を返す
// ============================================================================

namespace bf_internal {

template <typename T> struct Limits {
  static constexpr T max_val() {
    if constexpr (is_same_v<T, __int128_t>) {
      return (T)((((unsigned __int128)1) << 126) - 1 + (((unsigned __int128)1) << 126));
    } else {
      return numeric_limits<T>::max();
    }
  }
  static constexpr T min_val() {
    if constexpr (is_same_v<T, __int128_t>) {
      return -max_val() - 1;
    } else {
      return numeric_limits<T>::lowest();
    }
  }
};

template <typename T> inline T abs_val(T x) { return x < 0 ? -x : x; }

template <typename T> inline T gcd_val(T a, T b) {
  a = abs_val(a);
  b = abs_val(b);
  while (b != 0) {
    a %= b;
    swap(a, b);
  }
  return a;
}

} // namespace bf_internal

template <typename T = long long> struct BellmanFord {
  static constexpr T INF = bf_internal::Limits<T>::max_val() / 2;
  static constexpr T NEG_INF = bf_internal::Limits<T>::min_val() / 2;

  enum VertexState : uint8_t {
    UNREACHABLE = 0,
    FINITE = 1,
    UNBOUNDED = 2, // 最小化時は -INF、最大化時は +INF
  };

  struct Edge {
    int from;
    int to;
    T cost;
    int id;
  };

  struct MeanCycleResult {
    bool has_cycle = false;
    long double value = 0; // 平均重み (少数)
    T num = 0;             // 整数型時の既約分数分子 (num / den)
    int den = 1;           // 整数型時の既約分数分母 (> 0)
    vector<int> cycle;       // 単純閉路の頂点列 [v_0, v_1, ..., v_k(=v_0)]
    vector<int> cycle_edges; // 単純閉路の辺 ID 列 [e_0, ..., e_{k-1}]
  };

private:
  int n_;
  T eps_;
  vector<Edge> edges_;
  vector<vector<int>> adj_; // adj_[u] = edge indices from u

  // 直近の実行結果
  vector<T> dist_;
  vector<VertexState> state_;
  vector<int> parent_;
  vector<int> parent_edge_;
  bool has_unbounded_ = false;
  bool last_maximize_ = false;
  int last_cycle_node_ = -1;
  int last_clamped_node_ = -1;

  // オーバーフロー安全な加算・クランプ判定
  pair<T, bool> add_clamped(T d, T cost) const {
    if constexpr (is_integral_v<T> && sizeof(T) <= 8) {
      __int128 res = (__int128)d + (__int128)cost;
      if (res <= (__int128)NEG_INF) return {NEG_INF, true};
      if (res >= (__int128)INF) return {INF, true};
      return {(T)res, false};
    } else if constexpr (is_same_v<T, __int128_t>) {
      if (cost < 0 && d < NEG_INF - cost) return {NEG_INF, true};
      if (cost > 0 && d > INF - cost) return {INF, true};
      T res = d + cost;
      if (res <= NEG_INF) return {NEG_INF, true};
      if (res >= INF) return {INF, true};
      return {res, false};
    } else {
      T res = d + cost;
      if (res <= NEG_INF) return {NEG_INF, true};
      if (res >= INF) return {INF, true};
      return {res, false};
    }
  }

  bool is_better(T cand, T cur, bool maximize) const {
    if (maximize) {
      return cand > cur + eps_;
    } else {
      return cand < cur - eps_;
    }
  }

  void reset_result(bool maximize) {
    last_maximize_ = maximize;
    T unreach_val = maximize ? NEG_INF : INF;
    dist_.assign(n_, unreach_val);
    state_.assign(n_, UNREACHABLE);
    parent_.assign(n_, -1);
    parent_edge_.assign(n_, -1);
    has_unbounded_ = false;
    last_cycle_node_ = -1;
    last_clamped_node_ = -1;
  }

  // seed 配列の頂点から到達可能なすべての頂点へ UNBOUNDED (-INF / +INF) を伝播
  void propagate_unbounded_bfs(const vector<bool> &seeds, bool maximize) {
    T unb_val = maximize ? INF : NEG_INF;
    queue<int> q;
    for (int i = 0; i < n_; ++i) {
      if (seeds[i]) {
        state_[i] = UNBOUNDED;
        dist_[i] = unb_val;
        q.push(i);
      }
    }
    while (!q.empty()) {
      int u = q.front();
      q.pop();
      for (int eid : adj_[u]) {
        int v = edges_[eid].to;
        if (state_[v] != UNBOUNDED) {
          state_[v] = UNBOUNDED;
          dist_[v] = unb_val;
          q.push(v);
        }
      }
    }
  }

  // 決定論的ベルマンフォード本体 O(VE)
  bool run_core(const vector<T> &init_dist, bool maximize) {
    assert((int)init_dist.size() == n_);
    reset_result(maximize);
    if (n_ == 0) return true;

    T unreach_val = maximize ? NEG_INF : INF;
    for (int i = 0; i < n_; ++i) {
      if (init_dist[i] != unreach_val) {
        dist_[i] = init_dist[i];
        state_[i] = FINITE;
      }
    }

    vector<bool> neg_seed(n_, false);

    for (int it = 0; it < n_; ++it) {
      bool updated = false;
      for (const auto &e : edges_) {
        if (state_[e.from] == UNREACHABLE) continue;
        auto [cand, clamped] = add_clamped(dist_[e.from], e.cost);

        if (clamped) {
          bool hit_unb_dir = maximize ? (cand >= INF) : (cand <= NEG_INF);
          if (hit_unb_dir) {
            bool can_relax = (state_[e.to] == UNREACHABLE) || !neg_seed[e.to];
            if (can_relax) {
              dist_[e.to] = cand;
              state_[e.to] = FINITE;
              if (!neg_seed[e.to]) {
                parent_[e.to] = e.from;
                parent_edge_[e.to] = e.id;
                last_clamped_node_ = e.to;
              }
              neg_seed[e.to] = true;
              has_unbounded_ = true;
              updated = true;
            }
            continue;
          }
        }

        if (state_[e.to] == UNREACHABLE || is_better(cand, dist_[e.to], maximize)) {
          dist_[e.to] = cand;
          state_[e.to] = FINITE;
          parent_[e.to] = e.from;
          parent_edge_[e.to] = e.id;
          updated = true;
          if (it == n_ - 1) {
            neg_seed[e.to] = true;
            has_unbounded_ = true;
            last_cycle_node_ = e.to;
          }
        }
      }
      if (it < n_ - 1 && !updated) {
        break;
      }
    }

    if (has_unbounded_) {
      propagate_unbounded_bfs(neg_seed, maximize);
      return false;
    }
    return true;
  }

  // SPFA (Shortest Path Faster Algorithm / 標準FIFOキューで最悪O(VE)保証) 本体
  bool run_spfa_core(const vector<T> &init_dist, bool maximize, bool find_all_unbounded) {
    assert((int)init_dist.size() == n_);
    reset_result(maximize);
    if (n_ == 0) return true;

    T unreach_val = maximize ? NEG_INF : INF;
    T unb_val = maximize ? INF : NEG_INF;

    queue<int> q;
    vector<bool> in_q(n_, false);
    vector<int> path_len(n_, 0);

    for (int i = 0; i < n_; ++i) {
      if (init_dist[i] != unreach_val) {
        dist_[i] = init_dist[i];
        state_[i] = FINITE;
        q.push(i);
        in_q[i] = true;
      }
    }
    if (q.empty()) return true;

    auto mark_subtree_unbounded = [&](int root) {
      queue<int> bq;
      state_[root] = UNBOUNDED;
      dist_[root] = unb_val;
      bq.push(root);
      while (!bq.empty()) {
        int cur = bq.front();
        bq.pop();
        for (int eid : adj_[cur]) {
          int nxt = edges_[eid].to;
          if (state_[nxt] != UNBOUNDED) {
            state_[nxt] = UNBOUNDED;
            dist_[nxt] = unb_val;
            bq.push(nxt);
          }
        }
      }
    };

    auto check_parent_cycle = [&](int v) -> pair<bool, int> {
      int cur = v;
      for (int step = 1; step <= n_; ++step) {
        cur = parent_[cur];
        if (cur == -1) return {false, step - 1};
      }
      return {true, n_};
    };

    int rounds = 0;
    int rem_in_round = (int)q.size();

    while (!q.empty()) {
      int u = q.front();
      q.pop();
      in_q[u] = false;

      if (state_[u] != UNBOUNDED) {
        for (int eid : adj_[u]) {
          const auto &e = edges_[eid];
          int v = e.to;
          if (state_[v] == UNBOUNDED) continue;

          auto [cand, clamped] = add_clamped(dist_[u], e.cost);
          bool hit_unb_clamp = clamped && (maximize ? (cand >= INF) : (cand <= NEG_INF));

          if (hit_unb_clamp) {
            dist_[v] = cand;
            parent_[v] = u;
            parent_edge_[v] = e.id;
            has_unbounded_ = true;
            if (last_clamped_node_ == -1) last_clamped_node_ = v;
            if (!find_all_unbounded) {
              state_[v] = UNBOUNDED;
              return false;
            }
            mark_subtree_unbounded(v);
            if (state_[u] == UNBOUNDED) break;
            continue;
          }

          if (state_[v] == UNREACHABLE || is_better(cand, dist_[v], maximize)) {
            dist_[v] = cand;
            state_[v] = FINITE;
            parent_[v] = u;
            parent_edge_[v] = e.id;
            path_len[v] = path_len[u] + 1;

            if (path_len[v] >= n_) {
              auto [has_cyc, actual_len] = check_parent_cycle(v);
              if (has_cyc) {
                has_unbounded_ = true;
                if (last_cycle_node_ == -1) last_cycle_node_ = v;
                if (!find_all_unbounded) {
                  state_[v] = UNBOUNDED;
                  dist_[v] = unb_val;
                  return false;
                }
                mark_subtree_unbounded(v);
                if (state_[u] == UNBOUNDED) break;
                continue;
              }
              path_len[v] = actual_len;
            }

            if (!in_q[v]) {
              q.push(v);
              in_q[v] = true;
            }
          }
        }
      }

      if (--rem_in_round == 0) {
        rounds++;
        if (!q.empty()) {
          if (rounds >= n_) {
            // 負閉路判定のラウンド上限に達した場合も O(VE) 決定論的処理で厳密完了
            return run_core(init_dist, maximize);
          }
          rem_in_round = (int)q.size();
        }
      }
    }

    return !has_unbounded_;
  }

  // 辺数制約付きウォーク (at_most_k / exact_k) 共通エンジン
  vector<T> walk_k_edges_core(const vector<int> &starts, int k, bool exact, bool maximize) const {
    assert(k >= 0);
    T unreach_val = maximize ? NEG_INF : INF;
    vector<T> dp(n_, unreach_val);
    vector<uint8_t> has(n_, 0);
    for (int s : starts) {
      assert(0 <= s && s < n_);
      dp[s] = 0;
      has[s] = 1;
    }

    for (int step = 0; step < k; ++step) {
      vector<T> ndp = exact ? vector<T>(n_, unreach_val) : dp;
      vector<uint8_t> nhas = exact ? vector<uint8_t>(n_, 0) : has;
      bool changed = false;

      for (const auto &e : edges_) {
        if (!has[e.from]) continue;
        auto [cand, _] = add_clamped(dp[e.from], e.cost);
        if (!nhas[e.to] || is_better(cand, ndp[e.to], maximize)) {
          ndp[e.to] = cand;
          nhas[e.to] = 1;
          changed = true;
        }
      }
      dp.swap(ndp);
      has.swap(nhas);
      if (!exact && !changed) break;
    }
    return dp;
  }

  // Karp のアルゴリズムによる最小/最大平均重み閉路
  MeanCycleResult mean_cycle_core(bool maximize, bool reconstruct_cycle) const {
    MeanCycleResult res;
    if (n_ == 0 || edges_.empty()) return res;

    using DP_T = conditional_t<is_integral_v<T> && sizeof(T) < 8, long long, T>;
    constexpr DP_T DP_INF = bf_internal::Limits<DP_T>::max_val() / 2;

    vector<DP_T> dp((size_t)(n_ + 1) * n_, DP_INF);
    for (int v = 0; v < n_; ++v) dp[v] = 0;

    for (int k = 1; k <= n_; ++k) {
      size_t prev_off = (size_t)(k - 1) * n_;
      size_t cur_off = (size_t)k * n_;
      for (const auto &e : edges_) {
        if (dp[prev_off + e.from] == DP_INF) continue;
        DP_T w = maximize ? (DP_T)(-e.cost) : (DP_T)e.cost;
        DP_T cand = dp[prev_off + e.from] + w;
        if (cand < dp[cur_off + e.to]) {
          dp[cur_off + e.to] = cand;
        }
      }
    }

    size_t last_off = (size_t)n_ * n_;
    bool found = false;

    if constexpr (is_integral_v<T>) {
      __int128 best_num = 0;
      int best_den = 1;

      for (int v = 0; v < n_; ++v) {
        if (dp[last_off + v] == DP_INF) continue;
        bool has_k = false;
        __int128 max_num = 0;
        int max_den = 1;

        for (int k = 0; k < n_; ++k) {
          size_t off = (size_t)k * n_;
          if (dp[off + v] == DP_INF) continue;
          __int128 num = (__int128)dp[last_off + v] - (__int128)dp[off + v];
          int den = n_ - k;
          if (!has_k || num * max_den > max_num * den) {
            has_k = true;
            max_num = num;
            max_den = den;
          }
        }
        if (has_k) {
          if (!found || max_num * best_den < best_num * max_den) {
            found = true;
            best_num = max_num;
            best_den = max_den;
          }
        }
      }

      if (!found) return res;
      res.has_cycle = true;
      __int128 g = bf_internal::gcd_val(best_num, (__int128)best_den);
      __int128 final_num = (maximize ? -best_num : best_num) / g;
      int final_den = (int)((__int128)best_den / g);
      res.num = (T)final_num;
      res.den = final_den;
      res.value = (long double)final_num / (long double)final_den;

      if (reconstruct_cycle) {
        // 元のグラフ（最小化側へ変換）の既約分数 (p / q) を用いて、
        // w'(e) = (q * w(e) - p) * (n + 1) - 1 と変換すると、
        // 平均重みがちょうど p/q の閉路のみが負閉路 (重み -L) となる
        __int128 p = best_num / g;
        __int128 q = (__int128)best_den / g;
        BellmanFord<__int128_t> bf_ext(n_);
        for (const auto &e : edges_) {
          __int128 w = maximize ? -(__int128)e.cost : (__int128)e.cost;
          __int128 nw = (q * w - p) * (n_ + 1) - 1;
          bf_ext.add_edge(e.from, e.to, nw);
        }
        if (!bf_ext.run_all_sources()) {
          res.cycle = bf_ext.get_cycle();
          res.cycle_edges = bf_ext.get_cycle_edges();
        }
      }
    } else {
      long double best_mean = 0;
      for (int v = 0; v < n_; ++v) {
        if (dp[last_off + v] == DP_INF) continue;
        bool has_k = false;
        long double max_val = 0;
        for (int k = 0; k < n_; ++k) {
          size_t off = (size_t)k * n_;
          if (dp[off + v] == DP_INF) continue;
          long double val = ((long double)dp[last_off + v] - (long double)dp[off + v]) / (n_ - k);
          if (!has_k || val > max_val) {
            has_k = true;
            max_val = val;
          }
        }
        if (has_k && (!found || max_val < best_mean)) {
          found = true;
          best_mean = max_val;
        }
      }

      if (!found) return res;
      res.has_cycle = true;
      res.value = maximize ? -best_mean : best_mean;

      if (reconstruct_cycle) {
        long double scale = max((long double)1.0, fabsl(best_mean));
        for (long double shift : {(long double)1e-11 * scale, (long double)1e-8 * scale, (long double)1e-5 * scale}) {
          BellmanFord<long double> bf_ext(n_);
          for (const auto &e : edges_) {
            long double w = maximize ? -(long double)e.cost : (long double)e.cost;
            bf_ext.add_edge(e.from, e.to, w - best_mean - shift);
          }
          if (!bf_ext.run_all_sources()) {
            res.cycle = bf_ext.get_cycle();
            res.cycle_edges = bf_ext.get_cycle_edges();
            if (!res.cycle.empty()) break;
          }
        }
      }
    }

    return res;
  }

public:
  explicit BellmanFord(int n = 0, T eps = 0)
      : n_(n), eps_(eps), adj_(n) {
    assert(n >= 0);
  }

  // 隣接リスト g[u] = {{v, cost}, ...} から構築
  explicit BellmanFord(const vector<vector<pair<int, T>>> &g, T eps = 0)
      : n_((int)g.size()), eps_(eps), adj_(g.size()) {
    for (int u = 0; u < n_; ++u) {
      for (const auto &p : g[u]) {
        add_edge(u, p.first, p.second);
      }
    }
  }

  // 辺リスト (from, to, cost) の配列から構築
  explicit BellmanFord(int n, const vector<tuple<int, int, T>> &edges, T eps = 0)
      : n_(n), eps_(eps), adj_(n) {
    assert(n >= 0);
    edges_.reserve(edges.size());
    for (const auto &e : edges) {
      add_edge(get<0>(e), get<1>(e), get<2>(e));
    }
  }

  // 有向辺の追加 (辺 ID を返す)
  int add_edge(int from, int to, T cost) {
    assert(0 <= from && from < n_);
    assert(0 <= to && to < n_);
    int id = (int)edges_.size();
    edges_.push_back({from, to, cost, id});
    adj_[from].push_back(id);
    return id;
  }

  // 無向辺の追加
  void add_undirected_edge(int u, int v, T cost) {
    add_edge(u, v, cost);
    add_edge(v, u, cost);
  }

  // 浮動小数点比較時の許容誤差を設定
  void set_eps(T eps) { eps_ = eps; }

  // すべての辺・結果を削除 (頂点数は維持または再設定)
  void clear(int new_n = -1) {
    if (new_n >= 0) n_ = new_n;
    edges_.clear();
    adj_.assign(n_, {});
    dist_.clear();
    state_.clear();
    parent_.clear();
    parent_edge_.clear();
    has_unbounded_ = false;
    last_cycle_node_ = -1;
    last_clamped_node_ = -1;
  }

  int num_vertices() const { return n_; }
  int num_edges() const { return (int)edges_.size(); }
  const vector<Edge> &edges() const { return edges_; }

  // すべての辺の向きを反転させたグラフを返す (終点固定最短路などに有用)
  BellmanFord<T> reversed() const {
    BellmanFord<T> rev(n_, eps_);
    for (const auto &e : edges_) {
      rev.add_edge(e.to, e.from, e.cost);
    }
    return rev;
  }

  // --- 最短経路 (最小化) 実行 ---
  // 戻り値: true = 始点から到達可能な負閉路なし / false = 負閉路あり
  bool run(int start = 0) {
    if (n_ == 0) return run_core({}, false);
    assert(0 <= start && start < n_);
    vector<T> init(n_, INF);
    init[start] = 0;
    return run_core(init, false);
  }

  // 多始点最短経路 (starts の各頂点を初期コスト 0 とする)
  bool run(const vector<int> &starts) {
    vector<T> init(n_, INF);
    for (int s : starts) {
      assert(0 <= s && s < n_);
      init[s] = 0;
    }
    return run_core(init, false);
  }

  // 全頂点を初期コスト 0 で実行 (グラフ全体の任意の負閉路検出 & ポテンシャル計算)
  bool run_all_sources() {
    vector<T> init(n_, 0);
    return run_core(init, false);
  }

  // 任意の初期距離配列を指定して実行 (INF は未到達扱い)
  bool run_with_init(const vector<T> &init_dist) {
    return run_core(init_dist, false);
  }

  // --- 最長経路 (最大化) 実行 ---
  // 戻り値: true = 到達可能な正閉路なし / false = 正閉路あり (+INF あり)
  bool run_max(int start = 0) {
    if (n_ == 0) return run_core({}, true);
    assert(0 <= start && start < n_);
    vector<T> init(n_, NEG_INF);
    init[start] = 0;
    return run_core(init, true);
  }

  bool run_max(const vector<int> &starts) {
    vector<T> init(n_, NEG_INF);
    for (int s : starts) {
      assert(0 <= s && s < n_);
      init[s] = 0;
    }
    return run_core(init, true);
  }

  bool run_max_with_init(const vector<T> &init_dist) {
    return run_core(init_dist, true);
  }

  // --- SPFA (Shortest Path Faster Algorithm) ---
  // find_all_unbounded = false: 負閉路/正閉路を検知した瞬間に早期終了し false を返す
  // find_all_unbounded = true : 閉路の影響を受けるすべての頂点を厳密にマークして継続する
  bool run_spfa(int start = 0, bool find_all_unbounded = false) {
    if (n_ == 0) return run_spfa_core({}, false, find_all_unbounded);
    assert(0 <= start && start < n_);
    vector<T> init(n_, INF);
    init[start] = 0;
    return run_spfa_core(init, false, find_all_unbounded);
  }

  bool run_spfa(const vector<int> &starts, bool find_all_unbounded = false) {
    vector<T> init(n_, INF);
    for (int s : starts) {
      assert(0 <= s && s < n_);
      init[s] = 0;
    }
    return run_spfa_core(init, false, find_all_unbounded);
  }

  bool run_spfa_all_sources(bool find_all_unbounded = false) {
    vector<T> init(n_, 0);
    return run_spfa_core(init, false, find_all_unbounded);
  }

  bool run_spfa_with_init(const vector<T> &init_dist, bool find_all_unbounded = false) {
    return run_spfa_core(init_dist, false, find_all_unbounded);
  }

  bool run_spfa_max(int start = 0, bool find_all_unbounded = false) {
    if (n_ == 0) return run_spfa_core({}, true, find_all_unbounded);
    assert(0 <= start && start < n_);
    vector<T> init(n_, NEG_INF);
    init[start] = 0;
    return run_spfa_core(init, true, find_all_unbounded);
  }

  // --- 結果取得 API ---
  bool has_negative_cycle() const { return !last_maximize_ && has_unbounded_; }
  bool has_positive_cycle() const { return last_maximize_ && has_unbounded_; }
  bool has_unbounded_cycle() const { return has_unbounded_; }

  bool is_reachable(int v) const {
    assert(0 <= v && v < n_);
    return !state_.empty() && state_[v] != UNREACHABLE;
  }

  bool is_unbounded(int v) const {
    assert(0 <= v && v < n_);
    return !state_.empty() && state_[v] == UNBOUNDED;
  }

  bool is_neg_inf(int v) const { return !last_maximize_ && is_unbounded(v); }
  bool is_pos_inf(int v) const { return last_maximize_ && is_unbounded(v); }

  bool has_finite_dist(int v) const {
    assert(0 <= v && v < n_);
    return !state_.empty() && state_[v] == FINITE;
  }

  T dist(int v) const {
    assert(0 <= v && v < n_);
    assert(!dist_.empty());
    return dist_[v];
  }

  T operator[](int v) const { return dist(v); }
  const vector<T> &dists() const { return dist_; }

  // 有限の最短/最長距離が存在する場合のみ値を返す (未到達・+-INF なら nullopt)
  optional<T> get_dist_optional(int v) const {
    if (!has_finite_dist(v)) return nullopt;
    return dist_[v];
  }

  // 負閉路/正閉路の影響を受ける (+-INF の) 全頂点リストを返す
  vector<int> get_unbounded_vertices() const {
    vector<int> res;
    for (int i = 0; i < n_; ++i) {
      if (!state_.empty() && state_[i] == UNBOUNDED) res.push_back(i);
    }
    return res;
  }

  vector<int> get_neg_inf_vertices() const { return get_unbounded_vertices(); }

  // --- 経路復元 ---
  // 頂点 target への最短/最長経路 [start, ..., target] を返す。
  // 未到達または +-INF の場合は空配列 {} を返す。
  vector<int> get_path(int target) const {
    if (!has_finite_dist(target)) return {};
    vector<int> path;
    int cur = target;
    int steps = 0;
    while (cur != -1 && steps <= n_) {
      path.push_back(cur);
      cur = parent_[cur];
      steps++;
    }
    if (cur != -1) return {};
    reverse(path.begin(), path.end());
    return path;
  }

  // 頂点 target への経路を構成する辺 ID の列を返す
  vector<int> get_path_edges(int target) const {
    if (!has_finite_dist(target)) return {};
    vector<int> path_edges;
    int cur = target;
    int steps = 0;
    while (cur != -1 && parent_[cur] != -1 && steps <= n_) {
      path_edges.push_back(parent_edge_[cur]);
      cur = parent_[cur];
      steps++;
    }
    if (steps > n_) return {};
    reverse(path_edges.begin(), path_edges.end());
    return path_edges;
  }

  // --- 負閉路 / 正閉路の単純閉路復元 ---
  // 直近の run / run_max / run_spfa で検出された単純閉路 [v_0, v_1, ..., v_k(=v_0)] を返す
  vector<int> get_cycle() const {
    int x = (last_cycle_node_ != -1) ? last_cycle_node_ : last_clamped_node_;
    if (x == -1) return {};
    for (int i = 0; i < n_; ++i) {
      x = parent_[x];
      if (x == -1) return {};
    }
    vector<int> cyc;
    int cur = x;
    do {
      cyc.push_back(cur);
      cur = parent_[cur];
      if (cur == -1) return {};
    } while (cur != x && (int)cyc.size() <= n_);
    if (cur != x) return {};
    cyc.push_back(x);
    reverse(cyc.begin(), cyc.end());
    return cyc;
  }

  // 直近で検出された単純閉路を構成する辺 ID 列 [e_0, ..., e_{k-1}] を返す
  vector<int> get_cycle_edges() const {
    int x = (last_cycle_node_ != -1) ? last_cycle_node_ : last_clamped_node_;
    if (x == -1) return {};
    for (int i = 0; i < n_; ++i) {
      x = parent_[x];
      if (x == -1) return {};
    }
    vector<int> edge_cyc;
    int cur = x;
    do {
      edge_cyc.push_back(parent_edge_[cur]);
      cur = parent_[cur];
      if (cur == -1) return {};
    } while (cur != x && (int)edge_cyc.size() <= n_);
    if (cur != x) return {};
    reverse(edge_cyc.begin(), edge_cyc.end());
    return edge_cyc;
  }

  // 始点 start から到達可能な負閉路を1つ見つけて返す (なければ空配列)
  vector<int> find_negative_cycle(int start = 0) {
    if (run(start)) return {};
    return get_cycle();
  }

  // グラフ全体から任意の負閉路を1つ見つけて返す (なければ空配列)
  vector<int> find_any_negative_cycle() {
    if (run_all_sources()) return {};
    return get_cycle();
  }

  // --- 辺数制約付き最短・最長経路 ---
  // 高々 k 本の辺を使って到達する最短距離 (負閉路があっても有限) O(k(V + E))
  vector<T> shortest_path_at_most_k_edges(int start, int k) const {
    return walk_k_edges_core({start}, k, false, false);
  }
  vector<T> shortest_path_at_most_k_edges(const vector<int> &starts, int k) const {
    return walk_k_edges_core(starts, k, false, false);
  }
  vector<T> longest_path_at_most_k_edges(int start, int k) const {
    return walk_k_edges_core({start}, k, false, true);
  }

  // ちょうど k 本の辺を使って到達する最短距離 (未到達は INF) O(k(V + E))
  vector<T> shortest_path_exact_k_edges(int start, int k) const {
    return walk_k_edges_core({start}, k, true, false);
  }
  vector<T> shortest_path_exact_k_edges(const vector<int> &starts, int k) const {
    return walk_k_edges_core(starts, k, true, false);
  }
  vector<T> longest_path_exact_k_edges(int start, int k) const {
    return walk_k_edges_core({start}, k, true, true);
  }

  // --- 最小平均重み閉路 / 最大平均重み閉路 (Karp's Algorithm) O(VE) ---
  MeanCycleResult min_mean_cycle(bool reconstruct_cycle = true) const {
    return mean_cycle_core(false, reconstruct_cycle);
  }

  MeanCycleResult max_mean_cycle(bool reconstruct_cycle = true) const {
    return mean_cycle_core(true, reconstruct_cycle);
  }

  // --- Johnson のポテンシャル & 全点対最短経路 (APSP) ---
  // すべての辺 (u, v, w) について w + h[u] - h[v] >= 0 となるポテンシャル h を計算
  // 負閉路が存在する場合は nullopt を返す
  optional<vector<T>> compute_potentials(bool use_spfa = false) {
    bool ok = use_spfa ? run_spfa_all_sources(false) : run_all_sources();
    if (!ok) return nullopt;
    return dist_;
  }

  // Johnson のアルゴリズムによる全点対最短経路 O(VE + VE log V)
  // 負閉路が存在する場合は nullopt を返す (未到達ペアは INF)
  optional<vector<vector<T>>> all_pairs_shortest_path(bool use_spfa = false) {
    auto h_opt = compute_potentials(use_spfa);
    if (!h_opt) return nullopt;
    const vector<T> &h = *h_opt;

    using D_T = conditional_t<is_integral_v<T> && sizeof(T) <= 8, __int128_t, T>;
    constexpr D_T D_INF = bf_internal::Limits<D_T>::max_val() / 2;

    vector<vector<T>> res(n_, vector<T>(n_, INF));
    using P = pair<D_T, int>;

    for (int s = 0; s < n_; ++s) {
      vector<D_T> d(n_, D_INF);
      vector<uint8_t> done(n_, 0);
      priority_queue<P, vector<P>, greater<P>> pq;
      d[s] = 0;
      pq.push({0, s});

      while (!pq.empty()) {
        auto [c, u] = pq.top();
        pq.pop();
        if (done[u]) continue;
        done[u] = 1;

        for (int eid : adj_[u]) {
          const auto &e = edges_[eid];
          int v = e.to;
          D_T rc = (D_T)e.cost + (D_T)h[u] - (D_T)h[v];
          if (rc < 0) rc = 0; // 浮動小数点誤差安全対策
          if (!done[v] && d[u] + rc < d[v]) {
            d[v] = d[u] + rc;
            pq.push({d[v], v});
          }
        }
      }

      for (int v = 0; v < n_; ++v) {
        if (done[v]) {
          D_T actual = d[v] - (D_T)h[s] + (D_T)h[v];
          if constexpr (is_integral_v<T> && sizeof(T) <= 8) {
            if (actual >= (D_T)INF) actual = (D_T)INF;
            else if (actual <= (D_T)NEG_INF) actual = (D_T)NEG_INF;
          }
          res[s][v] = (T)actual;
        }
      }
    }
    return res;
  }
};

// ============================================================================
// 隣接リストからの簡易呼び出し関数 (Dijkstra.hpp 互換スタイル)
// ============================================================================
template <typename T = long long>
inline BellmanFord<T> bellman_ford(const vector<vector<pair<int, T>>> &g,
                                   int start = 0) {
  BellmanFord<T> bf(g);
  bf.run(start);
  return bf;
}
```

</details>

---

#### DifferenceConstraints (差分制約系・牛ゲー)
$n$ 個の変数 $x_0, \dots, x_{n-1}$ に関する線形不等式制約（$x_u - x_v \le w$, $x_u - x_v \ge w$, 絶対範囲など）を最短経路問題に帰着して解く**牛ゲー専用ライブラリ**です。非負辺のみのときは自動的に Dijkstra で高速処理し、負辺を含むときは Bellman-Ford / SPFA に切り替わります。最小・最大の「値」だけでなく、**それを構成する変数配列 (`solution()`, `solve_min()`, `solve_max()`) や最短経路の生距離 (`dist()`, `dists()`)、根拠パス (`get_path()`)** までそのまま取得できます。
- **ファイル**: `mylib/DifferenceConstraints.hpp`
- **計算量**:
  - 非負辺のみ: 実行可能判定 $O(1)$、最小・最大・構成解取得 $O((V + E) \log V)$ (自動 Dijkstra)
  - 負辺あり: Bellman-Ford $O(VE)$ / SPFA 指定可

**主な機能:**
- 制約登録: `add_diff_leq/geq/lt/gt/eq`, `add_bound_leq/geq/eq`, `add_range`
- 実行可能判定・矛盾原因: `is_feasible(use_spfa = false)`, `get_contradiction_cycle()`
- 解配列の構成:
  - `solve(use_spfa = false)`: 制約を満たす任意の解 `x[0..n-1]` を構成
  - `solve_min(base = -1, use_spfa = false)`: 基準 $x_{base} = 0$（`-1` なら絶対境界基準 `x_zero = 0`）で各 $x_i$ を同時最小化する構成解 `x[0..n-1]` を返す（反転グラフ上の最短路 $-d_{rev}[i]$）
  - `solve_max(base = -1, use_spfa = false)`: 基準 $x_{base} = 0$（`-1` なら絶対境界基準 `x_zero = 0`）で各 $x_i$ を同時最大化する構成解 `x[0..n-1]` を返す（元グラフ上の最短路 $d[i]$）
- 2変数差の上下界＋構成解取得: `max_diff(u, v)`, `min_diff(u, v)` (`FINITE` / `INFEASIBLE` / `UNBOUNDED` と値に加え、構成解・距離配列も更新)
- 構成・生距離・根拠パスの参照: `solution()`, `dist(v)`, `dists()`, `is_reachable(v)`, `get_dist_optional(v)`, `get_path(target)`, `last_algorithm()`

**使用例:**
```cpp
#include "mylib/DifferenceConstraints.hpp"

DifferenceConstraints<long long> dc(n);
dc.add_diff_leq(1, 0, 5);  // x_1 - x_0 <= 5
dc.add_diff_geq(2, 1, 3);  // x_2 - x_1 >= 3
dc.add_bound_geq(0, 0);    // x_0 >= 0 (絶対値基準 base = -1 用)

// 1. 基準 (x_zero = 0) のもとで各変数を最小化する構成解を取得
if (auto x_min = dc.solve_min()) {
    // (*x_min)[i] が各変数の最小構成値
    // dc.dist(i) で反転グラフ上の生の最短距離 (d_rev[i] = -(*x_min)[i]) も参照可能
}

// 2. min(x_u - x_v) の値と、それを達成する構成解・最短路距離・決定パスを取得
auto res = dc.min_diff(2, 0);
if (res.status == DifferenceConstraints<long long>::FINITE) {
    long long min_val = res.value;
    auto x = dc.solution();   // x[2] - x[0] == min_val かつ全制約を満たす構成解
    auto d = dc.dists();      // 最短路計算 (Dijkstra / Bellman-Ford) が算出した生距離配列
    auto p = dc.get_path(0);  // 上界/下界を決定したパス (2 -> ... -> 0)
}
```

<details>
<summary><b>ソースコードを展開 (DifferenceConstraints.hpp)</b></summary>

```cpp
#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <optional>
#include <queue>
#include <type_traits>
#include <utility>
#include <vector>

using namespace std;

// ============================================================================
// 差分制約系ソルバー / 牛ゲー専用ライブラリ (DifferenceConstraints)
// ============================================================================
// n 個の変数 x_0, ..., x_{n-1} に関する線形不等式制約を最短経路問題に帰着して解きます:
//   - x_u - x_v <= w   <=>  辺 v -> u (重み w)
//   - x_u - x_v >= w   <=>  辺 u -> v (重み -w)
//   - x_u <= w, x_u >= w などの絶対値境界 (内部参照頂点 n を基準 x_zero = 0 として管理)
//
// 【特徴・構成方法と距離の取得】
// - 非負辺のみ (w >= 0) の場合は自動的に Dijkstra O((V+E) log V) で高速実行し、
//   負辺を含む場合は Bellman-Ford O(VE) または SPFA を使用します。
// - 最小・最大の「値」だけでなく、それを構成する解配列 solution() および
//   最短経路アルゴリズムが計算した生の距離配列 dist(v) / dists()、パス復元 get_path(v) を取得可能です。
//   1. solve()                 : 制約を満たす任意の解 x[0..n-1] を 1 つ構成
//   2. solve_max(base = -1)    : x_base = 0 基準で各 x_i を同時最大化 (元グラフ最短距離 d[i])
//   3. solve_min(base = -1)    : x_base = 0 基準で各 x_i を同時最小化 (反転グラフ最短距離 -d_rev[i])
//   4. max_diff(u, v) / min_diff(u, v) : 2変数差の上限・下限と達成解 solution() / dists() を計算
//
// 使用例:
//   DifferenceConstraints<long long> dc(n);
//   dc.add_diff_leq(1, 0, 5);  // x_1 - x_0 <= 5
//   dc.add_diff_geq(2, 1, 3);  // x_2 - x_1 >= 3
//   dc.add_bound_geq(0, 0);    // x_0 >= 0 (base = -1 の基準変数 x_zero = 0 に対する制約)
//   if (auto x = dc.solve_min()) {
//     // (*x)[i]: 最小を達成する構成解
//     // dc.dist(i): 反転グラフ上の生の最短距離 (= -(*x)[i])
//   }
// ============================================================================

namespace dc_internal {

template <typename T> struct Limits {
  static constexpr T max_val() {
    if constexpr (is_same_v<T, __int128_t>) {
      return (T)((((unsigned __int128)1) << 126) - 1 +
                 (((unsigned __int128)1) << 126));
    } else {
      return numeric_limits<T>::max();
    }
  }
  static constexpr T min_val() {
    if constexpr (is_same_v<T, __int128_t>) {
      return -max_val() - 1;
    } else {
      return numeric_limits<T>::lowest();
    }
  }
};

} // namespace dc_internal

template <typename T = long long> struct DifferenceConstraints {
  static constexpr T INF = dc_internal::Limits<T>::max_val() / 2;
  static constexpr T NEG_INF = dc_internal::Limits<T>::min_val() / 2;

  enum Status : uint8_t { FINITE = 0, INFEASIBLE = 1, UNBOUNDED = 2 };
  enum Algorithm : uint8_t {
    NONE = 0,
    DIJKSTRA = 1,
    BELLMAN_FORD = 2,
    SPFA = 3
  };

  struct BoundResult {
    Status status;
    T value = 0;
  };

  struct Edge {
    int from;
    int to;
    T cost;
  };

private:
  int n_; // 頂点 0..n-1 が変数、頂点 n が基準変数 x_zero (= 0)
  T eps_;
  bool has_negative_edge_ = false;
  vector<Edge> edges_;
  vector<vector<pair<int, int>>> adj_;     // adj_[u] = {{v, edge_id}, ...}
  vector<vector<pair<int, int>>> rev_adj_; // rev_adj_[v] = {{u, edge_id}, ...}

  // 直近の探索・構成結果 (サイズ n_ + 1、末尾 n_ が x_zero)
  vector<T> dist_;
  vector<uint8_t> reached_;
  vector<int> parent_;
  vector<T> solution_;
  Status last_status_ = FINITE;
  Algorithm last_algo_ = NONE;
  int last_source_ = -1;
  bool last_reversed_ = false;
  int last_cycle_node_ = -1;

  void add_edge_internal(int from, int to, T cost) {
    assert(0 <= from && from <= n_ && 0 <= to && to <= n_);
    if (cost < (T)0)
      has_negative_edge_ = true;
    int id = (int)edges_.size();
    edges_.push_back({from, to, cost});
    adj_[from].push_back({to, id});
    rev_adj_[to].push_back({from, id});
  }

  pair<T, bool> add_clamped(T d, T cost) const {
    if constexpr (is_integral_v<T> && sizeof(T) <= 8) {
      __int128 res = (__int128)d + (__int128)cost;
      if (res <= (__int128)NEG_INF)
        return {NEG_INF, true};
      if (res >= (__int128)INF)
        return {INF, true};
      return {(T)res, false};
    } else if constexpr (is_same_v<T, __int128_t>) {
      if (cost < 0 && d < NEG_INF - cost)
        return {NEG_INF, true};
      if (cost > 0 && d > INF - cost)
        return {INF, true};
      T res = d + cost;
      if (res <= NEG_INF)
        return {NEG_INF, true};
      if (res >= INF)
        return {INF, true};
      return {res, false};
    } else {
      T res = d + cost;
      if (res <= NEG_INF)
        return {NEG_INF, true};
      if (res >= INF)
        return {INF, true};
      return {res, false};
    }
  }

  bool is_better(T cand, T cur) const { return cand < cur - eps_; }

  // 全頂点 0..n_ から一斉開始する実行可能性判定 (ポテンシャル p も生成)
  bool run_all_sources_core(bool use_spfa, vector<T> &out_dist,
                            vector<uint8_t> &out_reached,
                            vector<int> &out_parent,
                            int &out_cycle_node, Algorithm &out_algo) const {
    int total = n_ + 1;
    out_dist.assign(total, (T)0);
    out_reached.assign(total, 1);
    out_parent.assign(total, -1);
    out_cycle_node = -1;

    if (!has_negative_edge_) {
      out_algo = DIJKSTRA;
      return true;
    }

    if (use_spfa) {
      out_algo = SPFA;
      queue<int> q;
      vector<uint8_t> in_q(total, 1);
      vector<int> path_len(total, 0);
      for (int i = 0; i < total; ++i)
        q.push(i);
      int rounds = 0;
      int rem = total;

      auto has_parent_cycle = [&](int v) -> pair<bool, int> {
        int cur = v;
        for (int step = 1; step <= total; ++step) {
          cur = out_parent[cur];
          if (cur == -1)
            return {false, step - 1};
        }
        return {true, total};
      };

      while (!q.empty()) {
        int u = q.front();
        q.pop();
        in_q[u] = 0;

        for (auto [v, eid] : adj_[u]) {
          auto [cand, clamped] = add_clamped(out_dist[u], edges_[eid].cost);
          if (clamped && cand <= NEG_INF) {
            out_dist[v] = NEG_INF;
            out_parent[v] = u;
            out_cycle_node = v;
            return false;
          }
          if (is_better(cand, out_dist[v])) {
            out_dist[v] = cand;
            out_parent[v] = u;
            path_len[v] = path_len[u] + 1;
            if (path_len[v] >= total) {
              auto [has_cyc, actual_len] = has_parent_cycle(v);
              if (has_cyc) {
                out_cycle_node = v;
                return false;
              }
              path_len[v] = actual_len;
            }
            if (!in_q[v]) {
              q.push(v);
              in_q[v] = 1;
            }
          }
        }
        if (--rem == 0) {
          rounds++;
          if (!q.empty()) {
            if (rounds >= total) {
              // フォールバックとして決定論的ベルマンフォードを実行
              break;
            }
            rem = (int)q.size();
          }
        }
      }
      if (q.empty())
        return true;
      // rounds >= total で抜けた場合は決定論的ベルマンフォードへフォールバック
      out_dist.assign(total, (T)0);
      out_parent.assign(total, -1);
    }

    out_algo = BELLMAN_FORD;
    for (int it = 0; it < total; ++it) {
      bool updated = false;
      for (const auto &e : edges_) {
        auto [cand, clamped] = add_clamped(out_dist[e.from], e.cost);
        if (clamped && cand <= NEG_INF) {
          out_dist[e.to] = NEG_INF;
          out_parent[e.to] = e.from;
          out_cycle_node = e.to;
          return false;
        }
        if (is_better(cand, out_dist[e.to])) {
          out_dist[e.to] = cand;
          out_parent[e.to] = e.from;
          updated = true;
          if (it == total - 1) {
            out_cycle_node = e.to;
            return false;
          }
        }
      }
      if (!updated)
        break;
    }
    return true;
  }

  // 単一始点 start から最短経路を実行 (元グラフまたは反転グラフ)
  // ※ 事前に負閉路がない (feasible) グラフ上で呼ぶこと
  void run_sssp(int start, bool reversed, bool use_spfa, vector<T> &out_dist,
                vector<uint8_t> &out_reached, vector<int> &out_parent,
                Algorithm &out_algo) const {
    int total = n_ + 1;
    out_dist.assign(total, INF);
    out_reached.assign(total, 0);
    out_parent.assign(total, -1);

    const auto &g = reversed ? rev_adj_ : adj_;
    out_dist[start] = 0;
    out_reached[start] = 1;

    if (!has_negative_edge_) {
      out_algo = DIJKSTRA;
      using P = pair<T, int>;
      priority_queue<P, vector<P>, greater<P>> pq;
      pq.push({(T)0, start});
      while (!pq.empty()) {
        auto [c, u] = pq.top();
        pq.pop();
        if (c > out_dist[u])
          continue;
        for (auto [v, eid] : g[u]) {
          auto [nc, _] = add_clamped(c, edges_[eid].cost);
          if (!out_reached[v] || is_better(nc, out_dist[v])) {
            out_reached[v] = 1;
            out_dist[v] = nc;
            out_parent[v] = u;
            pq.push({nc, v});
          }
        }
      }
      return;
    }

    if (use_spfa) {
      out_algo = SPFA;
      queue<int> q;
      vector<uint8_t> in_q(total, 0);
      q.push(start);
      in_q[start] = 1;
      int rounds = 0;
      int rem = 1;

      while (!q.empty()) {
        int u = q.front();
        q.pop();
        in_q[u] = 0;
        for (auto [v, eid] : g[u]) {
          auto [nc, _] = add_clamped(out_dist[u], edges_[eid].cost);
          if (!out_reached[v] || is_better(nc, out_dist[v])) {
            out_reached[v] = 1;
            out_dist[v] = nc;
            out_parent[v] = u;
            if (!in_q[v]) {
              q.push(v);
              in_q[v] = 1;
            }
          }
        }
        if (--rem == 0) {
          rounds++;
          if (!q.empty()) {
            if (rounds >= total)
              break;
            rem = (int)q.size();
          }
        }
      }
      if (q.empty())
        return;
      out_dist.assign(total, INF);
      out_reached.assign(total, 0);
      out_parent.assign(total, -1);
      out_dist[start] = 0;
      out_reached[start] = 1;
    }

    out_algo = BELLMAN_FORD;
    for (int it = 0; it < total; ++it) {
      bool updated = false;
      for (const auto &e : edges_) {
        int u = reversed ? e.to : e.from;
        int v = reversed ? e.from : e.to;
        if (!out_reached[u])
          continue;
        auto [nc, _] = add_clamped(out_dist[u], e.cost);
        if (!out_reached[v] || is_better(nc, out_dist[v])) {
          out_reached[v] = 1;
          out_dist[v] = nc;
          out_parent[v] = u;
          updated = true;
        }
      }
      if (!updated)
        break;
    }
  }

  // 到達可能部の最短路 d と全体ポテンシャル p を合成し、全変数が制約を満たす完全解を作る
  void build_completed_solution(const vector<T> &d,
                                const vector<uint8_t> &reached,
                                const vector<T> &p) {
    using W_T = conditional_t<is_integral_v<T> && sizeof(T) <= 8, __int128_t, T>;
    bool has_c = false;
    W_T shift_c = 0;
    for (int i = 0; i <= n_; ++i) {
      if (reached[i]) {
        W_T cand = (W_T)d[i] - (W_T)p[i];
        if (!has_c || cand > shift_c) {
          has_c = true;
          shift_c = cand;
        }
      }
    }
    vector<W_T> x_full(n_ + 1);
    for (int i = 0; i <= n_; ++i) {
      x_full[i] = reached[i] ? (W_T)d[i] : ((W_T)p[i] + shift_c);
    }
    W_T zero_off = x_full[n_];
    solution_.resize(n_);
    for (int i = 0; i < n_; ++i) {
      solution_[i] = (T)(x_full[i] - zero_off);
    }
  }

public:
  explicit DifferenceConstraints(int n = 0, T eps = 0)
      : n_(n), eps_(eps), adj_(n + 1), rev_adj_(n + 1) {
    assert(n >= 0);
  }

  int num_variables() const { return n_; }
  int num_constraints() const { return (int)edges_.size(); }
  bool has_negative_edge() const { return has_negative_edge_; }
  const vector<Edge> &edges() const { return edges_; }

  void clear(int new_n = -1) {
    if (new_n >= 0) {
      assert(new_n >= 0);
      n_ = new_n;
    }
    edges_.clear();
    adj_.assign(n_ + 1, {});
    rev_adj_.assign(n_ + 1, {});
    has_negative_edge_ = false;
    dist_.clear();
    reached_.clear();
    parent_.clear();
    solution_.clear();
    last_status_ = FINITE;
    last_algo_ = NONE;
    last_source_ = -1;
    last_reversed_ = false;
    last_cycle_node_ = -1;
  }

  // --- 制約の追加 ---
  // x_u - x_v <= w
  void add_diff_leq(int u, int v, T w) {
    assert(0 <= u && u < n_ && 0 <= v && v < n_);
    add_edge_internal(v, u, w);
  }

  // x_u - x_v >= w  <=>  x_v - x_u <= -w
  void add_diff_geq(int u, int v, T w) {
    assert(0 <= u && u < n_ && 0 <= v && v < n_);
    add_edge_internal(u, v, -w);
  }

  // x_u - x_v < w (整数型では x_u - x_v <= w - 1)
  void add_diff_lt(int u, int v, T w) {
    static_assert(is_integral_v<T>, "add_diff_lt requires integral type");
    add_diff_leq(u, v, w - 1);
  }

  // x_u - x_v > w (整数型では x_u - x_v >= w + 1)
  void add_diff_gt(int u, int v, T w) {
    static_assert(is_integral_v<T>, "add_diff_gt requires integral type");
    add_diff_geq(u, v, w + 1);
  }

  // x_u - x_v == w
  void add_diff_eq(int u, int v, T w) {
    add_diff_leq(u, v, w);
    add_diff_geq(u, v, w);
  }

  // x_u <= w  <=>  x_u - x_zero <= w
  void add_bound_leq(int u, T w) {
    assert(0 <= u && u < n_);
    add_edge_internal(n_, u, w);
  }

  // x_u >= w  <=>  x_zero - x_u <= -w
  void add_bound_geq(int u, T w) {
    assert(0 <= u && u < n_);
    add_edge_internal(u, n_, -w);
  }

  // x_u == w
  void add_bound_eq(int u, T w) {
    add_bound_leq(u, w);
    add_bound_geq(u, w);
  }

  // low <= x_u <= high
  void add_range(int u, T low, T high) {
    add_bound_geq(u, low);
    add_bound_leq(u, high);
  }

  // --- 実行可能性・任意解・最小化/最大化解構成 ---
  // 制約系に矛盾がないか判定 (非負辺のみなら O(1) で true)
  bool is_feasible(bool use_spfa = false) {
    int cyc_node = -1;
    bool ok = run_all_sources_core(use_spfa, dist_, reached_, parent_, cyc_node,
                                   last_algo_);
    last_source_ = -1;
    last_reversed_ = false;
    last_cycle_node_ = cyc_node;
    if (!ok) {
      last_status_ = INFEASIBLE;
      solution_.clear();
      return false;
    }
    last_status_ = FINITE;
    T zero_val = dist_[n_];
    solution_.resize(n_);
    for (int i = 0; i < n_; ++i) {
      solution_[i] = dist_[i] - zero_val;
    }
    return true;
  }

  // すべての制約を満たす実行可能解 x[0..n-1] を 1 つ構成して返す (矛盾時は nullopt)
  optional<vector<T>> solve(bool use_spfa = false) {
    if (!is_feasible(use_spfa))
      return nullopt;
    return solution_;
  }

  // 基準頂点 base (x_base = 0; base == -1 のときは絶対値基準 x_zero = 0) のもとで
  // すべての変数 x[0..n-1] を同時最大化する解を構成して返す。
  // 矛盾または上界なし (未到達) の変数が存在する場合は nullopt を返すが、
  // 到達可能頂点の最短距離はそのまま dist(i) / dists() / is_reachable(i) で参照可能。
  optional<vector<T>> solve_max(int base = -1, bool use_spfa = false) {
    assert(-1 <= base && base < n_);
    int s = (base == -1) ? n_ : base;

    vector<T> p;
    vector<uint8_t> p_reach;
    vector<int> p_par;
    int cyc_node = -1;
    Algorithm feas_algo = NONE;
    if (!run_all_sources_core(use_spfa, p, p_reach, p_par, cyc_node,
                              feas_algo)) {
      dist_ = std::move(p);
      reached_ = std::move(p_reach);
      parent_ = std::move(p_par);
      last_algo_ = feas_algo;
      last_cycle_node_ = cyc_node;
      last_source_ = -1;
      last_reversed_ = false;
      last_status_ = INFEASIBLE;
      solution_.clear();
      return nullopt;
    }

    run_sssp(s, false, use_spfa, dist_, reached_, parent_, last_algo_);
    last_source_ = s;
    last_reversed_ = false;
    last_cycle_node_ = -1;

    for (int i = 0; i < n_; ++i) {
      if (!reached_[i]) {
        last_status_ = UNBOUNDED;
        solution_.clear();
        return nullopt;
      }
    }

    last_status_ = FINITE;
    solution_.resize(n_);
    for (int i = 0; i < n_; ++i) {
      solution_[i] = dist_[i];
    }
    return solution_;
  }

  // 基準頂点 base (x_base = 0; base == -1 のときは絶対値基準 x_zero = 0) のもとで
  // すべての変数 x[0..n-1] を同時最小化 (反転グラフで最短路を解き x[i] = -dist[i]) する解を返す。
  // 矛盾または下界なし (反転グラフで未到達) の変数が存在する場合は nullopt を返すが、
  // 到達可能頂点の反転グラフ上最短距離は dist(i) / dists() / is_reachable(i) で参照可能。
  optional<vector<T>> solve_min(int base = -1, bool use_spfa = false) {
    assert(-1 <= base && base < n_);
    int s = (base == -1) ? n_ : base;

    vector<T> p;
    vector<uint8_t> p_reach;
    vector<int> p_par;
    int cyc_node = -1;
    Algorithm feas_algo = NONE;
    if (!run_all_sources_core(use_spfa, p, p_reach, p_par, cyc_node,
                              feas_algo)) {
      dist_ = std::move(p);
      reached_ = std::move(p_reach);
      parent_ = std::move(p_par);
      last_algo_ = feas_algo;
      last_cycle_node_ = cyc_node;
      last_source_ = -1;
      last_reversed_ = false;
      last_status_ = INFEASIBLE;
      solution_.clear();
      return nullopt;
    }

    run_sssp(s, true, use_spfa, dist_, reached_, parent_, last_algo_);
    last_source_ = s;
    last_reversed_ = true;
    last_cycle_node_ = -1;

    for (int i = 0; i < n_; ++i) {
      if (!reached_[i]) {
        last_status_ = UNBOUNDED;
        solution_.clear();
        return nullopt;
      }
    }

    last_status_ = FINITE;
    solution_.resize(n_);
    for (int i = 0; i < n_; ++i) {
      solution_[i] = -dist_[i];
    }
    return solution_;
  }

  // 矛盾の原因となっている負閉路を返す (なければ空配列、頂点 n は基準変数 x_zero)
  vector<int> get_contradiction_cycle() {
    if (is_feasible())
      return {};
    int total = n_ + 1;
    int x = last_cycle_node_;
    if (x == -1)
      return {};
    for (int i = 0; i < total; ++i) {
      x = parent_[x];
      if (x == -1)
        return {};
    }
    vector<int> cyc;
    int cur = x;
    do {
      cyc.push_back(cur);
      cur = parent_[cur];
      if (cur == -1)
        return {};
    } while (cur != x && (int)cyc.size() <= total);
    if (cur != x)
      return {};
    cyc.push_back(x);
    reverse(cyc.begin(), cyc.end());
    return cyc;
  }

  // 制約のもとでの (x_u - x_v) の最大値を求める (POJ 3169 Layout など)
  // 同時に solution() でその最大値を達成する完全解 x[0..n-1]、
  // dists() で最短経路計算の生距離 (基準 v からの距離) を取得可能になる。
  BoundResult max_diff(int u, int v, bool use_spfa = false) {
    assert(0 <= u && u < n_ && 0 <= v && v < n_);
    vector<T> p;
    vector<uint8_t> p_reach;
    vector<int> p_par;
    int cyc_node = -1;
    Algorithm feas_algo = NONE;
    if (!run_all_sources_core(use_spfa, p, p_reach, p_par, cyc_node,
                              feas_algo)) {
      dist_ = std::move(p);
      reached_ = std::move(p_reach);
      parent_ = std::move(p_par);
      last_algo_ = feas_algo;
      last_cycle_node_ = cyc_node;
      last_source_ = -1;
      last_reversed_ = false;
      last_status_ = INFEASIBLE;
      solution_.clear();
      return {INFEASIBLE, 0};
    }

    run_sssp(v, false, use_spfa, dist_, reached_, parent_, last_algo_);
    last_source_ = v;
    last_reversed_ = false;
    last_cycle_node_ = -1;

    if (!reached_[u]) {
      last_status_ = UNBOUNDED;
      solution_.clear();
      return {UNBOUNDED, 0};
    }

    build_completed_solution(dist_, reached_, p);
    last_status_ = FINITE;
    return {FINITE, dist_[u]};
  }

  // 制約のもとでの (x_u - x_v) の最小値を求める: min(x_u - x_v) = -max(x_v - x_u)
  // 同時に solution() でその最小値を達成する完全解 x[0..n-1]、
  // dists() で最短経路計算の生距離 (基準 u からの距離) を取得可能になる。
  BoundResult min_diff(int u, int v, bool use_spfa = false) {
    BoundResult res = max_diff(v, u, use_spfa);
    if (res.status == FINITE) {
      res.value = -res.value;
    }
    return res;
  }

  // --- 直近に実行した解・距離・構成パスの参照 ---
  Status last_status() const { return last_status_; }
  Algorithm last_algorithm() const { return last_algo_; }

  // 直近の solve / solve_min / solve_max / max_diff / min_diff で構成した変数配列 x[0..n-1]
  const vector<T> &solution() const { return solution_; }

  // 直近の最短経路計算における頂点 v (0 <= v <= n, n は x_zero) までの生距離 (未到達は INF)
  T dist(int v) const {
    assert(0 <= v && v <= n_);
    assert(!dist_.empty());
    return dist_[v];
  }

  const vector<T> &dists() const { return dist_; }

  bool is_reachable(int v) const {
    assert(0 <= v && v <= n_);
    return !reached_.empty() && reached_[v] != 0;
  }

  optional<T> get_dist_optional(int v) const {
    if (!is_reachable(v))
      return nullopt;
    return dist_[v];
  }

  // 直近の最短経路計算において target までの距離 (制約の上界/下界) を決定したパス列を復元
  vector<int> get_path(int target) const {
    if (!is_reachable(target))
      return {};
    int total = n_ + 1;
    vector<int> path;
    int cur = target;
    int steps = 0;
    while (cur != -1 && steps <= total) {
      path.push_back(cur);
      cur = parent_[cur];
      steps++;
    }
    if (cur != -1)
      return {};
    reverse(path.begin(), path.end());
    return path;
  }
};
```

</details>

---

#### TopologicalSort (トポロジカルソート)
Kahn のアルゴリズム（入次数を用いたキュー処理）による有向グラフのトポロジカルソートです。閉路が存在する場合は空の配列を返します。
- **ファイル**: `mylib/TopologicalSort.hpp`
- **計算量**: $O(V + E)$

```cpp
#include "mylib/TopologicalSort.hpp"

vector<vector<int>> g(n);
g[from].push_back(to);

vector<int> topo = topological_sort(g);
if (topo.empty()) {
    cout << "グラフに閉路が存在します (DAG ではありません)" << endl;
} else {
    // topo にソート済み頂点順序が格納される
}
```

<details>
<summary><b>ソースコードを展開 (TopologicalSort.hpp)</b></summary>

```cpp
#pragma once
#include <bits/stdc++.h>

using namespace std;

// Kahnのアルゴリズムによるトポロジカルソート
// g: 有向グラフの隣接リスト
// 戻り値: トポロジカル順序の頂点列 (閉路が存在しDAGでない場合は空の配列を返す)
vector<int> topological_sort(const vector<vector<int>> &g) {
  int n = g.size();
  vector<int> in_degree(n, 0);
  for (int i = 0; i < n; i++) {
    for (int v : g[i])
      in_degree[v]++;
  }

  queue<int> q;
  for (int i = 0; i < n; i++) {
    if (in_degree[i] == 0)
      q.push(i);
  }

  vector<int> res;
  res.reserve(n);
  while (!q.empty()) {
    int u = q.front();
    q.pop();
    res.push_back(u);
    for (int v : g[u]) {
      in_degree[v]--;
      if (in_degree[v] == 0)
        q.push(v);
    }
  }

  // 閉路が含まれている（DAGでない）場合は空の配列を返す
  if ((int)res.size() != n)
    return {};
  return res;
}
```

</details>

---

#### Rerooting (全方位木DP)
任意の可換モノイド・作用に対する全方位木DP（Rerooting DP）を $O(N)$ で行います。
- **ファイル**: `mylib/Rerooting.hpp`
- **計算量**: 頂点数 $N$ に対して $O(N)$ 回の `merge` と `apply`

```cpp
#include "mylib/Rerooting.hpp"

using Cost = long long;
using Data = long long;

Data merge(Data a, Data b) { return max(a, b); }
Data e() { return 0; }
Data leaf() { return 0; }
Data apply(Data d, int from, int to, Cost c) { return d + c; }

Rerooting<Cost, Data, merge, e, leaf, apply> tree(n);
tree.add_bi_edge(u, v, cost);
vector<Data> ans = tree.run(); // ans[i] に頂点 i を根としたときの木全体の答え
```

<details>
<summary><b>ソースコードを展開 (Rerooting.hpp)</b></summary>

```cpp
#pragma once
#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

using namespace std;

// 辺の定義
template <typename Cost = long long> struct Edge {
  int src, to;
  Cost cost;
  Edge(int s, int t, Cost c = 1) : src(s), to(t), cost(c) {}
  operator int() const { return to; }
};

// グラフクラス
template <typename Cost = long long> struct Graph : vector<vector<Edge<Cost>>> {
  Graph(int n = 0) : vector<vector<Edge<Cost>>>(n) {}

  // 有向辺の追加 (片方向)
  void add_edge(int s, int t, Cost c = 1) {
    (*this)[s].emplace_back(s, t, c);
  }

  // 無向辺の追加 (両方向)
  void add_undirected_edge(int s, int t, Cost c = 1) {
    (*this)[s].emplace_back(s, t, c);
    (*this)[t].emplace_back(t, s, c);
  }
};

// =========================================================================
// 1. 全方位木DP (6.cpp 互換スタイル)
// =========================================================================
// Cost: 辺の重みの型 (通常 long long や int)
// Data: DPで保持する値の型
// merge: 2つの部分木の結果をマージする関数 (Data, Data) -> Data
// e: マージの単位元を返す関数 () -> Data
// leaf: 葉ノードの初期値を返す関数 () -> Data
// apply: 子部分木の値 memo[d] に辺 (d -> c, cost) を適用して親 c に渡す値を返す関数
//        (Data val, int from, int to, Cost cost) -> Data
template <typename Cost, typename Data,
          Data (*merge)(Data, Data),
          Data (*e)(),
          Data (*leaf)(),
          Data (*apply)(Data, int, int, Cost)>
struct Rerooting : Graph<Cost> {
  vector<Data> dp;   // 各頂点を根としたときの木全体の答え
  vector<Data> memo; // dfs1 での部分木の答え

  Rerooting(int n = 0) : Graph<Cost>(n) {}

  // 全方位木DPを実行し、各頂点を根としたときの答えの配列を返す
  vector<Data> run(int root = 0) {
    int n = this->size();
    if (n == 0)
      return {};
    if (n == 1) {
      dp.assign(1, leaf());
      return dp;
    }
    memo.assign(n, e());
    dp.assign(n, e());
    dfs1(root, -1);
    dfs2(root, -1, e());
    return dp;
  }

  // 互換用エイリアス
  vector<Data> solve(int root = 0) { return run(root); }

private:
  void dfs1(int c, int p) {
    bool upd = false;
    for (Edge<Cost> &d : (*this)[c]) {
      if (d == p)
        continue;
      dfs1(d, c);
      upd = true;
      memo[c] = merge(memo[c], apply(memo[d], d, c, d.cost));
    }
    if (!upd)
      memo[c] = leaf();
  }

  void dfs2(int c, int p, const Data &val) {
    vector<Data> ds{val};
    for (Edge<Cost> &d : (*this)[c]) {
      if (d == p)
        continue;
      ds.push_back(apply(memo[d], d, c, d.cost));
    }
    int n = ds.size(), idx = 1;
    vector<Data> head(n + 1, e()), tail(n + 1, e());
    for (int i = 0; i++ < n;)
      head[i] = merge(head[i - 1], ds[i - 1]);
    for (int i = n; i-- > 0;)
      tail[i] = merge(tail[i + 1], ds[i]);
    dp[c] = head[n];
    for (Edge<Cost> &d : (*this)[c]) {
      if (d == p)
        continue;
      Data sub = merge(head[idx], tail[idx + 1]);
      dfs2(d, c, apply(sub, c, d, d.cost));
      idx++;
    }
  }
};

// =========================================================================
// 2. 汎用全方位木DP (頂点作用 add_node 対応版)
// =========================================================================
// 頂点属性（頂点重み、頂点自身を1つカウントするなど）がある問題でも
// 葉や根を特別扱いすることなく自然かつ正確に解くことができるモデルです。
//
// merge: (Data, Data) -> Data (子同士のマージ)
// e: () -> Data (マージの単位元)
// apply_edge: (Data, int from, int to, Cost cost) -> Data (辺の伝搬)
// add_node: (Data, int v) -> Data (頂点 v の値を反映する。葉は add_node(e(), v) になる)
namespace rerooting_internal {
  template <typename Data>
  inline Data default_add_node(Data d, int) { return d; }
}

template <typename Cost, typename Data,
          Data (*merge)(Data, Data),
          Data (*e)(),
          Data (*apply_edge)(Data, int, int, Cost),
          Data (*add_node)(Data, int) = rerooting_internal::default_add_node<Data>>
struct RerootingTree : Graph<Cost> {
  vector<Data> dp;     // 各頂点を根としたときの木全体の答え
  vector<Data> sub_dp; // dfs1 における部分木の答え

  RerootingTree(int n = 0) : Graph<Cost>(n) {}

  vector<Data> run(int root = 0) {
    int n = this->size();
    if (n == 0) return {};
    if (n == 1) {
      dp.assign(1, add_node(e(), 0));
      return dp;
    }
    dp.assign(n, e());
    sub_dp.assign(n, e());
    dfs1(root, -1);
    dfs2(root, -1, e());
    return dp;
  }

  vector<Data> solve(int root = 0) { return run(root); }

private:
  void dfs1(int c, int p) {
    Data res = e();
    for (Edge<Cost> &d : (*this)[c]) {
      if (d == p) continue;
      dfs1(d, c);
      res = merge(res, apply_edge(sub_dp[d], d, c, d.cost));
    }
    sub_dp[c] = add_node(res, c);
  }

  void dfs2(int c, int p, const Data &val_from_parent) {
    int deg = (*this)[c].size();
    vector<Data> ds;
    ds.reserve(deg);

    for (Edge<Cost> &d : (*this)[c]) {
      if (d == p) {
        ds.push_back(val_from_parent);
      } else {
        ds.push_back(apply_edge(sub_dp[d], d, c, d.cost));
      }
    }

    int sz = ds.size();
    vector<Data> head(sz + 1, e()), tail(sz + 1, e());
    for (int i = 0; i < sz; i++) {
      head[i + 1] = merge(head[i], ds[i]);
    }
    for (int i = sz - 1; i >= 0; i--) {
      tail[i] = merge(ds[i], tail[i + 1]);
    }

    dp[c] = add_node(head[sz], c);

    for (int i = 0; i < sz; i++) {
      Edge<Cost> &d = (*this)[c][i];
      if (d == p) continue;
      Data without_d = merge(head[i], tail[i + 1]);
      Data to_child = apply_edge(add_node(without_d, c), c, d, d.cost);
      dfs2(d, c, to_child);
    }
  }
};
```

</details>

#### EulerTour (オイラーツアー・LCA)
木構造を平坦化し、部分木クエリおよび根からのパス和クエリを区間クエリに変換する構造体です。サイズ $N$ の部分木半開区間 `[in[u], out[u])` に加え、行きがけ・帰りがけ両方で時刻を進めるサイズ $2N$ 用配列 `in2, out2`（`path_indices(u)`）を搭載し、1点更新＋パス和取得にも対応します。また内蔵の Sparse Table により LCA や頂点間距離を $O(1)$ で取得可能です。
- **ファイル**: `mylib/EulerTour.hpp`
- **計算量**: 構築 $O(N \log N)$、部分木範囲・パス寄与インデックス $O(1)$、LCA・距離取得 $O(1)$、祖先判定 $O(1)$

```cpp
#include "mylib/EulerTour.hpp"

int n = 5;
EulerTour et(n);
et.add_edge(0, 1);
et.add_edge(0, 2);
et.add_edge(1, 3);
et.add_edge(1, 4);

et.build(0); // 根を 0 として構築

// 1. 部分木クエリ (サイズ n)
auto [l, r] = et.subtree_range(1); // 半開区間 [in[u], out[u])
int sz = et.subtree_size(1);       // 3

// 2. 根からのパス和クエリ (1点更新 + パス和取得, BIT サイズ 2*n)
// atcoder::fenwick_tree<long long> bit(2 * n);
auto [in_i, out_i] = et.path_indices(u);          // {in2[u], out2[u]}
bit.add(in_i, val[u]); bit.add(out_i, -val[u]);   // 寄与の追加/更新
long long root_path = bit.sum(0, et.in2[v] + 1);  // 根から v までの頂点重み和

// 3. LCA・距離・祖先判定
int anc = et.lca(3, 4);         // 1
int d = et.dist(3, 2);          // 3
bool ok = et.is_ancestor(0, 3); // true
```

<details>
<summary><b>ソースコードを展開 (EulerTour.hpp)</b></summary>

```cpp
#pragma once
#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>

using namespace std;

// ============================================================================
// 木のオイラーツアー (Euler Tour)
// ============================================================================
// ・木構造を DFS で巡回し、訪問時刻の配列に平坦化する。
// ・部分木 u の頂点は訪問時刻の半開区間 [in[u], out[u]) に一対一対応する (サイズ n)。
// ・行きがけと帰りがけの両方で進める時刻 in2, out2 (範囲 [0, 2*n)) も同時に記録する。
//   - 部分木クエリ: subtree_range(u) = {in[u], out[u]} (サイズ n)
//   - 根からのパス和クエリ: path_indices(u) = {in2[u], out2[u]} (サイズ 2*n の BIT / セグ木用)
// ・BIT やセグ木と組み合わせることで、部分木加算/和・1点更新+パス和取得が O(log N) で可能。
// ・内蔵の Sparse Table により、LCA (最小共通祖先) や頂点間距離を O(1) で取得可能。
//
// 使用例:
//   EulerTour et(n);
//   et.add_edge(u, v);
//   et.build(root); // デフォルト root = 0
//
//   // 1. 部分木クエリ (サイズ n)
//   auto [l, r] = et.subtree_range(u); // 部分木 u の半開区間 [in[u], out[u])
//
//   // 2. 根からのパス和クエリ (1点更新 + パス和取得, BIT サイズ 2*n)
//   // atcoder::fenwick_tree<long long> bit(2 * n);
//   auto [in_i, out_i] = et.path_indices(u);          // {in2[u], out2[u]}
//   bit.add(in_i, val[u]); bit.add(out_i, -val[u]);   // 頂点 u に +val[u] を寄与させる (更新も +delta, -delta)
//   long long path_sum = bit.sum(0, et.in2[v] + 1);   // 根から頂点 v までのパス上の総和
//
//   // 3. LCA・距離 (O(1))
//   int a = et.lca(u, v);              // LCA (最小共通祖先)
//   int d = et.dist(u, v);             // 2頂点間の最短距離 (辺数)
// ============================================================================

struct EulerTour {
  int n;
  vector<vector<int>> g;
  vector<int> in, out;     // 部分木 u に対応する区間 [in[u], out[u]) (サイズ n)
  vector<int> tour;        // 訪問時刻順の頂点列 (サイズ n)
  vector<int> in2, out2;   // 行きがけ・帰りがけ両方で +1 する時刻 (値の範囲 [0, 2*n))
  vector<int> depth;       // 各頂点の深さ (根は 0)
  vector<int> parent;      // 親頂点 (根は -1)

  // LCA 用データ (Sparse Table on Euler Tour of size 2*N-1)
  vector<int> node_visit;  // 頂点訪問履歴 (サイズ 2*n - 1)
  vector<int> first_visit; // 各頂点が node_visit に最初に現れるインデックス
  vector<vector<int>> st;  // Sparse Table (深さが最小となる node_visit のインデックスを保持)

  EulerTour(int n = 0)
      : n(n), g(n), in(n), out(n), tour(n), in2(n), out2(n), depth(n, 0),
        parent(n, -1), first_visit(n, 0) {}

  // 無向辺を追加 (0-indexed)
  void add_edge(int u, int v) {
    g[u].push_back(v);
    g[v].push_back(u);
  }

  // 根を指定してオイラーツアーおよび LCA 構造を構築 (デフォルト root = 0)
  void build(int root = 0) {
    if (n == 0)
      return;
    assert(0 <= root && root < n);
    int timer = 0, timer2 = 0;
    in.assign(n, 0);
    out.assign(n, 0);
    tour.assign(n, 0);
    in2.assign(n, 0);
    out2.assign(n, 0);
    depth.assign(n, 0);
    parent.assign(n, -1);
    node_visit.clear();
    node_visit.reserve(2 * n);
    dfs(root, -1, 0, timer, timer2);
    build_lca();
  }

  // 部分木 u に対応する半開区間 [l, r) を取得
  pair<int, int> subtree_range(int u) const {
    return {in[u], out[u]};
  }

  // 頂点 u のパス寄与更新用インデックス {in2[u], out2[u]} (値の範囲 [0, 2*N)) を取得
  pair<int, int> path_indices(int u) const {
    return {in2[u], out2[u]};
  }

  // 部分木 u のサイズを取得
  int subtree_size(int u) const {
    return out[u] - in[u];
  }

  // u が v の祖先 (u == v 含む) かどうか判定
  bool is_ancestor(int u, int v) const {
    return in[u] <= in[v] && out[v] <= out[u];
  }

  // u と v の最小共通祖先 (LCA) を O(1) で取得
  int lca(int u, int v) const {
    int l = first_visit[u], r = first_visit[v];
    if (l > r)
      swap(l, r);
    int d = r - l + 1;
    int k = 31 - __builtin_clz(d);
    int idx1 = st[k][l];
    int idx2 = st[k][r - (1 << k) + 1];
    return depth[node_visit[idx1]] < depth[node_visit[idx2]] ? node_visit[idx1]
                                                             : node_visit[idx2];
  }

  // 頂点 u と v の最短距離 (辺数) を O(1) で取得
  int dist(int u, int v) const {
    return depth[u] + depth[v] - 2 * depth[lca(u, v)];
  }

private:
  void dfs(int u, int p, int d, int &timer, int &timer2) {
    parent[u] = p;
    depth[u] = d;
    in[u] = timer;
    tour[timer] = u;
    timer++;

    in2[u] = timer2;
    timer2++;

    first_visit[u] = node_visit.size();
    node_visit.push_back(u);

    for (int v : g[u]) {
      if (v == p)
        continue;
      dfs(v, u, d + 1, timer, timer2);
      node_visit.push_back(u);
    }
    out[u] = timer;
    out2[u] = timer2;
    timer2++;
  }

  void build_lca() {
    int m = node_visit.size();
    if (m == 0)
      return;
    int log_m = 32 - __builtin_clz(m);
    st.assign(log_m, vector<int>(m));
    for (int i = 0; i < m; i++)
      st[0][i] = i;
    for (int k = 1; k < log_m; k++) {
      int span = 1 << (k - 1);
      for (int i = 0; i + (1 << k) <= m; i++) {
        int idx1 = st[k - 1][i];
        int idx2 = st[k - 1][i + span];
        st[k][i] = (depth[node_visit[idx1]] < depth[node_visit[idx2]]) ? idx1
                                                                       : idx2;
      }
    }
  }
};
```

</details>

#### LowestCommonAncestor (LCA・木上の重み付き最短距離・パスJump)
ダブリング（Binary Lifting）により、木の2頂点間の最小共通祖先（LCA）や最短距離（重み付き対応）、$k$ 個親の取得、パス上の判定・探索を高速に行う構造体です。
- **ファイル**: `mylib/LowestCommonAncestor.hpp`（エイリアス: `mylib/LCA.hpp`）
- **計算量**: 構築 $O(N \log N)$、クエリ $O(\log N)$（LCA・距離・jump・パス判定など）

```cpp
#include "mylib/LowestCommonAncestor.hpp" // または "mylib/LCA.hpp"

int n = 5;
LowestCommonAncestor<long long> lca(n); // using LCA = LowestCommonAncestor<long long>; も利用可能

// 辺の追加 (u, v, cost = 1)
lca.add_edge(0, 1, 2);
lca.add_edge(0, 2, 10);
lca.add_edge(1, 3, 4);
lca.add_edge(1, 4, 5);

lca.build(0); // 根を 0 として構築

// LCA (最小共通祖先)
int a = lca.lca(3, 4); // 1

// 2頂点間の重み付き最短距離
long long d = lca.dist(3, 4); // 4 + 5 = 9
long long d2 = lca.dist(3, 2); // 4 + 2 + 10 = 16

// 2頂点間の辺数 (重みなし距離)
int edges = lca.dist_edges(3, 4); // 2

// 根方向に k 個登った頂点 (存在しなければ -1)
int p = lca.jump(3, 1); // 1 (親)
int root = lca.jump(3, 2); // 0 (根)

// パス u-v 上で u から k ステップ進んだ頂点
int mid = lca.jump_on_path(3, 4, 1); // 1

// 頂点 x が パス u-v 上にあるか判定
bool on_path = lca.is_on_path(3, 4, 1); // true
```

<details>
<summary><b>ソースコードを展開 (LowestCommonAncestor.hpp)</b></summary>

```cpp
#pragma once
#include <bits/stdc++.h>

using namespace std;

template <typename T = long long>
struct LowestCommonAncestor {
  struct Edge {
    int to;
    T cost;
  };

  int n;
  int log_n;
  vector<vector<Edge>> g;
  vector<vector<int>> parent;
  vector<int> depth;
  vector<T> dist_from_root;

  LowestCommonAncestor(int n = 0) : n(n), log_n(1) {
    while ((1 << log_n) <= max(1, n)) log_n++;
    g.resize(n);
  }

  void add_edge(int u, int v, T cost = 1) {
    assert(0 <= u && u < n);
    assert(0 <= v && v < n);
    g[u].push_back({v, cost});
    g[v].push_back({u, cost});
  }

  void build(int root = 0) {
    assert(0 <= root && root < n);
    parent.assign(log_n, vector<int>(n, -1));
    depth.assign(n, 0);
    dist_from_root.assign(n, 0);

    auto dfs = [&](auto self, int u, int p, int d, T c) -> void {
      parent[0][u] = p;
      depth[u] = d;
      dist_from_root[u] = c;
      for (const auto &e : g[u]) {
        if (e.to == p) continue;
        self(self, e.to, u, d + 1, c + e.cost);
      }
    };
    dfs(dfs, root, -1, 0, 0);

    for (int k = 0; k + 1 < log_n; k++) {
      for (int v = 0; v < n; v++) {
        if (parent[k][v] < 0) {
          parent[k + 1][v] = -1;
        } else {
          parent[k + 1][v] = parent[k][parent[k][v]];
        }
      }
    }
  }

  int lca(int u, int v) const {
    assert(0 <= u && u < n && 0 <= v && v < n);
    if (depth[u] > depth[v]) swap(u, v);
    for (int k = 0; k < log_n; k++) {
      if ((depth[v] - depth[u]) >> k & 1) {
        v = parent[k][v];
      }
    }
    if (u == v) return u;
    for (int k = log_n - 1; k >= 0; k--) {
      if (parent[k][u] != parent[k][v]) {
        u = parent[k][u];
        v = parent[k][v];
      }
    }
    return parent[0][u];
  }

  T dist(int u, int v) const {
    int a = lca(u, v);
    return dist_from_root[u] + dist_from_root[v] - 2 * dist_from_root[a];
  }

  int dist_edges(int u, int v) const {
    int a = lca(u, v);
    return depth[u] + depth[v] - 2 * depth[a];
  }

  int jump(int u, int k) const {
    assert(0 <= u && u < n);
    if (k < 0 || k > depth[u]) return -1;
    for (int i = 0; i < log_n; i++) {
      if (k >> i & 1) {
        u = parent[i][u];
        if (u < 0) return -1;
      }
    }
    return u;
  }

  int kth_ancestor(int u, int k) const { return jump(u, k); }

  bool is_on_path(int u, int v, int x) const {
    assert(0 <= x && x < n);
    return dist_edges(u, x) + dist_edges(x, v) == dist_edges(u, v);
  }

  int jump_on_path(int u, int v, int k) const {
    int a = lca(u, v);
    int d1 = depth[u] - depth[a];
    int d2 = depth[v] - depth[a];
    if (k < 0 || k > d1 + d2) return -1;
    if (k <= d1) {
      return jump(u, k);
    } else {
      return jump(v, d1 + d2 - k);
    }
  }
};

using LCA = LowestCommonAncestor<long long>;
```

</details>

---

#### TreeDiameter (木の直径・パス復元・中心・最遠点距離)
2 回の探索により木の直径（最遠点対間距離）、直径の両端点 $u, v$、直径パス頂点列、木の中心（1〜2 頂点）、および任意頂点からの最遠点距離 `eccentricity(x)` を $O(N)$ で求めます。負重みを含む木の最長単純パスに対応する `build_allow_negative()` も備えています。
- **ファイル**: `mylib/TreeDiameter.hpp`
- **計算量**: $O(N)$

```cpp
#include "mylib/TreeDiameter.hpp"

TreeDiameter<long long> td(n);
td.add_edge(u, v, cost);
td.build();

long long d = td.diameter;
auto centers = td.get_centers();     // 直径パスの中央頂点 (1〜2個)
long long far = td.eccentricity(x);  // 頂点 x から最遠頂点までの距離
// td.path に u -> ... -> v の頂点列が格納される
```

<details>
<summary><b>ソースコードを展開 (TreeDiameter.hpp)</b></summary>

```cpp
#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <queue>
#include <tuple>
#include <utility>
#include <vector>

using namespace std;

// ============================================================================
// 木の直径 (Tree Diameter - 任意非負重み対応・パス復元・中心・最遠点距離)
// ============================================================================
// ・2 回の BFS で木の最遠点対 (直径) を O(N) で求める。
// ・辺の重みが非負の整数/実数 (省略時は重み 1) に対応。
// ・直径の長さ、両端点 u, v、直径パス path (u -> ... -> v)、木の中心 (1〜2頂点)、
//   任意頂点 x の最遠点距離 eccentricity(x) を取得可能。
// ・負の重みを含む木の最長単純パス長が必要な場合は build_allow_negative() を使用。
//
// 使用例:
//   TreeDiameter<long long> td(n);
//   td.add_edge(u, v, cost);
//   td.build();
//   long long d = td.diameter;
//   auto centers = td.get_centers();
//   long long far_x = td.eccentricity(x); // 頂点 x から最も遠い頂点までの距離
// ============================================================================

template <typename T = long long> struct TreeDiameter {
  struct Edge {
    int to;
    T cost;
  };

  int n;
  vector<vector<Edge>> g;
  T diameter;
  int u, v;             // 直径の両端点
  vector<int> path;     // 直径を構成する頂点列 (u -> ... -> v)
  vector<T> dist_u;     // u から各頂点への距離
  vector<T> dist_v;     // v から各頂点への距離

  explicit TreeDiameter(int n = 0)
      : n(n), g(n), diameter(0), u(0), v(0) {
    assert(n >= 0);
  }

  explicit TreeDiameter(const vector<vector<pair<int, T>>> &adj)
      : n((int)adj.size()), g(adj.size()), diameter(0), u(0), v(0) {
    for (int from = 0; from < n; ++from) {
      for (const auto &p : adj[from]) {
        g[from].push_back({p.first, p.second});
      }
    }
  }

  // 無向辺の追加 (重みなしの場合は cost = 1)
  void add_edge(int from, int to, T cost = 1) {
    assert(0 <= from && from < n && 0 <= to && to < n);
    g[from].push_back({to, cost});
    g[to].push_back({from, cost});
  }

  // 2回の探索で直径・両端点・直径パス・端点からの距離配列を計算 (非負重み) O(N)
  T build(int root = 0) {
    if (n == 0) {
      diameter = 0;
      u = v = -1;
      path.clear();
      dist_u.clear();
      dist_v.clear();
      return 0;
    }
    assert(0 <= root && root < n);

    auto [far_u, d1, p1, dist_dummy] = farthest(root);
    (void)d1;
    (void)p1;
    (void)dist_dummy;
    u = far_u;

    auto [far_v, max_d, parent_v, du] = farthest(u);
    v = far_v;
    diameter = max_d;
    dist_u = std::move(du);

    auto [far_back, max_d2, parent_back, dv] = farthest(v);
    (void)far_back;
    (void)max_d2;
    (void)parent_back;
    dist_v = std::move(dv);

    path.clear();
    for (int cur = v; cur != -1; cur = parent_v[cur]) {
      path.push_back(cur);
    }
    reverse(path.begin(), path.end());
    return diameter;
  }

  T run(int root = 0) { return build(root); }

  // 木の中心 (直径パスの中央に位置する 1 個または 2 個の頂点)
  vector<int> get_centers() {
    if (n == 0)
      return {};
    if (path.empty())
      build();
    int sz = (int)path.size();
    if (sz % 2 == 1) {
      return {path[sz / 2]};
    } else {
      return {path[sz / 2 - 1], path[sz / 2]};
    }
  }

  // 任意の頂点 x から最も遠い頂点までの距離 O(1) (全頂点の木の高さ)
  T eccentricity(int x) const {
    assert(0 <= x && x < n);
    assert(!dist_u.empty() && !dist_v.empty());
    return max(dist_u[x], dist_v[x]);
  }

  // 任意の頂点 x から最も遠い端点 (u または v) O(1)
  int farthest_vertex(int x) const {
    assert(0 <= x && x < n);
    assert(!dist_u.empty() && !dist_v.empty());
    return (dist_u[x] >= dist_v[x]) ? u : v;
  }

  // 負の重みを含む木の最長単純パス長を計算し diameter, u, v, path を更新する O(N)
  T build_allow_negative(int root = 0) {
    if (n == 0) {
      diameter = 0;
      u = v = -1;
      path.clear();
      return 0;
    }
    assert(0 <= root && root < n);
    diameter = 0;
    u = v = root;

    // {深さ最大値, 端点}
    auto dfs = [&](auto &self, int cur, int par) -> pair<T, int> {
      T best1_d = 0, best2_d = 0;
      int best1_v = cur, best2_v = cur;
      for (const auto &e : g[cur]) {
        if (e.to == par)
          continue;
        auto [cd, cv] = self(self, e.to, cur);
        T cand_d = cd + e.cost;
        if (cand_d > best1_d) {
          best2_d = best1_d;
          best2_v = best1_v;
          best1_d = cand_d;
          best1_v = cv;
        } else if (cand_d > best2_d) {
          best2_d = cand_d;
          best2_v = cv;
        }
      }
      if (best1_d + best2_d >= diameter) {
        diameter = best1_d + best2_d;
        u = best1_v;
        v = best2_v;
      }
      return {best1_d, best1_v};
    };
    dfs(dfs, root, -1);

    // u -> v パス復元 (u から親を記録)
    vector<int> par_u(n, -1);
    vector<uint8_t> vis(n, 0);
    queue<int> q;
    vis[u] = 1;
    q.push(u);
    while (!q.empty()) {
      int cur = q.front();
      q.pop();
      if (cur == v)
        break;
      for (const auto &e : g[cur]) {
        if (!vis[e.to]) {
          vis[e.to] = 1;
          par_u[e.to] = cur;
          q.push(e.to);
        }
      }
    }
    path.clear();
    for (int cur = v; cur != -1; cur = par_u[cur]) {
      path.push_back(cur);
    }
    reverse(path.begin(), path.end());
    return diameter;
  }

private:
  tuple<int, T, vector<int>, vector<T>> farthest(int start) const {
    vector<T> dist(n, 0);
    vector<uint8_t> vis(n, 0);
    vector<int> parent(n, -1);
    queue<int> que;

    vis[start] = 1;
    dist[start] = 0;
    que.push(start);

    int far_node = start;
    T max_dist = 0;

    while (!que.empty()) {
      int cur = que.front();
      que.pop();

      if (dist[cur] > max_dist) {
        max_dist = dist[cur];
        far_node = cur;
      }

      for (const auto &e : g[cur]) {
        if (!vis[e.to]) {
          vis[e.to] = 1;
          dist[e.to] = dist[cur] + e.cost;
          parent[e.to] = cur;
          que.push(e.to);
        }
      }
    }
    return {far_node, max_dist, std::move(parent), std::move(dist)};
  }
};
```

</details>
---

#### HLD (Heavy-Light Decomposition・パス/部分木クエリ・非可換合成対応)
> 詳細な仕組み・具体例・全 API 表・応用レシピ集は **[`hld.md`](hld.md)**、内部実装（非再帰 2 パス構築・スタックトレース・$O(\log N)$ 証明）は **[`hld_internals.md`](hld_internals.md)** を参照してください。

`Algo/1.cpp` と同じ方針（`id / head / par / depth / sub` ＋ 訪問順配列 `tour`）に基づく Heavy-Light Decomposition です。非再帰構築のため深いパスグラフでもスタックオーバーフローせず、森（非連結グラフ）・頂点属性・辺属性・非可換パス合成に対応しています。
- **ファイル**: `mylib/HLD.hpp`
- **公開配列**: `tour` (`tour[id[v]] == v`), `id`, `out`, `head`, `par`, `depth`, `sub`
- **計算量**: 構築 $O(N)$、`lca` / `dist` / `la` / `jump` / パス分解 $O(\log N)$、`is_ancestor` / `subtree_range` $O(1)$

```cpp
#include "mylib/HLD.hpp"
#include <atcoder/segtree>

HLD hld(n);
for (auto [u, v] : edges) hld.add_edge(u, v);
hld.build(0);

// 1. 非可換パス合成 (Algo/1.cpp 型: up は u->lca 順, down は lca->v 順、各区間は HLD 昇順)
auto [up_segs, down_segs] = hld.path_query_ranges(u, v);
S up = e(), down = e();
for (auto [l, r] : up_segs) up = op(seg.prod(l, r), up);
for (auto [l, r] : down_segs) down = op(down, seg.prod(l, r));

// 2. 可換パスクエリ / 更新 (edge = true なら辺属性)
hld.for_each_path(u, v, [&](int l, int r) { seg.apply(l, r, add); }, /*edge=*/false);

// 3. 部分木区間
auto [sl, sr] = hld.subtree_range(u, /*edge=*/false);
```

<details>
<summary><b>ソースコードを展開 (HLD.hpp)</b></summary>

```cpp
#pragma once
#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>

struct HLD {
private:
  int n_ = 0;
  bool built_ = false;
  std::vector<std::vector<int>> g_;
  std::vector<int> heavy_;
  std::vector<int> comp_root_;

  void build_component(int r, int &timer) {
    std::vector<int> order;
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
        st.push_back({v, v});
      }
      if (heavy_[u] != -1) {
        st.push_back({heavy_[u], h});
      }
    }
  }

public:
  std::vector<int> tour;
  std::vector<int> id;
  std::vector<int> out;
  std::vector<int> head;
  std::vector<int> par;
  std::vector<int> depth;
  std::vector<int> sub;

  HLD() = default;
  explicit HLD(int n) : n_(n), g_(n) { assert(n >= 0); }
  explicit HLD(const std::vector<std::vector<int>> &adj, int root = 0)
      : n_(static_cast<int>(adj.size())), g_(adj) { build(root); }

  void add_edge(int u, int v) {
    assert(0 <= u && u < n_ && 0 <= v && v < n_);
    g_[u].push_back(v);
    g_[v].push_back(u);
    built_ = false;
  }

  void build(int root = 0) {
    tour.assign(n_, 0);
    id.assign(n_, 0);
    out.assign(n_, 0);
    head.assign(n_, 0);
    par.assign(n_, -1);
    depth.assign(n_, 0);
    sub.assign(n_, 1);
    heavy_.assign(n_, -1);
    comp_root_.assign(n_, -1);
    if (n_ == 0) { built_ = true; return; }
    assert(0 <= root && root < n_);
    int timer = 0;
    build_component(root, timer);
    for (int v = 0; v < n_; ++v) {
      if (comp_root_[v] == -1) build_component(v, timer);
    }
    built_ = true;
  }

  int size() const { return n_; }

  int lca(int u, int v) const {
    assert(built_);
    assert(0 <= u && u < n_ && 0 <= v && v < n_);
    if (comp_root_[u] != comp_root_[v]) return -1;
    while (head[u] != head[v]) {
      if (id[u] < id[v]) v = par[head[v]];
      else u = par[head[u]];
    }
    return (id[u] < id[v]) ? u : v;
  }

  int dist(int u, int v) const {
    int l = lca(u, v);
    if (l == -1) return -1;
    return depth[u] + depth[v] - 2 * depth[l];
  }

  bool is_ancestor(int anc, int v) const {
    assert(built_);
    assert(0 <= anc && anc < n_ && 0 <= v && v < n_);
    return id[anc] <= id[v] && id[v] < out[anc];
  }

  int la(int v, int k) const {
    assert(built_);
    assert(0 <= v && v < n_);
    if (k < 0 || k > depth[v]) return -1;
    while (v != -1) {
      int h = head[v];
      int step = id[v] - id[h];
      if (k <= step) return tour[id[v] - k];
      k -= step + 1;
      v = par[h];
    }
    return -1;
  }

  int jump(int u, int v, int k) const {
    int l = lca(u, v);
    if (l == -1 || k < 0) return -1;
    int d1 = depth[u] - depth[l];
    if (k <= d1) return la(u, k);
    int d2 = depth[v] - depth[l];
    if (k <= d1 + d2) return la(v, d1 + d2 - k);
    return -1;
  }

  std::pair<int, int> subtree_range(int u, bool edge = false) const {
    assert(built_);
    assert(0 <= u && u < n_);
    return {id[u] + (edge ? 1 : 0), out[u]};
  }

  int edge_id(int u, int v) const {
    assert(built_);
    assert(0 <= u && u < n_ && 0 <= v && v < n_);
    assert(par[u] == v || par[v] == u);
    return (par[u] == v) ? id[u] : id[v];
  }

  template <class F>
  void for_each_path(int u, int v, F &&f, bool edge = false) const {
    assert(built_);
    assert(0 <= u && u < n_ && 0 <= v && v < n_);
    assert(comp_root_[u] == comp_root_[v]);
    while (head[u] != head[v]) {
      if (id[u] < id[v]) { f(id[head[v]], id[v] + 1); v = par[head[v]]; }
      else { f(id[head[u]], id[u] + 1); u = par[head[u]]; }
    }
    if (id[u] > id[v]) std::swap(u, v);
    int l = id[u] + (edge ? 1 : 0);
    int r = id[v] + 1;
    if (l < r) f(l, r);
  }

  std::pair<std::vector<std::pair<int, int>>, std::vector<std::pair<int, int>>>
  path_query_ranges(int u, int v, bool edge = false) const {
    int l = lca(u, v);
    assert(l != -1);
    std::vector<std::pair<int, int>> up_segs, down_segs;
    while (depth[head[u]] > depth[l]) {
      up_segs.push_back({id[head[u]], id[u] + 1});
      u = par[head[u]];
    }
    if (u != l) up_segs.push_back({id[l] + 1, id[u] + 1});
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
    return {std::move(up_segs), std::move(down_segs)};
  }

  template <class UpF, class DownF>
  void for_each_path_ordered(int u, int v, UpF &&up_f, DownF &&down_f,
                             bool edge = false) const {
    auto [up_segs, down_segs] = path_query_ranges(u, v, edge);
    for (auto [l, r] : up_segs) up_f(l, r);
    for (auto [l, r] : down_segs) down_f(l, r);
  }
};
```

</details>
---

#### TreeMo (木上のMo's・静的パス上頂点/辺クエリ)
木上の静的オフラインパスクエリ（パス $u$–$v$ 上の頂点や辺に対する色の種類数・頻度・mex 等）を処理する Mo's Algorithm です。内部で非再帰 DFS による入出オイラーツアー（長さ $2N$）と HLD ベースの LCA を構築し、トグル管理や LCA の一時追加・除外をすべて自動処理するため、通常の `MosAlgorithm` と同様に `add` / `del` / `out` を渡すだけで使えます（内部構造・配列は `private:` に隠蔽されています）。
- **ファイル**: `mylib/TreeMo.hpp`
- **計算量**:
  - 構築 (`build`): $O(N)$（非再帰 DFS のため深いパスグラフでも安全）
  - LCA (`lca`): $O(\log N)$
  - 実行 (`run_vertex` / `run_edge`): 全体 $O(N \sqrt{Q} \times \text{1回伸縮コスト})$

```cpp
#include "mylib/TreeMo.hpp"

TreeMo tmo(n);
for (int i = 0; i < n - 1; ++i) {
  int eid = tmo.add_edge(u[i], v[i]); // 0-indexed edge id
}
tmo.build(0);
for (auto [u, v] : queries) tmo.add_query(u, v);

// 1. パス上の頂点クエリ (add(v), del(v), out(q_id))
tmo.run_vertex(
    [&](int v) { /* 頂点 v を追加 */ },
    [&](int v) { /* 頂点 v を削除 */ },
    [&](int q_id) { /* ans[q_id] を記録 */ });

// 2. パス上の辺クエリ (add(edge_id), del(edge_id), out(q_id))
tmo.run_edge(
    [&](int eid) { /* 辺 eid を追加 */ },
    [&](int eid) { /* 辺 eid を削除 */ },
    [&](int q_id) { /* ans[q_id] を記録 */ });
```

<details>
<summary><b>ソースコードを展開 (TreeMo.hpp)</b></summary>

```cpp
#pragma once
#include <algorithm>
#include <cassert>
#include <cmath>
#include <utility>
#include <vector>

struct TreeMo {
private:
  struct Edge {
    int to, id;
  };
  struct RawQuery {
    int u, v;
  };
  struct MoQuery {
    int l, r, extra, id;
  };

  int n_ = 0;
  int edge_cnt_ = 0;
  int root_ = 0;
  int bucket_size_ = -1;
  bool built_ = false;
  std::vector<std::vector<Edge>> adj_;
  std::vector<int> parent_, depth_, sz_, heavy_, head_, parent_edge_, in_, out_,
      tour_;
  std::vector<RawQuery> queries_;

  template <typename Toggle, typename Out>
  void run_impl(std::vector<MoQuery> &mq, const Toggle &toggle, const Out &out) {
    int q = (int)mq.size();
    if (q == 0) return;

    int tour_len = 2 * n_;
    int bs = bucket_size_;
    if (bs <= 0) {
      bs = std::max(1, (int)(tour_len / std::max(1.0, std::sqrt(q * 2.0 / 3.0))));
    }

    std::sort(mq.begin(), mq.end(), [&](const MoQuery &a, const MoQuery &b) {
      int ab = a.l / bs, bb = b.l / bs;
      if (ab != bb) return ab < bb;
      return (ab & 1) ? (a.r > b.r) : (a.r < b.r);
    });

    int cur_l = 0, cur_r = 0;
    for (const auto &qry : mq) {
      while (cur_l > qry.l) toggle(tour_[--cur_l]);
      while (cur_r < qry.r) toggle(tour_[cur_r++]);
      while (cur_l < qry.l) toggle(tour_[cur_l++]);
      while (cur_r > qry.r) toggle(tour_[--cur_r]);
      if (qry.extra != -1) toggle(qry.extra);
      out(qry.id);
      if (qry.extra != -1) toggle(qry.extra);
    }
  }

public:
  TreeMo() = default;

  explicit TreeMo(int n, int bucket_size = -1)
      : n_(n), bucket_size_(bucket_size) {
    assert(n >= 0);
    adj_.resize(n);
  }

  int add_edge(int u, int v) {
    assert(0 <= u && u < n_);
    assert(0 <= v && v < n_);
    assert(u != v);
    int id = edge_cnt_++;
    adj_[u].push_back({v, id});
    adj_[v].push_back({u, id});
    built_ = false;
    return id;
  }

  void build(int root = 0) {
    if (n_ == 0) {
      built_ = true;
      return;
    }
    assert(0 <= root && root < n_);
    assert(edge_cnt_ == n_ - 1);
    root_ = root;

    parent_.assign(n_, -1);
    depth_.assign(n_, 0);
    parent_edge_.assign(n_, -1);
    sz_.assign(n_, 1);
    heavy_.assign(n_, -1);
    head_.assign(n_, root_);
    in_.assign(n_, 0);
    out_.assign(n_, 0);
    tour_.assign(2 * n_, 0);

    std::vector<int> order;
    order.reserve(n_);
    std::vector<int> st;
    st.reserve(n_);
    st.push_back(root_);
    while (!st.empty()) {
      int u = st.back();
      st.pop_back();
      order.push_back(u);
      for (const auto &e : adj_[u]) {
        if (e.to == parent_[u]) continue;
        parent_[e.to] = u;
        depth_[e.to] = depth_[u] + 1;
        parent_edge_[e.to] = e.id;
        st.push_back(e.to);
      }
    }
    assert((int)order.size() == n_);

    for (int i = n_ - 1; i >= 1; --i) {
      int u = order[i];
      int p = parent_[u];
      sz_[p] += sz_[u];
      if (heavy_[p] == -1 || sz_[u] > sz_[heavy_[p]]) {
        heavy_[p] = u;
      }
    }

    int timer = 0;
    st.push_back(root_);
    while (!st.empty()) {
      int x = st.back();
      st.pop_back();
      if (x >= 0) {
        int u = x;
        head_[u] =
            (u == root_ || u != heavy_[parent_[u]]) ? u : head_[parent_[u]];
        in_[u] = timer;
        tour_[timer++] = u;
        st.push_back(~u);
        for (const auto &e : adj_[u]) {
          if (e.to != parent_[u] && e.to != heavy_[u]) st.push_back(e.to);
        }
        if (heavy_[u] != -1) st.push_back(heavy_[u]);
      } else {
        int u = ~x;
        out_[u] = timer;
        tour_[timer++] = u;
      }
    }
    built_ = true;
  }

  int size() const { return n_; }

  int lca(int u, int v) const {
    assert(built_);
    assert(0 <= u && u < n_);
    assert(0 <= v && v < n_);
    while (head_[u] != head_[v]) {
      if (depth_[head_[u]] < depth_[head_[v]]) std::swap(u, v);
      u = parent_[head_[u]];
    }
    return depth_[u] < depth_[v] ? u : v;
  }

  void add_query(int u, int v) {
    assert(0 <= u && u < n_);
    assert(0 <= v && v < n_);
    queries_.push_back({u, v});
  }

  void clear_queries() { queries_.clear(); }

  template <typename Add, typename Del, typename Out>
  void run_vertex(const Add &add, const Del &del, const Out &out) {
    assert(built_);
    int q = (int)queries_.size();
    if (q == 0) return;

    std::vector<MoQuery> mq;
    mq.reserve(q);
    for (int id = 0; id < q; ++id) {
      int u = queries_[id].u;
      int v = queries_[id].v;
      if (in_[u] > in_[v]) std::swap(u, v);
      int w = lca(u, v);
      if (w == u) {
        mq.push_back({in_[u], in_[v] + 1, -1, id});
      } else {
        mq.push_back({out_[u], in_[v] + 1, w, id});
      }
    }

    std::vector<unsigned char> used(n_, 0);
    auto toggle = [&](int v) {
      used[v] ^= 1;
      if (used[v]) add(v);
      else del(v);
    };
    run_impl(mq, toggle, out);
  }

  template <typename Add, typename Del, typename Out>
  void run_edge(const Add &add, const Del &del, const Out &out) {
    assert(built_);
    int q = (int)queries_.size();
    if (q == 0) return;

    std::vector<MoQuery> mq;
    mq.reserve(q);
    for (int id = 0; id < q; ++id) {
      int u = queries_[id].u;
      int v = queries_[id].v;
      if (in_[u] > in_[v]) std::swap(u, v);
      int w = lca(u, v);
      if (w == u) {
        mq.push_back({in_[u] + 1, in_[v] + 1, -1, id});
      } else {
        mq.push_back({out_[u], in_[v] + 1, -1, id});
      }
    }

    std::vector<unsigned char> used(n_, 0);
    auto toggle = [&](int v) {
      int eid = parent_edge_[v];
      if (eid == -1) return;
      used[v] ^= 1;
      if (used[v]) add(eid);
      else del(eid);
    };
    run_impl(mq, toggle, out);
  }
};
```

</details>

---

#### FunctionalGraph / MonoidFunctionalGraph (有向出次数1グラフ・サイクル分解・モノイド付きダブリング)
全頂点の出次数が 1 の有向グラフ（Functional Graph）向けライブラリです。用途に応じて2種類を用意しています（どちらも内部配列・補助関数は `private:` に隠蔽されています）。

1. **`FunctionalGraph`**（空間 $O(N)$・構築 $O(N)$ の軽量構造分解版）
   - 非再帰トポロジカル剥ぎ取りでサイクルと木に分解し、サイクル一覧 `cycles()`、各頂点の `in_cycle`, `cycle_id`, `cycle_len`, `cycle_pos`, `cycle_entry`, `dist_to_cycle`, 逆木辺 `children(v)` を $O(N)$ で構築します。
   - HLD レベル祖先により $10^{18}$ 手先への移動 `jump(v, k)` を空間 $O(N)$・時間 $O(\log N)$ で処理し、到達最短手数 `dist(u, v)`（到達不可なら `-1`）を $O(1)$ で取得します。
2. **`MonoidFunctionalGraph<S, op, e>`**（モノイド集約付き遅延ダブリング版）
   - ACL 互換の `template <class S, S (*op)(S, S), S (*e)()>` で、$k$ 回遷移（$k \le 10^{18}$）の行き先と経路モノイド積 `val[v] * val[f(v)] * ... * val[f^{k-1}(v)]` を `jump_prod(v, k)`（非可換 OK）で $O(\log k)$ 計算します。
   - ダブリング上の二分探索 `max_steps(v, pred, max_k)`（例：スコア和が $X$ 未満である最大ステップ数）にも対応します。

- **ファイル**: `mylib/FunctionalGraph.hpp`
- **計算量**:
  - `FunctionalGraph`: 構築・空間 $O(N)$、`jump` $O(\log N)$、`dist` $O(1)$
  - `MonoidFunctionalGraph`: ダブリングテーブルは `k` / `max_k` に応じてオンデマンド拡張 ($O(N \log K)$)、`jump_prod` / `max_steps` $O(\log k)$

```cpp
#include "mylib/FunctionalGraph.hpp"

// 1. 軽量版 FunctionalGraph (構造分解・dist・jump)
vector<int> to = {1, 2, 0, 1, 3};
FunctionalGraph fg(to);
int dst = fg.jump(4, 1000000000000000000LL);
int d   = fg.dist(4, 2); // 4 -> 3 -> 1 -> 2 なので 3

// 2. モノイド版 MonoidFunctionalGraph (経路上の和やアフィン変換合成 + max_steps)
long long op_add(long long a, long long b) { return a + b; }
long long e_zero() { return 0LL; }
vector<long long> val = {5, 10, 3, 2, 1};
MonoidFunctionalGraph<long long, op_add, e_zero> mfg(to, val);
auto [v_end, sum] = mfg.jump_prod(4, 5); // 4->3->1->2->0->1
long long steps = mfg.max_steps(4, [&](long long s) { return s < 20; });
```

<details>
<summary><b>ソースコードを展開 (FunctionalGraph.hpp)</b></summary>

```cpp
#pragma once
#include <algorithm>
#include <cassert>
#include <queue>
#include <utility>
#include <vector>

struct FunctionalGraph {
private:
  int n_ = 0;
  bool built_ = false;
  std::vector<int> to_;
  std::vector<int> cycle_id_;
  std::vector<int> cycle_pos_;
  std::vector<int> cycle_entry_;
  std::vector<int> dist_to_cycle_;
  std::vector<int> head_;
  std::vector<int> tin_;
  std::vector<int> tout_;
  std::vector<int> euler_;
  std::vector<unsigned char> in_cycle_;
  std::vector<std::vector<int>> cycles_;
  std::vector<std::vector<int>> children_;

  int level_ancestor(int u, int k) const {
    while (k > 0) {
      int h = head_[u];
      int d = dist_to_cycle_[u] - dist_to_cycle_[h];
      if (k <= d) return euler_[tin_[u] - k];
      k -= d + 1;
      u = to_[h];
    }
    return u;
  }

public:
  FunctionalGraph() = default;

  explicit FunctionalGraph(int n) : n_(n), to_(n, -1) { assert(n >= 0); }

  explicit FunctionalGraph(const std::vector<int> &to) { build(to); }

  void set_edge(int u, int v) {
    assert(0 <= u && u < n_);
    assert(0 <= v && v < n_);
    to_[u] = v;
    built_ = false;
  }

  void build(const std::vector<int> &to) {
    n_ = (int)to.size();
    to_ = to;
    build();
  }

  void build() {
    cycles_.clear();
    children_.assign(n_, {});
    cycle_id_.assign(n_, -1);
    cycle_pos_.assign(n_, -1);
    cycle_entry_.assign(n_, -1);
    dist_to_cycle_.assign(n_, 0);
    in_cycle_.assign(n_, 0);
    head_.assign(n_, 0);
    tin_.assign(n_, 0);
    tout_.assign(n_, 0);
    euler_.assign(n_, 0);

    if (n_ == 0) {
      built_ = true;
      return;
    }

    std::vector<int> indeg(n_, 0);
    for (int u = 0; u < n_; ++u) {
      assert(0 <= to_[u] && to_[u] < n_);
      ++indeg[to_[u]];
    }

    std::queue<int> q;
    for (int u = 0; u < n_; ++u) {
      if (indeg[u] == 0) q.push(u);
    }

    std::vector<int> tree_order;
    tree_order.reserve(n_);
    while (!q.empty()) {
      int u = q.front();
      q.pop();
      tree_order.push_back(u);
      int p = to_[u];
      if (--indeg[p] == 0) q.push(p);
    }

    for (int i = 0; i < n_; ++i) {
      if (indeg[i] == 0) continue;
      int cid = (int)cycles_.size();
      std::vector<int> cyc;
      int x = i;
      while (indeg[x] > 0) {
        indeg[x] = 0;
        cyc.push_back(x);
        x = to_[x];
      }
      int len = (int)cyc.size();
      for (int pos = 0; pos < len; ++pos) {
        int v = cyc[pos];
        in_cycle_[v] = 1;
        cycle_id_[v] = cid;
        cycle_pos_[v] = pos;
        cycle_entry_[v] = v;
        dist_to_cycle_[v] = 0;
      }
      cycles_.push_back(std::move(cyc));
    }

    for (int u : tree_order) {
      children_[to_[u]].push_back(u);
    }
    for (int i = (int)tree_order.size() - 1; i >= 0; --i) {
      int u = tree_order[i];
      int p = to_[u];
      cycle_id_[u] = cycle_id_[p];
      cycle_entry_[u] = cycle_entry_[p];
      dist_to_cycle_[u] = dist_to_cycle_[p] + 1;
    }

    std::vector<int> sz(n_, 1), heavy(n_, -1);
    for (int u : tree_order) {
      int p = to_[u];
      sz[p] += sz[u];
      if (heavy[p] == -1 || sz[u] > sz[heavy[p]]) {
        heavy[p] = u;
      }
    }

    int timer = 0;
    std::vector<int> st;
    st.reserve(n_);
    for (int r = 0; r < n_; ++r) {
      if (!in_cycle_[r]) continue;
      st.push_back(r);
      while (!st.empty()) {
        int x = st.back();
        st.pop_back();
        if (x >= 0) {
          int u = x;
          head_[u] = (u == r || u != heavy[to_[u]]) ? u : head_[to_[u]];
          tin_[u] = timer;
          euler_[timer++] = u;
          st.push_back(~u);
          for (int c : children_[u]) {
            if (c != heavy[u]) st.push_back(c);
          }
          if (heavy[u] != -1) st.push_back(heavy[u]);
        } else {
          int u = ~x;
          tout_[u] = timer;
        }
      }
    }

    built_ = true;
  }

  int size() const { return n_; }

  int next(int v) const {
    assert(0 <= v && v < n_);
    return to_[v];
  }

  int jump(int v, long long k) const {
    assert(built_);
    assert(0 <= v && v < n_);
    assert(k >= 0);
    if (k <= dist_to_cycle_[v]) return level_ancestor(v, (int)k);
    k -= dist_to_cycle_[v];
    int entry = cycle_entry_[v];
    int len = (int)cycles_[cycle_id_[v]].size();
    int pos = (cycle_pos_[entry] + (int)(k % len)) % len;
    return cycles_[cycle_id_[v]][pos];
  }

  int dist(int u, int v) const {
    assert(built_);
    assert(0 <= u && u < n_);
    assert(0 <= v && v < n_);
    if (cycle_id_[u] != cycle_id_[v]) return -1;
    if (!in_cycle_[v]) {
      if (tin_[v] <= tin_[u] && tin_[u] < tout_[v]) {
        return dist_to_cycle_[u] - dist_to_cycle_[v];
      }
      return -1;
    }
    int len = (int)cycles_[cycle_id_[u]].size();
    int e_u = cycle_entry_[u];
    int cyc_d = (cycle_pos_[v] - cycle_pos_[e_u] + len) % len;
    return dist_to_cycle_[u] + cyc_d;
  }

  bool in_cycle(int v) const {
    assert(built_);
    assert(0 <= v && v < n_);
    return in_cycle_[v] != 0;
  }

  int cycle_id(int v) const {
    assert(built_);
    assert(0 <= v && v < n_);
    return cycle_id_[v];
  }

  int cycle_len(int v) const {
    assert(built_);
    assert(0 <= v && v < n_);
    return (int)cycles_[cycle_id_[v]].size();
  }

  int cycle_pos(int v) const {
    assert(built_);
    assert(0 <= v && v < n_);
    return cycle_pos_[v];
  }

  int cycle_entry(int v) const {
    assert(built_);
    assert(0 <= v && v < n_);
    return cycle_entry_[v];
  }

  int dist_to_cycle(int v) const {
    assert(built_);
    assert(0 <= v && v < n_);
    return dist_to_cycle_[v];
  }

  int cycle_count() const {
    assert(built_);
    return (int)cycles_.size();
  }

  const std::vector<std::vector<int>> &cycles() const {
    assert(built_);
    return cycles_;
  }

  const std::vector<int> &cycle(int cid) const {
    assert(built_);
    assert(0 <= cid && cid < (int)cycles_.size());
    return cycles_[cid];
  }

  const std::vector<int> &children(int v) const {
    assert(built_);
    assert(0 <= v && v < n_);
    return children_[v];
  }
};

template <class S, S (*op)(S, S), S (*e)()> struct MonoidFunctionalGraph {
private:
  int n_ = 0;
  bool built_ = false;
  std::vector<int> to_;
  std::vector<S> val_;
  mutable std::vector<std::vector<int>> nxt_;
  mutable std::vector<std::vector<S>> agg_;

  void ensure_levels(long long k) const {
    if (k <= 0 || n_ == 0) return;
    int need = 64 - __builtin_clzll(static_cast<unsigned long long>(k));
    if (need <= (int)nxt_.size()) return;
    int cur_sz = (int)nxt_.size();
    nxt_.resize(need);
    agg_.resize(need);
    for (int d = cur_sz; d < need; ++d) {
      nxt_[d].resize(n_);
      agg_[d].resize(n_);
      for (int v = 0; v < n_; ++v) {
        int mid = nxt_[d - 1][v];
        nxt_[d][v] = nxt_[d - 1][mid];
        agg_[d][v] = op(agg_[d - 1][v], agg_[d - 1][mid]);
      }
    }
  }

public:
  MonoidFunctionalGraph() = default;

  explicit MonoidFunctionalGraph(int n)
      : n_(n), to_(n, -1), val_(n, e()) {
    assert(n >= 0);
  }

  MonoidFunctionalGraph(const std::vector<int> &to, const std::vector<S> &val,
                        long long max_k = 0) {
    build(to, val, max_k);
  }

  void set_edge(int u, int v, S w) {
    assert(0 <= u && u < n_);
    assert(0 <= v && v < n_);
    to_[u] = v;
    val_[u] = std::move(w);
    built_ = false;
  }

  void build(const std::vector<int> &to, const std::vector<S> &val,
             long long max_k = 0) {
    assert(to.size() == val.size());
    n_ = (int)to.size();
    to_ = to;
    val_ = val;
    build(max_k);
  }

  void build(long long max_k = 0) {
    assert(max_k >= 0);
    nxt_.clear();
    agg_.clear();
    for (int u = 0; u < n_; ++u) {
      assert(0 <= to_[u] && to_[u] < n_);
    }
    if (n_ > 0) {
      nxt_.push_back(to_);
      agg_.push_back(val_);
    }
    built_ = true;
    ensure_levels(max_k);
  }

  int size() const { return n_; }

  int next(int v) const {
    assert(0 <= v && v < n_);
    return to_[v];
  }

  S value(int v) const {
    assert(0 <= v && v < n_);
    return val_[v];
  }

  std::pair<int, S> jump_prod(int v, long long k) const {
    assert(built_);
    assert(0 <= v && v < n_);
    assert(k >= 0);
    ensure_levels(k);
    S acc = e();
    int cur = v;
    for (int d = 0; k > 0; ++d, k >>= 1) {
      if (k & 1LL) {
        acc = op(acc, agg_[d][cur]);
        cur = nxt_[d][cur];
      }
    }
    return {cur, acc};
  }

  int jump(int v, long long k) const { return jump_prod(v, k).first; }

  S prod(int v, long long k) const { return jump_prod(v, k).second; }

  template <typename Pred>
  long long max_steps(int v, const Pred &pred,
                      long long max_k = (1LL << 60)) const {
    assert(built_);
    assert(0 <= v && v < n_);
    assert(max_k >= 0);
    assert(pred(e()));
    if (max_k == 0) return 0;
    ensure_levels(max_k);
    S acc = e();
    int cur = v;
    long long steps = 0;
    int top = std::min((int)nxt_.size() - 1, 62);
    for (int d = top; d >= 0; --d) {
      long long step = 1LL << d;
      if (step > max_k - steps) continue;
      S next_acc = op(acc, agg_[d][cur]);
      if (pred(next_acc)) {
        acc = std::move(next_acc);
        cur = nxt_[d][cur];
        steps += step;
      }
    }
    return steps;
  }
};
```

</details>
---

#### CartesianTree (非再帰単調スタック・極大区間対応)
数列 `a` から単調スタック 1 パス・非再帰で **Cartesian Tree** を構築し、各頂点 `i` の部分木が覆う半開区間 `range[i] = [l, r)`（＝タイブレーク込みで `a[i]` が最小 / 最大となる極大区間）も同時に求めます。
- **ファイル**: `mylib/CartesianTree.hpp`
- **計算量**: 時間 $O(N)$、空間 $O(N)$（非再帰のため $N = 3 \times 10^5$ の単調列でもスタック安全）
- **タイブレーク**: 常に**小さい添字が上（浅い）**（`is_min = true` では厳密に `a[i] < a[st.back()]`、`is_min = false` では `a[i] > a[st.back()]` で pop）
- **公開メンバ・関数**:
  - `CartesianTree`: `root`（根、空なら `-1`）, `parent`（根は `-1`）, `left`, `right`（なければ `-1`）, `range`（`vector<pair<int, int>>`）, `size()`
  - `cartesian_tree(a, is_min = true)` / `cartesian_tree_max(a)`

```cpp
#include "mylib/CartesianTree.hpp"

// Min-Cartesian Tree (各要素が最小値となる極大区間・ヒストグラム内最大長方形など)
auto ct = cartesian_tree(a); // または cartesian_tree_max(a) で Max 版
long long max_rect = 0;
long long sum_of_mins = 0;
for (int i = 0; i < ct.size(); ++i) {
  auto [l, r] = ct.range[i];
  max_rect = std::max(max_rect, a[i] * (r - l));
  sum_of_mins += a[i] * (i - l + 1LL) * (r - i);
}
```

<details>
<summary><b>ソースコードを展開 (CartesianTree.hpp)</b></summary>

```cpp
#pragma once
#include <cstddef>
#include <utility>
#include <vector>

// ============================================================================
// Cartesian Tree (非再帰・単調スタック O(N))
// ============================================================================
// ・is_min = true  : Min-Heap 条件 (a[parent] <= a[child])
// ・is_min = false : Max-Heap 条件 (a[parent] >= a[child])
// ・タイブレーク   : 小さい添字が上 (浅い)
// ・range[i]       : 頂点 i の部分木が覆う半開区間 [l, r)
//                    (= タイブレーク込みで a[i] が最小/最大となる極大区間)
// ============================================================================
struct CartesianTree {
  int root = -1;
  std::vector<int> parent;                 // 親 (根は -1)
  std::vector<int> left;                   // 左の子 (なければ -1)
  std::vector<int> right;                  // 右の子 (なければ -1)
  std::vector<std::pair<int, int>> range;  // 部分木が覆う半開区間 [l, r)

  int size() const { return static_cast<int>(parent.size()); }
};

template <class T>
CartesianTree cartesian_tree(const std::vector<T> &a, bool is_min = true) {
  const int n = static_cast<int>(a.size());
  CartesianTree res;
  res.parent.assign(n, -1);
  res.left.assign(n, -1);
  res.right.assign(n, -1);
  res.range.assign(n, {0, n});
  if (n == 0) return res;

  std::vector<int> st;
  st.reserve(static_cast<std::size_t>(n));
  for (int i = 0; i < n; ++i) {
    int last = -1;
    while (!st.empty() &&
           (is_min ? (a[i] < a[st.back()]) : (a[i] > a[st.back()]))) {
      int x = st.back();
      st.pop_back();
      res.range[x].second = i;
      last = x;
    }
    res.range[i].first = st.empty() ? 0 : st.back() + 1;
    if (last != -1) {
      res.left[i] = last;
      res.parent[last] = i;
    }
    if (!st.empty()) {
      res.right[st.back()] = i;
      res.parent[i] = st.back();
    }
    st.push_back(i);
  }
  while (!st.empty()) {
    res.range[st.back()].second = n;
    st.pop_back();
  }
  for (int i = 0; i < n; ++i) {
    if (res.parent[i] == -1) {
      res.root = i;
      break;
    }
  }
  return res;
}

template <class T>
CartesianTree cartesian_tree_max(const std::vector<T> &a) {
  return cartesian_tree(a, false);
}
```

</details>

---

### 4. 数学・数論 (Math & Number Theory)

#### NumberTheory (高速数論・素因数分解・CRT・一次不定方程式)
$10^{18}$ までの巨大整数に対応する高度数論関数群です（`NumberTheory::` 名前空間に属します）。
- **ファイル**: `mylib/NumberTheory.hpp`
- **含まれる関数・構造体**:
  - `NumberTheory::extgcd(a, b, x, y)`: 拡張ユークリッド互除法 ($ax + by = \gcd(a, b)$)
  - `NumberTheory::mod_inv(a, m)`: $\gcd(a, m) = 1$ のときのモジュラ逆元
  - `NumberTheory::crt(r, m)`: 中国剰余定理 ($x \equiv r_i \pmod{m_i}$)
  - `NumberTheory::LinearDiophantine(a, b, c)`: 一次不定方程式 $ax + by = c$ の整数解（特解・一般解・範囲解カウント）
  - `NumberTheory::is_prime(n)`: ミラー・ラビン素数判定法 ($N \le 10^{18}$ を決定論的かつ高速に判定)
  - `NumberTheory::factorize(n)` / `factorize_pairs(n)`: ポラード・ロー素因数分解 ($O(N^{1/4})$)
  - `NumberTheory::divisors(n)`: 正の約数列挙 (昇順ソート済みで返す)
  - `NumberTheory::LinearSieve(N)`: 線形篩 (osa_k法) による高速素因数分解 ($O(\log x)$)

```cpp
#include "mylib/NumberTheory.hpp"

// 素数判定
if (NumberTheory::is_prime(n)) { /* 素数 */ }

// 素因数分解
auto factors = NumberTheory::factorize_pairs(120); // {{2, 3}, {3, 1}, {5, 1}}

// 約数列挙
auto divs = NumberTheory::divisors(120); // {1, 2, 3, 4, 5, 6, 8, 10, ...}

// 中国剰余定理
vector<long long> r = {2, 3};
vector<long long> m = {3, 5};
auto [rem, mod] = NumberTheory::crt(r, m); // x = rem (mod lcm(m))

// 一次不定方程式 a*x + b*y = 1
NumberTheory::LinearDiophantine eq(a, b, 1);
if (eq.has_sol) {
    // 特解: (eq.x0, eq.y0), 一般解: x = eq.x0 + k*eq.dx, y = eq.y0 - k*eq.dy
    eq.minimize_x_non_negative(); // x >= 0 かつ最小の解に調整
    long long cnt = eq.count_solutions(x_min, x_max, y_min, y_max);
}
```

<details>
<summary><b>ソースコードを展開 (NumberTheory.hpp)</b></summary>

```cpp
#pragma once
#include <algorithm>
#include <cassert>
#include <chrono>
#include <cstdint>
#include <iostream>
#include <limits>
#include <numeric>
#include <random>
#include <utility>
#include <vector>

using namespace std;

// 高速数論ライブラリ (Number Theory Library)
// - Miller-Rabin 素数判定法 (2^64 未満で決定論的に O(log N))
// - Pollard's rho 素因数分解法 (N <= 10^18 を O(N^{1/4}))
// - LinearSieve (osa_k法 / 線形篩による O(log x) 素因数分解テーブル)
// - 中国剰余定理 (Extended CRT)
// - 拡張ユークリッド互除法 (extgcd) / mod逆元 (mod_inv)
// - LinearDiophantine (一次不定方程式 ax + by = c の特解・一般解・範囲解個数)
namespace NumberTheory {

// 2^64 未満の安全な剰余乗算 (a * b) % mod
inline uint64_t mul_mod(uint64_t a, uint64_t b, uint64_t mod) {
  return (uint64_t)((__uint128_t)a * b % mod);
}

// べき乗剰余 (a^b) % mod
inline uint64_t pow_mod(uint64_t a, uint64_t b, uint64_t mod) {
  uint64_t res = 1 % mod;
  a %= mod;
  while (b > 0) {
    if (b & 1)
      res = mul_mod(res, a, mod);
    a = mul_mod(a, a, mod);
    b >>= 1;
  }
  return res;
}

// 拡張ユークリッドの互除法: a*x + b*y = gcd(a, b) を満たす (x, y) を求め gcd(a, b) を返す
inline long long extgcd(long long a, long long b, long long &x, long long &y) {
  if (b == 0) {
    x = 1;
    y = 0;
    return a;
  }
  long long d = extgcd(b, a % b, y, x);
  y -= a / b * x;
  return d;
}

// モジュラ逆元 (gcd(a, mod) == 1 を前提とする)
inline long long mod_inv(long long a, long long mod) {
  assert(mod >= 1);
  a = (a % mod + mod) % mod;
  long long x, y;
  long long g = extgcd(a, mod, x, y);
  assert(g == 1);
  return (x % mod + mod) % mod;
}

// --- Miller-Rabin 素数判定法 (2^64 未満で決定論的に動作) ---
inline bool is_prime(uint64_t n) {
  if (n <= 1)
    return false;
  if (n == 2 || n == 3 || n == 5 || n == 7)
    return true;
  if (n % 2 == 0 || n % 3 == 0 || n % 5 == 0 || n % 7 == 0)
    return false;
  if (n < 121)
    return true; // 11^2

  uint64_t d = n - 1;
  int s = 0;
  while ((d & 1) == 0) {
    d >>= 1;
    s++;
  }

  // 2^64 未満で誤判定のない基数集合
  static const uint64_t bases[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
  for (uint64_t a : bases) {
    if (n <= a)
      break;
    uint64_t x = pow_mod(a, d, n);
    if (x == 1 || x == n - 1)
      continue;
    bool composite = true;
    for (int r = 1; r < s; r++) {
      x = mul_mod(x, x, n);
      if (x == n - 1) {
        composite = false;
        break;
      }
    }
    if (composite)
      return false;
  }
  return true;
}

// --- Pollard's rho 法による高速素因数分解 (O(N^{1/4})) ---
namespace internal_rho {
inline uint64_t gcd_u64(uint64_t a, uint64_t b) {
  while (b) {
    a %= b;
    swap(a, b);
  }
  return a;
}

inline uint64_t find_factor(uint64_t n) {
  if (n % 2 == 0)
    return 2;
  if (is_prime(n))
    return n;

  static mt19937_64 rng(
      chrono::steady_clock::now().time_since_epoch().count());
  uniform_int_distribution<uint64_t> dist_c(1, n - 1);
  uniform_int_distribution<uint64_t> dist_x(2, n - 1);

  while (true) {
    uint64_t c = dist_c(rng);
    uint64_t x = dist_x(rng);
    uint64_t y = x;
    uint64_t d = 1;

    auto f = [&](uint64_t v) {
      return (uint64_t)(((__uint128_t)mul_mod(v, v, n) + c) % n);
    };

    while (d == 1) {
      x = f(x);
      y = f(f(y));
      d = gcd_u64((x > y ? x - y : y - x), n);
    }
    if (d != n)
      return d;
  }
}

inline void factorize_rec(uint64_t n, vector<uint64_t> &res) {
  if (n <= 1)
    return;
  if (is_prime(n)) {
    res.push_back(n);
    return;
  }
  uint64_t factor = find_factor(n);
  factorize_rec(factor, res);
  factorize_rec(n / factor, res);
}
} // namespace internal_rho

// 巨大整数 n (n <= 10^18) の素因数を昇順ソートして返す (O(n^{1/4}))
inline vector<uint64_t> factorize(uint64_t n) {
  vector<uint64_t> res;
  internal_rho::factorize_rec(n, res);
  sort(res.begin(), res.end());
  return res;
}

// 素因数分解を {素数, 指数} のペアで返す
inline vector<pair<uint64_t, int>> factorize_pairs(uint64_t n) {
  auto factors = factorize(n);
  vector<pair<uint64_t, int>> res;
  for (uint64_t p : factors) {
    if (res.empty() || res.back().first != p) {
      res.emplace_back(p, 1);
    } else {
      res.back().second++;
    }
  }
  return res;
}

// 整数 n (n <= 10^18) の全約数を昇順ソートして返す
inline vector<uint64_t> divisors(uint64_t n) {
  if (n == 0)
    return {};
  auto pairs = factorize_pairs(n);
  vector<uint64_t> res = {1};
  for (const auto &[p, exp] : pairs) {
    int sz = res.size();
    uint64_t mult = 1;
    for (int i = 0; i < exp; i++) {
      mult *= p;
      for (int j = 0; j < sz; j++) {
        res.push_back(res[j] * mult);
      }
    }
  }
  sort(res.begin(), res.end());
  return res;
}

// --- LinearSieve (osa_k法 / エラトステネスの線形篩) ---
// N <= 10^7 程度の前計算を行い、クエリ O(log x) で素因数分解するクラス
struct LinearSieve {
  int n;
  vector<int> min_factor;
  vector<int> primes;

  LinearSieve() : n(0) {}
  explicit LinearSieve(int n) : n(n), min_factor(n + 1, 0) {
    for (int i = 2; i <= n; i++) {
      if (min_factor[i] == 0) {
        min_factor[i] = i;
        primes.push_back(i);
      }
      for (int p : primes) {
        if (p > min_factor[i] || (long long)i * p > n)
          break;
        min_factor[i * p] = p;
      }
    }
  }

  bool is_prime(int x) const {
    assert(1 <= x && x <= n);
    return min_factor[x] == x;
  }

  // x の素因数列を昇順で返す (O(log x))
  vector<int> factorize(int x) const {
    assert(1 <= x && x <= n);
    vector<int> res;
    while (x > 1) {
      res.push_back(min_factor[x]);
      x /= min_factor[x];
    }
    return res;
  }

  // {素数, 指数} のペアで返す (O(log x))
  vector<pair<int, int>> factorize_pairs(int x) const {
    auto f = factorize(x);
    vector<pair<int, int>> res;
    for (int p : f) {
      if (res.empty() || res.back().first != p) {
        res.emplace_back(p, 1);
      } else {
        res.back().second++;
      }
    }
    return res;
  }

  // 約数列挙 (昇順ソート済み)
  vector<int> divisors(int x) const {
    assert(1 <= x && x <= n);
    auto pairs = factorize_pairs(x);
    vector<int> res = {1};
    for (const auto &[p, exp] : pairs) {
      int sz = res.size();
      int mult = 1;
      for (int i = 0; i < exp; i++) {
        mult *= p;
        for (int j = 0; j < sz; j++) {
          res.push_back(res[j] * mult);
        }
      }
    }
    sort(res.begin(), res.end());
    return res;
  }
};

// --- 中国剰余定理 (Extended Chinese Remainder Theorem) ---
// 連立合同式 x ≡ r_i (mod m_i) を解く
// 戻り値: {x, lcm(m_i)} (0 <= x < lcm, 解なしの場合は {0, 0})
inline pair<long long, long long> crt(const vector<long long> &r,
                                     const vector<long long> &m) {
  assert(r.size() == m.size());
  int n = r.size();
  long long r0 = 0, m0 = 1;
  for (int i = 0; i < n; i++) {
    assert(m[i] >= 1);
    long long r1 = (r[i] % m[i] + m[i]) % m[i];
    long long m1 = m[i];
    if (m0 < m1) {
      swap(r0, r1);
      swap(m0, m1);
    }
    if (m0 % m1 == 0) {
      if (r0 % m1 != r1)
        return {0, 0};
      continue;
    }
    long long im, ym;
    long long g = extgcd(m0, m1, im, ym);
    long long u1 = m1 / g;
    if ((r1 - r0) % g != 0)
      return {0, 0};
    __int128 diff = ((__int128)r1 - (__int128)r0) / g % u1;
    if (diff < 0)
      diff += u1;
    __int128 im_pos = ((__int128)im % u1 + u1) % u1;
    __int128 x = diff * im_pos % u1;
    __int128 next_m0 = (__int128)m0 * u1;
    assert(next_m0 <= (__int128)numeric_limits<long long>::max());
    __int128 next_r0 = (__int128)r0 + x * (__int128)m0;
    r0 = (long long)(next_r0 % next_m0);
    if (r0 < 0)
      r0 += (long long)next_m0;
    m0 = (long long)next_m0;
  }
  return {r0, m0};
}

// 一次不定方程式 a*x + b*y = c の整数解を扱う構造体
struct LinearDiophantine {
  long long a, b, c;
  long long g;
  long long x0, y0; // 特解
  long long dx, dy; // 一般解のステップ： x = x0 + k*dx, y = y0 - k*dy
  bool has_sol;

  static constexpr long long INF = 2e18; // 後方互換用定数

  LinearDiophantine(long long a, long long b, long long c) : a(a), b(b), c(c) {
    solve();
  }

  // 負の数も正しく扱う切り捨て除算 (floor(n / d))
  long long floor_div(long long n, long long d) const {
    return (long long)floor_div128((__int128)n, (__int128)d);
  }

  // 負の数も正しく扱う切り上げ除算 (ceil(n / d))
  long long ceil_div(long long n, long long d) const {
    return (long long)ceil_div128((__int128)n, (__int128)d);
  }

  // 解を k ステップ平行移動させる
  void shift(long long k) {
    x0 = (long long)((__int128)x0 + (__int128)k * (__int128)dx);
    y0 = (long long)((__int128)y0 - (__int128)k * (__int128)dy);
  }

  // x >= 0 を満たす最小の x に現在の解 (x0, y0) を調整する
  // 解が存在しない、または dx == 0 で不可能な場合は false / x0 >= 0 を返す
  bool minimize_x_non_negative() {
    if (!has_sol)
      return false;
    if (dx == 0)
      return x0 >= 0;
    __int128 dx128 = dx;
    __int128 x128 = x0;
    __int128 y128 = y0;
    __int128 dy128 = dy;
    __int128 step = dx128 < 0 ? -dx128 : dx128;
    __int128 rem = (x128 % step + step) % step;
    __int128 k = (rem - x128) / dx128;
    x0 = (long long)(x128 + k * dx128);
    y0 = (long long)(y128 - k * dy128);
    return true;
  }

  // 指定範囲 x in [minx, maxx], y in [miny, maxy] に存在する解の個数を O(1) で数える
  long long count_solutions(long long minx, long long maxx, long long miny,
                            long long maxy) const {
    if (!has_sol || minx > maxx || miny > maxy)
      return 0;

    if (dx == 0 && dy == 0) {
      // a == 0 && b == 0 の場合
      if (a == 0 && b == 0 && c == 0) {
        __int128 cnt = ((__int128)maxx - (__int128)minx + 1) *
                       ((__int128)maxy - (__int128)miny + 1);
        return (long long)cnt;
      }
      if (x0 >= minx && x0 <= maxx && y0 >= miny && y0 <= maxy)
        return 1;
      return 0;
    }

    bool has_min = false, has_max = false;
    __int128 k_min = 0, k_max = 0;
    auto tighten_min = [&](__int128 v) {
      if (!has_min || v > k_min) {
        k_min = v;
        has_min = true;
      }
    };
    auto tighten_max = [&](__int128 v) {
      if (!has_max || v < k_max) {
        k_max = v;
        has_max = true;
      }
    };

    // x = x0 + k * dx からの制約
    if (dx > 0) {
      tighten_min(ceil_div128((__int128)minx - (__int128)x0, (__int128)dx));
      tighten_max(floor_div128((__int128)maxx - (__int128)x0, (__int128)dx));
    } else if (dx < 0) {
      tighten_min(ceil_div128((__int128)maxx - (__int128)x0, (__int128)dx));
      tighten_max(floor_div128((__int128)minx - (__int128)x0, (__int128)dx));
    } else { // dx == 0 (b == 0)
      if (x0 < minx || x0 > maxx)
        return 0;
    }

    // y = y0 - k * dy からの制約
    if (dy > 0) {
      tighten_min(ceil_div128((__int128)y0 - (__int128)maxy, (__int128)dy));
      tighten_max(floor_div128((__int128)y0 - (__int128)miny, (__int128)dy));
    } else if (dy < 0) {
      tighten_min(ceil_div128((__int128)y0 - (__int128)miny, (__int128)dy));
      tighten_max(floor_div128((__int128)y0 - (__int128)maxy, (__int128)dy));
    } else { // dy == 0 (a == 0)
      if (y0 < miny || y0 > maxy)
        return 0;
    }

    if (k_min > k_max)
      return 0;
    return (long long)(k_max - k_min + 1);
  }

private:
  __int128 floor_div128(__int128 n, __int128 d) const {
    assert(d != 0);
    __int128 res = n / d;
    __int128 rem = n % d;
    if (rem != 0 && ((n < 0) ^ (d < 0))) {
      res--;
    }
    return res;
  }

  __int128 ceil_div128(__int128 n, __int128 d) const {
    assert(d != 0);
    __int128 res = n / d;
    __int128 rem = n % d;
    if (rem != 0 && !((n < 0) ^ (d < 0))) {
      res++;
    }
    return res;
  }

  __int128 extGCD128(__int128 a, __int128 b, __int128 &x, __int128 &y) {
    if (b == 0) {
      x = 1;
      y = 0;
      return a;
    }
    __int128 x1, y1;
    __int128 d = extGCD128(b, a % b, x1, y1);
    x = y1;
    y = x1 - y1 * (a / b);
    return d;
  }

  void solve() {
    if (a == 0 && b == 0) {
      if (c == 0) {
        has_sol = true;
        x0 = 0;
        y0 = 0;
        g = 0;
        dx = 0;
        dy = 0;
      } else {
        has_sol = false;
        x0 = 0;
        y0 = 0;
        g = 0;
        dx = 0;
        dy = 0;
      }
      return;
    }
    __int128 ua = a < 0 ? -(__int128)a : (__int128)a;
    __int128 ub = b < 0 ? -(__int128)b : (__int128)b;
    __int128 x, y;
    __int128 g128 = extGCD128(ua, ub, x, y);
    g = (long long)g128;
    if ((__int128)c % g128 != 0) {
      has_sol = false;
      x0 = 0;
      y0 = 0;
      dx = 0;
      dy = 0;
      return;
    }
    has_sol = true;
    if (a < 0)
      x = -x;
    if (b < 0)
      y = -y;

    __int128 dx128 = (__int128)b / g128;
    __int128 dy128 = (__int128)a / g128;
    __int128 mult = (__int128)c / g128;

    __int128 x_sol = 0, y_sol = 0;
    if (dx128 != 0) {
      __int128 step = dx128 < 0 ? -dx128 : dx128;
      x_sol = ((x % step) * (mult % step)) % step;
      if (x_sol < 0)
        x_sol += step;
      y_sol = ((__int128)c - (__int128)a * x_sol) / (__int128)b;
      constexpr __int128 ll_max = numeric_limits<long long>::max();
      constexpr __int128 ll_min = numeric_limits<long long>::min();
      auto fits_ll = [&](__int128 xv, __int128 yv) {
        return xv >= ll_min && xv <= ll_max && yv >= ll_min && yv <= ll_max;
      };
      if (!fits_ll(x_sol, y_sol)) {
        __int128 x_alt = x_sol - step;
        __int128 y_alt = ((__int128)c - (__int128)a * x_alt) / (__int128)b;
        if (fits_ll(x_alt, y_alt)) {
          x_sol = x_alt;
          y_sol = y_alt;
        } else {
          x_alt = x_sol + step;
          y_alt = ((__int128)c - (__int128)a * x_alt) / (__int128)b;
          if (fits_ll(x_alt, y_alt)) {
            x_sol = x_alt;
            y_sol = y_alt;
          }
        }
      }
    } else {
      x_sol = (__int128)c / (__int128)a;
      y_sol = 0;
    }

    x0 = (long long)x_sol;
    y0 = (long long)y_sol;
    dx = (long long)dx128;
    dy = (long long)dy128;
  }
};

} // namespace NumberTheory
```

</details>

#### Prime (巨大素数判定・素因数分解・線形篩・区間篩)
素数判定・素因数分解・約数列挙・エラトステネス線形篩（osa_k法）・区間篩を網羅した素数特化ライブラリです。
- **ファイル**: `mylib/Prime.hpp`
- **計算量**:
  - 巨大数素数判定 `is_prime(n)`: $O(\log N)$（$N \le 10^{18}$、Miller-Rabin）
  - 高速素因数分解 `prime_factorize(n)`: $O(N^{1/4})$（$N \le 10^{18}$、Pollard's rho）
  - 全約数列挙 `divisors(n)`: 約数個数に応じた計算量
  - 線形篩 `PrimeSieve(MAX_N)`: 構築 $O(MAX_N)$、クエリ素因数分解 $O(\log X)$、素数判定 $O(1)$
  - 区間篩 `segmented_sieve(L, R)`: $O((R - L) + \sqrt{R} \log \log \sqrt{R})$

```cpp
#include "mylib/Prime.hpp"

// 1. 巨大数の素数判定 (Miller-Rabin, 10^18 まで高速)
bool ok = is_prime(1000000000000037LL); // true

// 2. 巨大数の素因数分解 (Pollard's rho)
auto fac = prime_factorize(60LL); // {{2, 2}, {3, 1}, {5, 1}}
auto divs = divisors(60LL);        // {1, 2, 3, 4, 5, 6, 10, 12, 15, 20, 30, 60}
long long d_cnt = count_divisors(60LL); // 12
long long d_sum = sum_divisors(60LL);   // 168
long long phi = euler_phi(60LL);        // 16 (互いに素な正整数の個数)

// 3. 線形篩 / osa_k法 (クエリが多数ある場合に前計算 O(N))
PrimeSieve sieve(1000000);
bool is_p = sieve.is_prime(97); // O(1)
int spf = sieve.min_factor(91); // 7 (最小素因数)
auto f = sieve.prime_factorize(60); // O(log X) -> {{2, 2}, {3, 1}, {5, 1}}
auto div_fast = sieve.divisors(60); // 約数列挙
int mu = sieve.moebius(30);         // -1 (メビウス関数)

// 4. 区間篩 (10^12 以下の区間 [L, R) の素数列挙)
auto range_primes = segmented_sieve(10, 30); // {11, 13, 17, 19, 23, 29}
```

<details>
<summary><b>ソースコードを展開 (Prime.hpp)</b></summary>

```cpp
#pragma once
#include <algorithm>
#include <cassert>
#include <chrono>
#include <cstdint>
#include <iostream>
#include <numeric>
#include <random>
#include <utility>
#include <vector>

using namespace std;

namespace prime_internal {

inline uint64_t mul_mod(uint64_t a, uint64_t b, uint64_t mod) {
  return (uint64_t)((__uint128_t)a * b % mod);
}

inline uint64_t pow_mod(uint64_t a, uint64_t b, uint64_t mod) {
  uint64_t res = 1 % mod;
  a %= mod;
  while (b > 0) {
    if (b & 1)
      res = mul_mod(res, a, mod);
    a = mul_mod(a, a, mod);
    b >>= 1;
  }
  return res;
}

inline uint64_t gcd_u64(uint64_t a, uint64_t b) {
  while (b) {
    a %= b;
    swap(a, b);
  }
  return a;
}

inline uint64_t find_factor(uint64_t n);
inline void factorize_rec(uint64_t n, vector<uint64_t> &res);

} // namespace prime_internal

inline bool is_prime(uint64_t n) {
  if (n <= 1) return false;
  if (n == 2 || n == 3 || n == 5 || n == 7) return true;
  if (n % 2 == 0 || n % 3 == 0 || n % 5 == 0 || n % 7 == 0) return false;
  if (n < 121) return true;

  uint64_t d = n - 1;
  int s = 0;
  while ((d & 1) == 0) {
    d >>= 1;
    s++;
  }

  static const uint64_t bases[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
  for (uint64_t a : bases) {
    if (n <= a) break;
    uint64_t x = prime_internal::pow_mod(a, d, n);
    if (x == 1 || x == n - 1) continue;
    bool composite = true;
    for (int r = 1; r < s; r++) {
      x = prime_internal::mul_mod(x, x, n);
      if (x == n - 1) {
        composite = false;
        break;
      }
    }
    if (composite) return false;
  }
  return true;
}

inline bool is_prime(long long n) {
  if (n <= 1) return false;
  return is_prime((uint64_t)n);
}

namespace prime_internal {

inline uint64_t find_factor(uint64_t n) {
  if (n % 2 == 0) return 2;
  if (is_prime(n)) return n;

  static mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
  uniform_int_distribution<uint64_t> dist_c(1, n - 1);
  uniform_int_distribution<uint64_t> dist_x(2, n - 1);

  while (true) {
    uint64_t c = dist_c(rng);
    uint64_t x = dist_x(rng);
    uint64_t y = x;
    uint64_t d = 1;

    auto f = [&](uint64_t v) { return (mul_mod(v, v, n) + c) % n; };

    while (d == 1) {
      x = f(x);
      y = f(f(y));
      d = gcd_u64((x > y ? x - y : y - x), n);
    }
    if (d != n) return d;
  }
}

inline void factorize_rec(uint64_t n, vector<uint64_t> &res) {
  if (n <= 1) return;
  if (is_prime(n)) {
    res.push_back(n);
    return;
  }
  uint64_t factor = find_factor(n);
  factorize_rec(factor, res);
  factorize_rec(n / factor, res);
}

} // namespace prime_internal

inline vector<long long> factorize(long long n) {
  if (n <= 1) return {};
  vector<uint64_t> res_u64;
  prime_internal::factorize_rec((uint64_t)n, res_u64);
  sort(res_u64.begin(), res_u64.end());
  return vector<long long>(res_u64.begin(), res_u64.end());
}

inline vector<pair<long long, int>> prime_factorize(long long n) {
  auto factors = factorize(n);
  vector<pair<long long, int>> res;
  for (long long p : factors) {
    if (res.empty() || res.back().first != p) {
      res.emplace_back(p, 1);
    } else {
      res.back().second++;
    }
  }
  return res;
}

inline vector<long long> divisors(long long n) {
  if (n <= 0) return {};
  auto pairs = prime_factorize(n);
  vector<long long> res = {1};
  for (const auto &[p, exp] : pairs) {
    int sz = res.size();
    long long mult = 1;
    for (int i = 0; i < exp; i++) {
      mult *= p;
      for (int j = 0; j < sz; j++) {
        res.push_back(res[j] * mult);
      }
    }
  }
  sort(res.begin(), res.end());
  return res;
}

inline long long count_divisors(long long n) {
  if (n <= 0) return 0;
  auto pairs = prime_factorize(n);
  long long ans = 1;
  for (const auto &[p, exp] : pairs) ans *= (exp + 1);
  return ans;
}

inline long long sum_divisors(long long n) {
  if (n <= 0) return 0;
  auto pairs = prime_factorize(n);
  long long ans = 1;
  for (const auto &[p, exp] : pairs) {
    long long cur = 1, mult = 1;
    for (int i = 0; i < exp; i++) {
      mult *= p;
      cur += mult;
    }
    ans *= cur;
  }
  return ans;
}

inline long long euler_phi(long long n) {
  if (n <= 0) return 0;
  auto pairs = prime_factorize(n);
  long long ans = n;
  for (const auto &[p, exp] : pairs) ans -= ans / p;
  return ans;
}

struct PrimeSieve {
  int n;
  vector<int> min_factor_table;
  vector<int> primes;

  PrimeSieve() : n(0) {}
  explicit PrimeSieve(int n) : n(n), min_factor_table(n + 1, 0) {
    for (int i = 2; i <= n; i++) {
      if (min_factor_table[i] == 0) {
        min_factor_table[i] = i;
        primes.push_back(i);
      }
      for (int p : primes) {
        if (p > min_factor_table[i] || (long long)i * p > n) break;
        min_factor_table[i * p] = p;
      }
    }
  }

  bool is_prime(int x) const {
    assert(1 <= x && x <= n);
    return min_factor_table[x] == x;
  }

  int min_factor(int x) const {
    assert(1 <= x && x <= n);
    return (x == 1 ? 1 : min_factor_table[x]);
  }

  vector<int> factorize(int x) const {
    assert(1 <= x && x <= n);
    vector<int> res;
    while (x > 1) {
      res.push_back(min_factor_table[x]);
      x /= min_factor_table[x];
    }
    return res;
  }

  vector<pair<int, int>> prime_factorize(int x) const {
    auto f = factorize(x);
    vector<pair<int, int>> res;
    for (int p : f) {
      if (res.empty() || res.back().first != p) {
        res.emplace_back(p, 1);
      } else {
        res.back().second++;
      }
    }
    return res;
  }

  vector<int> divisors(int x) const {
    assert(1 <= x && x <= n);
    auto pairs = prime_factorize(x);
    vector<int> res = {1};
    for (const auto &[p, exp] : pairs) {
      int sz = res.size();
      int mult = 1;
      for (int i = 0; i < exp; i++) {
        mult *= p;
        for (int j = 0; j < sz; j++) {
          res.push_back(res[j] * mult);
        }
      }
    }
    sort(res.begin(), res.end());
    return res;
  }

  int count_divisors(int x) const {
    auto pairs = prime_factorize(x);
    int ans = 1;
    for (const auto &[p, exp] : pairs) ans *= (exp + 1);
    return ans;
  }

  long long sum_divisors(int x) const {
    auto pairs = prime_factorize(x);
    long long ans = 1;
    for (const auto &[p, exp] : pairs) {
      long long cur = 1, mult = 1;
      for (int i = 0; i < exp; i++) {
        mult *= p;
        cur += mult;
      }
      ans *= cur;
    }
    return ans;
  }

  int euler_phi(int x) const {
    assert(1 <= x && x <= n);
    auto pairs = prime_factorize(x);
    int ans = x;
    for (const auto &[p, exp] : pairs) ans -= ans / p;
    return ans;
  }

  int moebius(int x) const {
    assert(1 <= x && x <= n);
    int mu = 1;
    while (x > 1) {
      int p = min_factor_table[x];
      x /= p;
      if (x % p == 0) return 0;
      mu = -mu;
    }
    return mu;
  }
};

inline vector<long long> segmented_sieve(long long L, long long R) {
  if (L < 2) L = 2;
  if (L >= R) return {};

  long long sqrt_R = 1;
  while ((sqrt_R + 1) * (sqrt_R + 1) < R) sqrt_R++;

  vector<bool> is_prime_small(sqrt_R + 1, true);
  vector<long long> small_primes;
  for (long long i = 2; i <= sqrt_R; i++) {
    if (is_prime_small[i]) {
      small_primes.push_back(i);
      for (long long j = i * i; j <= sqrt_R; j += i) {
        is_prime_small[j] = false;
      }
    }
  }

  vector<bool> is_prime_range(R - L, true);
  for (long long p : small_primes) {
    long long start = ((L + p - 1) / p) * p;
    if (start < p * p) start = p * p;
    for (long long j = start; j < R; j += p) {
      is_prime_range[j - L] = false;
    }
  }

  vector<long long> primes;
  for (long long i = 0; i < R - L; i++) {
    if (is_prime_range[i]) primes.push_back(L + i);
  }
  return primes;
}
```

</details>

---

#### OsakSieve (osa_k法・最小素因数SPF高速素因数分解)
最小素因数 (SPF) テーブル `min_factor` を線形篩 $O(N)$ で前計算し、素数判定・素因数分解 `{素数, 指数}`・重複なし素因数リスト・約数列挙・約数個数/総和・オイラーの $\varphi$ 関数・メビウス関数を高速（$O(\log X)$）に計算する構造体です。
- **ファイル**: `mylib/OsakSieve.hpp`
- **計算量**: 前計算 $O(N)$、素因数分解クエリ $O(\log X)$

```cpp
#include "mylib/OsakSieve.hpp"

OsakSieve sieve(1000000);
bool p = sieve.is_prime(97);        // true
auto fac = sieve.factorize(72);     // {{2, 3}, {3, 2}}
auto pf = sieve.prime_factors(72);  // {2, 3}
auto divs = sieve.divisors(72);     // {1, 2, 3, ..., 72}
```

<details>
<summary><b>ソースコードを展開 (OsakSieve.hpp)</b></summary>

```cpp
#pragma once
#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>

using namespace std;

// ============================================================================
// osa_k法 (最小素因数 SPF による高速素因数分解・約数列挙)
// ============================================================================
// ・前計算 O(N) の線形篩で最小素因数 (SPF) テーブル min_factor[x] を構築し、
//   クエリごとの素因数分解を O(log X) で行う。
// ・x <= max_val の範囲で素数判定・素因数分解 {素数, 指数}・約数列挙・
//   約数個数/総和・オイラーの phi 関数・メビウス関数を提供。
//
// 使用例:
//   OsakSieve sieve(1000000);
//   bool p = sieve.is_prime(998244353 <= 1000000 ? 97 : 2);
//   auto fac = sieve.factorize(72);      // {{2, 3}, {3, 2}}
//   auto pf  = sieve.prime_factors(72);  // {2, 3}
//   auto div = sieve.divisors(72);       // {1, 2, 3, 4, 6, 8, 9, 12, 18, 24, 36, 72}
// ============================================================================

struct OsakSieve {
  int max_val;
  vector<int> min_factor;
  vector<int> primes;

  OsakSieve() : max_val(0), min_factor(1, 0) {}
  explicit OsakSieve(int n) : max_val(n), min_factor(n + 1, 0) {
    assert(n >= 0);
    if (n >= 1)
      min_factor[1] = 1;
    // 線形篩 O(N) で最小素因数を計算
    for (int i = 2; i <= n; ++i) {
      if (min_factor[i] == 0) {
        min_factor[i] = i;
        primes.push_back(i);
      }
      for (int p : primes) {
        if (p > min_factor[i] || (long long)i * p > n)
          break;
        min_factor[i * p] = p;
      }
    }
  }

  // 素数判定 (x <= max_val) O(1)
  bool is_prime(int x) const {
    if (x < 2 || x > max_val)
      return false;
    return min_factor[x] == x;
  }

  // 最小素因数 (SPF) を取得 O(1)
  int spf(int x) const {
    assert(1 <= x && x <= max_val);
    return min_factor[x];
  }

  // 素因数分解: {素因数, 指数} の昇順リスト O(log x)
  vector<pair<int, int>> factorize(int x) const {
    assert(1 <= x && x <= max_val);
    vector<pair<int, int>> res;
    while (x > 1) {
      int p = min_factor[x];
      int exp = 0;
      while (min_factor[x] == p) {
        x /= p;
        exp++;
      }
      res.push_back({p, exp});
    }
    return res;
  }

  // 素因数列 (重複あり昇順) O(log x)
  vector<int> factorize_list(int x) const {
    assert(1 <= x && x <= max_val);
    vector<int> res;
    while (x > 1) {
      res.push_back(min_factor[x]);
      x /= min_factor[x];
    }
    return res;
  }

  // 素因数のみのリスト (重複なし昇順) O(log x)
  vector<int> prime_factors(int x) const {
    assert(1 <= x && x <= max_val);
    vector<int> res;
    while (x > 1) {
      int p = min_factor[x];
      res.push_back(p);
      while (x % p == 0)
        x /= p;
    }
    return res;
  }

  // 約数列挙 (昇順ソート済み)
  vector<int> divisors(int x) const {
    assert(1 <= x && x <= max_val);
    auto factors = factorize(x);
    vector<int> divs = {1};
    for (auto [p, exp] : factors) {
      int sz = (int)divs.size();
      int cur = 1;
      for (int i = 0; i < exp; ++i) {
        cur *= p;
        for (int j = 0; j < sz; ++j) {
          divs.push_back(divs[j] * cur);
        }
      }
    }
    sort(divs.begin(), divs.end());
    return divs;
  }

  // 約数の個数 d(x) O(log x)
  int count_divisors(int x) const {
    auto factors = factorize(x);
    int ans = 1;
    for (auto [p, exp] : factors) {
      (void)p;
      ans *= (exp + 1);
    }
    return ans;
  }

  // 約数の総和 sigma(x) O(log x)
  long long sum_divisors(int x) const {
    auto factors = factorize(x);
    long long ans = 1;
    for (auto [p, exp] : factors) {
      long long cur = 1, mult = 1;
      for (int i = 0; i < exp; ++i) {
        mult *= p;
        cur += mult;
      }
      ans *= cur;
    }
    return ans;
  }

  // オイラーのトーシェント関数 phi(x) O(log x)
  int euler_phi(int x) const {
    assert(1 <= x && x <= max_val);
    int ans = x;
    while (x > 1) {
      int p = min_factor[x];
      ans -= ans / p;
      while (x % p == 0)
        x /= p;
    }
    return ans;
  }

  // メビウス関数 mu(x) O(log x)
  int moebius(int x) const {
    assert(1 <= x && x <= max_val);
    int mu = 1;
    while (x > 1) {
      int p = min_factor[x];
      x /= p;
      if (x % p == 0)
        return 0;
      mu = -mu;
    }
    return mu;
  }
};
```

</details>
---

#### BiCoef (二項係数・順列・重複組合せ)
階乗およびその逆元テーブルを $O(N)$ で前計算し、順列 $nPr$、組合せ $nCr$、重複組合せ $nHr$ を $O(1)$ で算出します。ACL の `modint` と完全互換です。
- **ファイル**: `mylib/BiCoef.hpp`
- **計算量**: 初期化 $O(N)$、各計算クエリ $O(1)$

```cpp
#include <atcoder/modint>
#include "mylib/BiCoef.hpp"

using mint = atcoder::modint998244353;

BiCoef<mint> bc(2000000); // 2*10^6 までのテーブル構築
mint c = bc.C(100, 5);    // 100 C 5
mint p = bc.P(10, 3);     // 10 P 3
mint h = bc.H(5, 3);      // 5 H 3
mint f = bc.fact(10);     // 10!
```

<details>
<summary><b>ソースコードを展開 (BiCoef.hpp)</b></summary>

```cpp
#pragma once
#include <bits/stdc++.h>

using namespace std;

// 順列・組合せを計算するライブラリ
template <class mint> struct BiCoef {
  vector<mint> fact_, inv_fact_;

  // デフォルトコンストラクタ
  BiCoef() {}

  // コンストラクタで n までの階乗とその逆元を事前計算 (計算量: O(n))
  BiCoef(int n) { init(n); }

  // 初期化・再構築
  void init(int n) {
    if (n < 0) return;
    fact_.assign(n + 1, 1);
    inv_fact_.assign(n + 1, 1);
    for (int i = 1; i <= n; i++) {
      fact_[i] = fact_[i - 1] * i;
    }
    // ACLのmodintは .inv() メソッドを持つのでそのまま呼べる
    inv_fact_[n] = fact_[n].inv();
    // 逆元の計算は後ろからやると高速 (O(1)回の逆元計算で済む)
    for (int i = n; i > 0; i--) {
      inv_fact_[i - 1] = inv_fact_[i] * i;
    }
  }

  // 階乗 n!
  mint fact(int n) const {
    if (n < 0 || n >= (int)fact_.size())
      return 0;
    return fact_[n];
  }

  // 階乗の逆元 1 / n!
  mint inv_fact(int n) const {
    if (n < 0 || n >= (int)inv_fact_.size())
      return 0;
    return inv_fact_[n];
  }

  // 順列 nPr
  mint P(int n, int r) const {
    if (n < 0 || n < r || r < 0 || n >= (int)fact_.size())
      return 0;
    return fact_[n] * inv_fact_[n - r];
  }

  // 組合せ nCr
  mint C(int n, int r) const {
    if (n < 0 || n < r || r < 0 || n >= (int)fact_.size())
      return 0;
    return fact_[n] * inv_fact_[r] * inv_fact_[n - r];
  }

  // 重複組合せ nHr (n種類の中から重複を許してr個選ぶ)
  mint H(int n, int r) const {
    if (n < 0 || r < 0)
      return 0;
    if (n == 0 && r == 0)
      return 1;
    return C(n + r - 1, r);
  }
};
```

</details>

---

#### Matrix (半環対応汎用行列累乗)
通常の体上の行列演算（四則演算）だけでなく、トロピカル半環（$(\min, +)$ 最短経路DPや $(\max, +)$ 最長経路DP）、ブール半環（推移閉包・到達可能性）、XOR-AND 半環に対応した汎用行列クラスです。
- **ファイル**: `mylib/Matrix.hpp`
- **計算量**: 行列積 $O(K^3)$、行列累乗 $O(K^3 \log N)$

```cpp
#include "mylib/Matrix.hpp"

// 1. 通常の行列累乗 (例: フィボナッチ数列、DPの遷移高速化)
Matrix<mint> mat(2, 2);
mat[0][0] = 1; mat[0][1] = 1;
mat[1][0] = 1; mat[1][1] = 0;
Matrix<mint> mat_n = mat.pow(N);

// 2. トロピカル半環 (min, +) : 頂点間最短路・辺固定数ステップDP
const long long INF = 2e18;
using Tropical = MinPlusSemiring<long long, INF>;
Matrix<long long, Tropical> dist_mat(n, n, INF);
dist_mat[u][v] = cost;
auto res_k_steps = dist_mat.pow(K);
```

<details>
<summary><b>ソースコードを展開 (Matrix.hpp)</b></summary>

```cpp
#pragma once
#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

using namespace std;

// --- 半環構造の定義 ---

// 通常の四則演算（modint や通常の整数・小数向け）
template <typename T> struct StandardSemiring {
  static T zero() { return T(0); }
  static T one() { return T(1); }
  static T add(const T &a, const T &b) { return a + b; }
  static T mul(const T &a, const T &b) { return a * b; }
  static bool is_zero(const T &a) { return a == zero(); }
};

// トロピカル半環 (min, +) : 最短経路・最小コストDP用
template <typename T, T INF> struct MinPlusSemiring {
  static T zero() { return INF; } // 加法の単位元
  static T one() { return T(0); } // 乗法の単位元
  static T add(const T &a, const T &b) { return min(a, b); }
  static T mul(const T &a, const T &b) {
    if (a == INF || b == INF)
      return INF;
    return a + b;
  }
  static bool is_zero(const T &a) { return a == INF; }
};

// トロピカル半環 (max, +) : 最長経路・最大スコアDP用
template <typename T, T NEG_INF> struct MaxPlusSemiring {
  static T zero() { return NEG_INF; }
  static T one() { return T(0); }
  static T add(const T &a, const T &b) { return max(a, b); }
  static T mul(const T &a, const T &b) {
    if (a == NEG_INF || b == NEG_INF)
      return NEG_INF;
    return a + b;
  }
  static bool is_zero(const T &a) { return a == NEG_INF; }
};

// ブール半環 (OR, AND) : グラフの到達可能性・推移閉包用
struct BooleanSemiring {
  static bool zero() { return false; }
  static bool one() { return true; }
  static bool add(const bool &a, const bool &b) { return a || b; }
  static bool mul(const bool &a, const bool &b) { return a && b; }
  static bool is_zero(const bool &a) { return !a; }
};

// 1. スカラー向け (各要素が 0 または 1 の GF(2) 上の線形代数)
template <typename T = int> struct XorAndSemiring {
  static T zero() { return T(0); }
  static T one() { return T(1); }
  static T add(const T &a, const T &b) { return a ^ b; }
  static T mul(const T &a, const T &b) { return a & b; }
  static bool is_zero(const T &a) { return a == T(0); }
};

// 2. ビット並列向け (unsigned long long 等で全ビット独立に並列計算)
template <typename T = unsigned long long> struct BitwiseXorAndSemiring {
  static T zero() { return T(0); }
  static T one() { return ~T(0); } // 全ビットが 1 (AND の単位元)
  static T add(const T &a, const T &b) { return a ^ b; }
  static T mul(const T &a, const T &b) { return a & b; }
  static bool is_zero(const T &a) { return a == T(0); }
};

// --- 行列クラス ---

template <typename T, typename Semiring = StandardSemiring<T>> struct Matrix {
  int h, w;
  vector<vector<T>> mat;

  Matrix() : h(0), w(0) {}
  Matrix(int h, int w, T val = Semiring::zero())
      : h(h), w(w), mat(h, vector<T>(w, val)) {}
  Matrix(const vector<vector<T>> &d)
      : h(d.size()), w(d.empty() ? 0 : d[0].size()), mat(d) {}

  static Matrix identity(int n) {
    Matrix res(n, n, Semiring::zero());
    for (int i = 0; i < n; ++i)
      res[i][i] = Semiring::one();
    return res;
  }

  const vector<T> &operator[](int i) const { return mat[i]; }
  vector<T> &operator[](int i) { return mat[i]; }

  // 行列積 (i -> k -> j 最適化 & ゼロ元スキップ)
  Matrix operator*(const Matrix &r) const {
    assert(w == r.h);
    Matrix res(h, r.w, Semiring::zero());
    for (int i = 0; i < h; ++i) {
      for (int k = 0; k < w; ++k) {
        if (Semiring::is_zero(mat[i][k]))
          continue;
        for (int j = 0; j < r.w; ++j) {
          res.mat[i][j] = Semiring::add(res.mat[i][j],
                                        Semiring::mul(mat[i][k], r.mat[k][j]));
        }
      }
    }
    return res;
  }

  Matrix &operator*=(const Matrix &r) { return *this = *this * r; }

  // 行列累乗 (繰り返し二乗法)
  Matrix pow(long long k) const {
    assert(h == w && k >= 0);
    Matrix res = Matrix::identity(h);
    Matrix a = *this;
    while (k > 0) {
      if (k & 1)
        res *= a;
      a *= a;
      k >>= 1;
    }
    return res;
  }

  // 行列 × ベクトル
  vector<T> operator*(const vector<T> &v) const {
    assert(w == (int)v.size());
    vector<T> res(h, Semiring::zero());
    for (int i = 0; i < h; ++i) {
      for (int j = 0; j < w; ++j) {
        if (Semiring::is_zero(mat[i][j]) || Semiring::is_zero(v[j]))
          continue;
        res[i] = Semiring::add(res[i], Semiring::mul(mat[i][j], v[j]));
      }
    }
    return res;
  }
};
```

</details>

---

#### FPS (形式的冪級数・高速NTT / 疎FPS / Bostan-Mori)
`std::vector<mint>` を継承した単一ヘッダの高速形式的冪級数ライブラリです。`atcoder::modint998244353` などの NTT-friendly 静的 modint では自前 Radix-4 NTT + DFT 再利用 Newton 法で高速動作し、`10^9+7` や動的 `atcoder::modint` には 3-mod NTT + Garner 法で自動対応します。
- **ファイル**: `mylib/FPS.hpp`
- **主な機能・計算量**:
  - 乗算 `*`・多項式除算 `divmod` (`/`, `%`)・逆元 `inv`・`log`・`exp`・`pow`・平方根 `sqrt`（Tonelli-Shanks 込み）: $O(N \log N)$
  - 疎な多項式向け高速メソッド（`mul_sparse`, `div_sparse`, `inv_sparse`, `log_sparse`, `exp_sparse`, `pow_sparse`）: $O(NK)$（通常版も $K \le 32$ なら自動分岐）
  - Bostan-Mori 法 `FPS<mint>::bostan_mori(P, Q, K)`: $[x^K] P(x)/Q(x)$ を $O(|Q| \log |Q| \log K)$ で取得
  - 全積 `FPS<mint>::prod_all(fs)`: 次数昇順マージによる $\prod f_i$ を $O(S \log^2 S)$ で計算

```cpp
#include <atcoder/modint>
#include "mylib/FPS.hpp"

using mint = atcoder::modint998244353;

FPS<mint> f = {1, 2, 3, 4};
FPS<mint> inv_f = f.inv(N);        // 1 / f(x) mod x^N
FPS<mint> log_f = f.log(N);        // log(f(x)) mod x^N (f[0] == 1)
FPS<mint> f0 = {0, 1, 2};
FPS<mint> exp_f = f0.exp(N);       // exp(f0(x)) mod x^N (f0[0] == 0)
FPS<mint> pow_f = f.pow(K, N);     // f(x)^K mod x^N
FPS<mint> sq_f  = f.sqrt(N);       // sqrt(f(x)) mod x^N (解なしは空)

// 線形漸化式 [x^K] (P(x) / Q(x)) (例: フィボナッチ F_K)
FPS<mint> P = {0, 1}, Q = {1, mint(-1), mint(-1)};
mint fk = FPS<mint>::bostan_mori(P, Q, K);
```

<details>
<summary><b>ソースコードを展開 (FPS.hpp)</b></summary>

```cpp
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
  FPS inv_ntt_fast(int n) const {
    constexpr uint32_t g_root = primitive_root_of(static_cast<uint32_t>(mint::mod()));
    using Core = NttCore<mint, g_root>;

    FPS ret = {(*this)[0].inv()};
    for (int m = 1; m < n; m <<= 1) {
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
      int nxt = std::min(n2, n);
      ret.resize(nxt);
      for (int i = m; i < nxt; ++i) ret[i] = f[i] * coeff;
    }
    return ret;
  }

  // inv 同時更新による高速 Newton 法 exp (NTT-friendly mod 専用)
  FPS exp_ntt_fast(int n) const {
    constexpr uint32_t g_root = primitive_root_of(static_cast<uint32_t>(mint::mod()));
    using Core = NttCore<mint, g_root>;

    if (n == 0) return {};
    if (n == 1) return {mint(1)};

    ensure_inv_table(n - 1);
    FPS b = {mint(1), (this->size() > 1 ? (*this)[1] : mint(0))};
    if (n == 2) return b;

    FPS c = {mint(1)};
    std::vector<mint> z1, z2;

    for (int m = 2; m < n; m <<= 1) {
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
      int next_n = std::min(n2, n);
      z1.assign(n2, mint(0));
      for (int i = 0; i < m; ++i) z1[i] = c[i];
      w.resize(n2, mint(0));
      Core::butterfly(z1);
      Core::butterfly(w);
      for (int i = 0; i < n2; ++i) w[i] *= z1[i];
      Core::butterfly_inv(w);

      mint inv_n2 = mint(static_cast<uint64_t>(n2)).inv();
      std::vector<mint> u(n2);
      for (int i = 0; i < next_n - m; ++i) {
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

      b.resize(next_n);
      for (int i = m; i < next_n; ++i) b[i] = bu[i - m] * inv_n2;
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

  // 先頭 n 項 (x^0 .. x^{n-1}) のみに切り詰める / 0 埋め拡張する
  FPS pre(int n) const {
    assert(n >= 0);
    FPS res = *this;
    res.resize(n);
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

  // 疎な多項式との積 mod x^n (非ゼロ項数 K に対し O(n K))
  FPS mul_sparse(const FPS &g, int n = -1) const {
    if (n == -1) n = static_cast<int>(this->size()) + static_cast<int>(g.size()) - 1;
    if (n <= 0 || this->empty() || g.empty()) return {};
    int nz_f = count_nonzero(n, static_cast<int>(g.size()) + 1);
    int nz_g = g.count_nonzero(n, static_cast<int>(this->size()) + 1);
    if (nz_f < nz_g) {
      auto terms = collect_nonzero(n);
      FPS res(n, mint(0));
      int ub = static_cast<int>(g.size());
      for (const auto &[d, c] : terms) {
        int lim = std::min(ub, n - d);
        for (int i = 0; i < lim; ++i) res[i + d] += g[i] * c;
      }
      return res;
    } else {
      auto terms = g.collect_nonzero(n);
      FPS res(n, mint(0));
      int ub = static_cast<int>(this->size());
      for (const auto &[d, c] : terms) {
        int lim = std::min(ub, n - d);
        for (int i = 0; i < lim; ++i) res[i + d] += (*this)[i] * c;
      }
      return res;
    }
  }

  // べき級数の除算 f(x) / g(x) mod x^n (g 側の非ゼロ項数 K に対し O(n K))
  FPS div_sparse(const FPS &g, int n = -1) const {
    if (n == -1) n = static_cast<int>(this->size());
    if (n <= 0) return {};
    assert(!g.empty() && g[0] != 0);
    auto terms = g.collect_nonzero(n);
    mint ig0 = g[0].inv();
    FPS res(n, mint(0));
    for (int i = 0; i < n; ++i) {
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

  // 疎な多項式の逆元 1 / f(x) mod x^n (非ゼロ項数 K に対し O(n K))
  FPS inv_sparse(int n = -1) const {
    if (n == -1) n = static_cast<int>(this->size());
    if (n <= 0) return {};
    assert(!this->empty() && (*this)[0] != 0);
    auto terms = collect_nonzero(n);
    mint ig0 = (*this)[0].inv();
    FPS res(n, mint(0));
    res[0] = ig0;
    for (int i = 1; i < n; ++i) {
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

  // 疎な多項式の対数 log(f(x)) mod x^n (f[0] == 1, O(n K))
  FPS log_sparse(int n = -1) const {
    if (n == -1) n = static_cast<int>(this->size());
    if (n <= 0) return {};
    assert(!this->empty() && (*this)[0] == 1);
    if (n == 1) return {mint(0)};
    return diff().pre(n - 1).div_sparse(*this, n - 1).integral();
  }

  // 疎な多項式の指数 exp(f(x)) mod x^n (f[0] == 0, O(n K))
  FPS exp_sparse(int n = -1) const {
    if (n == -1) n = static_cast<int>(this->size());
    if (n <= 0) return {};
    assert(this->empty() || (*this)[0] == 0);
    if (n == 1) return {mint(1)};
    ensure_inv_table(n - 1);
    auto raw = collect_nonzero(n);
    std::vector<std::pair<int, mint>> d_terms;
    d_terms.reserve(raw.size());
    for (const auto &[d, c] : raw) {
      if (d > 0) d_terms.emplace_back(d, c * mint(d));
    }
    FPS res(n, mint(0));
    res[0] = 1;
    for (int i = 1; i < n; ++i) {
      mint s = 0;
      for (const auto &[d, dc] : d_terms) {
        if (d > i) break;
        s += dc * res[i - d];
      }
      res[i] = s * inv_small(i);
    }
    return res;
  }

  // 疎な多項式の k 乗 f(x)^k mod x^n (O(n K))
  FPS pow_sparse(long long k, int n = -1) const {
    assert(k >= 0);
    if (n == -1) n = static_cast<int>(this->size());
    if (n <= 0) return {};
    if (k == 0) {
      FPS res(n, mint(0));
      res[0] = 1;
      return res;
    }
    int zero = 0;
    while (zero < static_cast<int>(this->size()) && (*this)[zero] == 0) ++zero;
    if (zero == static_cast<int>(this->size())) return FPS(n, mint(0));
    if (zero > 0 && k > (n - 1) / zero) return FPS(n, mint(0));

    int shift = static_cast<int>(zero * k);
    int rem_n = n - shift;
    FPS f = (*this) >> zero;
    mint c0 = f[0];
    mint ic0 = c0.inv();
    auto raw = f.collect_nonzero(rem_n);
    std::vector<std::pair<int, mint>> terms;
    terms.reserve(raw.size());
    for (const auto &[d, c] : raw) {
      if (d > 0) terms.emplace_back(d, c * ic0);
    }

    ensure_inv_table(rem_n - 1);
    mint mk(k);
    FPS g(rem_n, mint(0));
    g[0] = 1;
    for (int i = 1; i < rem_n; ++i) {
      mint s = 0;
      for (const auto &[d, nc] : terms) {
        if (d > i) break;
        s += nc * g[i - d] * (mk * mint(d) - mint(i - d));
      }
      g[i] = s * inv_small(i);
    }
    mint c0k = c0.pow(static_cast<uint64_t>(k));
    FPS res(n, mint(0));
    for (int i = 0; i < rem_n; ++i) res[i + shift] = g[i] * c0k;
    return res;
  }

  // 乗法的逆元 1 / f(x) mod x^n (f[0] != 0)
  FPS inv(int n = -1) const {
    if (n == -1) n = static_cast<int>(this->size());
    if (n <= 0) return {};
    assert(!this->empty() && (*this)[0] != 0);
    if (n >= 64 && n <= 1000000 && count_nonzero(n, 32) <= 32) {
      return inv_sparse(n);
    }
    if constexpr (is_ntt_friendly_mint<mint>::value) {
      return inv_ntt_fast(n);
    } else {
      FPS ret = {(*this)[0].inv()};
      for (int m = 1; m < n; m <<= 1) {
        int n2 = std::min(m << 1, n);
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

  // 対数 log(f(x)) mod x^n (f[0] == 1)
  FPS log(int n = -1) const {
    if (n == -1) n = static_cast<int>(this->size());
    if (n <= 0) return {};
    assert(!this->empty() && (*this)[0] == 1);
    if (n == 1) return {mint(0)};
    if (n >= 64 && n <= 1000000 && count_nonzero(n, 32) <= 32) {
      return log_sparse(n);
    }
    return (diff().pre(n - 1) * inv(n - 1)).pre(n - 1).integral();
  }

  // 指数 exp(f(x)) mod x^n (f[0] == 0)
  FPS exp(int n = -1) const {
    if (n == -1) n = static_cast<int>(this->size());
    if (n <= 0) return {};
    assert(this->empty() || (*this)[0] == 0);
    if (n == 1) return {mint(1)};
    if (n >= 64 && n <= 1000000 && count_nonzero(n, 32) <= 32) {
      return exp_sparse(n);
    }
    if constexpr (is_ntt_friendly_mint<mint>::value) {
      return exp_ntt_fast(n);
    } else {
      FPS b = {mint(1)};
      for (int m = 1; m < n; m <<= 1) {
        int n2 = std::min(m << 1, n);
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

  // k 乗 f(x)^k mod x^n (k >= 0)
  FPS pow(long long k, int n = -1) const {
    assert(k >= 0);
    if (n == -1) n = static_cast<int>(this->size());
    if (n <= 0) return {};
    if (k == 0) {
      FPS res(n, mint(0));
      res[0] = 1;
      return res;
    }
    int zero = 0;
    while (zero < static_cast<int>(this->size()) && (*this)[zero] == 0) ++zero;
    if (zero == static_cast<int>(this->size())) return FPS(n, mint(0));
    if (zero > 0 && k > (n - 1) / zero) return FPS(n, mint(0));

    int shift = static_cast<int>(zero * k);
    int rem_n = n - shift;
    if (rem_n >= 64 && rem_n <= 1000000 && count_nonzero(zero + rem_n, 32) <= 32) {
      return pow_sparse(k, n);
    }

    FPS f = ((*this) >> zero).pre(rem_n);
    mint c0 = f[0];
    FPS g = ((f * c0.inv()).log(rem_n) * mint(k)).exp(rem_n) * c0.pow(static_cast<uint64_t>(k));
    FPS res(n, mint(0));
    for (int i = 0; i < rem_n; ++i) res[i + shift] = g[i];
    return res;
  }

  // 平方根 sqrt(f(x)) mod x^n (存在しない場合は空 vector を返す)
  FPS sqrt(int n = -1) const {
    if (n == -1) n = static_cast<int>(this->size());
    if (n <= 0) return {};
    int zero = 0;
    while (zero < static_cast<int>(this->size()) && (*this)[zero] == 0) ++zero;
    if (zero == static_cast<int>(this->size())) return FPS(n, mint(0));
    if (zero >= n) return FPS(n, mint(0));
    if (zero & 1) return {};

    auto [ok, r0] = mod_sqrt((*this)[zero]);
    if (!ok) return {};

    int shift = zero >> 1;
    int rem_n = n - shift;
    FPS f = (*this) >> zero;
    FPS h = {r0};
    mint inv2 = mint(2).inv();
    for (int m = 1; m < rem_n; m <<= 1) {
      int n2 = std::min(m << 1, rem_n);
      FPS q = (f.pre(n2) * h.inv(n2)).pre(n2);
      h.resize(n2);
      for (int i = 0; i < n2; ++i) h[i] = (h[i] + q[i]) * inv2;
    }
    FPS res(n, mint(0));
    for (int i = 0; i < rem_n; ++i) res[i + shift] = h[i];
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
```

</details>

#### MinPlusConvolution (凸数列の (min, +) 畳み込み・SMAWK)
下に凸な数列（$a_{i+1} - a_i \le a_{i+2} - a_{i+1}$）に関する $(\min, +)$ 畳み込みライブラリです。
- **ファイル**: `mylib/MinPlusConvolution.hpp`
- **主な機能**:
  - `convex_convex(a, b)`: 凸 × 凸の $(\min, +)$ 畳み込みを $O(N + M)$（Minkowski sum）で計算
  - `convex_arbitrary(a, b)` / `arbitrary_convex(a, b)`: 凸 × 任意の $(\min, +)$ 畳み込みを **SMAWK** により完全線形 $O(N + M)$ で計算
  - `convolve_all(seqs)`: 複数の凸数列を長さ昇順に一括畳み込み $O((\sum |a_i|)\log K)$
  - 64bit 以下の整数型は内部で `__int128_t` を用いて差分・比較オーバーフローを防止

```cpp
#include "mylib/MinPlusConvolution.hpp"

// 1. 凸 × 凸: O(N + M)
auto c1 = MinPlusConvolution::convex_convex(a, b);

// 2. 凸 × 任意 (SMAWK): O(N + M)
auto c2 = MinPlusConvolution::convex_arbitrary(convex_a, arbitrary_b);
auto c3 = MinPlusConvolution::arbitrary_convex(arbitrary_a, convex_b);

// 3. 複数の凸数列を一括畳み込み: O((sum |a_i|) log K)
auto c4 = MinPlusConvolution::convolve_all(seqs);

// 短縮別名 MPC でも同じように呼べます
auto c5 = MPC::convex_convex(a, b);
```

<details>
<summary><b>ソースコードを展開 (MinPlusConvolution.hpp)</b></summary>

```cpp
#pragma once
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <functional>
#include <queue>
#include <type_traits>
#include <utility>
#include <vector>

// ============================================================================
// Convex (min, +) Convolution (MinPlusConvolution)
// ============================================================================
// - convex_convex(a, b)      : 凸 × 凸 -> O(N + M) (Minkowski sum)
// - convex_arbitrary(a, b)   : 凸 × 任意 -> O(N + M) (SMAWK)
// - arbitrary_convex(a, b)   : 任意 × 凸 -> O(N + M) (SMAWK)
// - convolve_all(seqs)       : 複数の凸数列を一括畳み込み -> O((sum |a_i|) log K)
//
// ※「凸」は下に凸、すなわち隣接差分が広義単調増加:
//     a[i + 1] - a[i] <= a[i + 2] - a[i + 1]
// ※ 整数型 (<= 64bit) の差分・比較演算は __int128_t でオーバーフローを防止。
// ============================================================================

struct MinPlusConvolution {
private:
  template <class T>
  using CalcT = std::conditional_t<std::is_integral_v<T> && sizeof(T) <= 8, __int128_t, T>;

  template <class T> static bool diff_leq(T a0, T a1, T b0, T b1) {
    return static_cast<CalcT<T>>(a1) - static_cast<CalcT<T>>(a0) <=
           static_cast<CalcT<T>>(b1) - static_cast<CalcT<T>>(b0);
  }

  // Returns winning column value in cols for each row in rows.
  // Precondition: rows and cols are strictly increasing, and the implicit matrix is totally monotone.
  template <class Select>
  static std::vector<int> smawk_rec(const std::vector<int> &rows,
                                    const std::vector<int> &cols,
                                    const Select &select) {
    const int m = static_cast<int>(rows.size());
    if (m == 0) return {};

    // Reduce columns so that |st| <= |rows|.
    std::vector<int> st;
    st.reserve(static_cast<std::size_t>(m));
    for (int c : cols) {
      while (!st.empty() && select(rows[st.size() - 1], st.back(), c)) {
        st.pop_back();
      }
      if (static_cast<int>(st.size()) < m) {
        st.push_back(c);
      }
    }

    // Recurse on odd-indexed rows.
    std::vector<int> odd_rows;
    odd_rows.reserve(static_cast<std::size_t>(m / 2));
    for (int i = 1; i < m; i += 2) {
      odd_rows.push_back(rows[i]);
    }
    std::vector<int> odd_ans = smawk_rec(odd_rows, st, select);

    std::vector<int> ans(static_cast<std::size_t>(m));
    for (int i = 1; i < m; i += 2) {
      ans[i] = odd_ans[i / 2];
    }

    // Interpolate even-indexed rows via monotone sweep over st.
    int l = 0;
    const int st_sz = static_cast<int>(st.size());
    for (int i = 0; i < m; i += 2) {
      const int r_val = (i + 1 < m) ? odd_ans[i / 2] : st.back();
      int best = st[l];
      while (l + 1 < st_sz && st[l] < r_val) {
        ++l;
        if (select(rows[i], best, st[l])) {
          best = st[l];
        }
      }
      ans[i] = best;
    }

    return ans;
  }

public:
  // Convex (min, +) convolution of two convex sequences a and b in O(|a| + |b|).
  // c[k] = min_{i + j = k} (a[i] + b[j]), length = |a| + |b| - 1.
  template <class T>
  static std::vector<T> convex_convex(const std::vector<T> &a,
                                      const std::vector<T> &b) {
    if (a.empty() || b.empty()) return {};
    const std::size_t n = a.size();
    const std::size_t m = b.size();
    std::vector<T> c(n + m - 1);
    std::size_t i = 0, j = 0;
    c[0] = a[0] + b[0];
    while (i + 1 < n || j + 1 < m) {
      if (j + 1 == m ||
          (i + 1 < n && diff_leq(a[i], a[i + 1], b[j], b[j + 1]))) {
        ++i;
      } else {
        ++j;
      }
      c[i + j] = a[i] + b[j];
    }
    return c;
  }

  // (min, +) convolution of a convex sequence convex_a and an arbitrary sequence arbitrary_b
  // in O(|convex_a| + |arbitrary_b|) using the SMAWK algorithm.
  // c[k] = min_{i + j = k} (convex_a[i] + arbitrary_b[j]), length = |convex_a| + |arbitrary_b| - 1.
  template <class T>
  static std::vector<T> convex_arbitrary(const std::vector<T> &convex_a,
                                         const std::vector<T> &arbitrary_b) {
    if (convex_a.empty() || arbitrary_b.empty()) return {};
    const int n = static_cast<int>(convex_a.size());
    const int m = static_cast<int>(arbitrary_b.size());
    const int len = n + m - 1;

    if (n == 1) {
      std::vector<T> res(static_cast<std::size_t>(m));
      for (int j = 0; j < m; ++j) res[j] = convex_a[0] + arbitrary_b[j];
      return res;
    }
    if (m == 1) {
      std::vector<T> res(static_cast<std::size_t>(n));
      for (int i = 0; i < n; ++i) res[i] = convex_a[i] + arbitrary_b[0];
      return res;
    }

    std::vector<int> rows(static_cast<std::size_t>(len));
    std::vector<int> cols(static_cast<std::size_t>(m));
    for (int i = 0; i < len; ++i) rows[i] = i;
    for (int j = 0; j < m; ++j) cols[j] = j;

    // For c1 < c2, return true iff column c2 beats column c1 at row i.
    auto select = [&](int i, int c1, int c2) -> bool {
      if (i < c2) return false;
      if (i - c1 >= n) return true;
      return static_cast<CalcT<T>>(arbitrary_b[c1]) +
                 static_cast<CalcT<T>>(convex_a[i - c1]) >=
             static_cast<CalcT<T>>(arbitrary_b[c2]) +
                 static_cast<CalcT<T>>(convex_a[i - c2]);
    };

    std::vector<int> argmin = smawk_rec(rows, cols, select);
    std::vector<T> res(static_cast<std::size_t>(len));
    for (int i = 0; i < len; ++i) {
      const int c = argmin[i];
      res[i] = arbitrary_b[c] + convex_a[i - c];
    }
    return res;
  }

  // Convenience wrapper: arbitrary_a (min, +) convex_b in O(|arbitrary_a| + |convex_b|).
  template <class T>
  static std::vector<T> arbitrary_convex(const std::vector<T> &arbitrary_a,
                                         const std::vector<T> &convex_b) {
    return convex_arbitrary(convex_b, arbitrary_a);
  }

  // Convolves multiple convex sequences in O((sum |a_i|) log K) by merging smallest first.
  // Returns {0} if seqs is empty, or {} if any sequence in seqs is empty.
  template <class T>
  static std::vector<T> convolve_all(std::vector<std::vector<T>> seqs) {
    if (seqs.empty()) return {T(0)};
    using P = std::pair<std::size_t, int>;
    std::priority_queue<P, std::vector<P>, std::greater<P>> pq;
    for (int i = 0; i < static_cast<int>(seqs.size()); ++i) {
      if (seqs[i].empty()) return {};
      pq.push({seqs[i].size(), i});
    }
    while (pq.size() > 1) {
      auto [sx, x] = pq.top();
      pq.pop();
      auto [sy, y] = pq.top();
      pq.pop();
      (void)sx;
      (void)sy;
      seqs[x] = convex_convex(seqs[x], seqs[y]);
      std::vector<T>().swap(seqs[y]);
      pq.push({seqs[x].size(), x});
    }
    return std::move(seqs[pq.top().second]);
  }
};

using MPC = MinPlusConvolution;
```

</details>

---

#### TwelvefoldWay (写像12相・スターリング数・ベル数・分割数・全射)
「写像12相」（第二種・第一種スターリング数、ベル数、分割数、全射数、順列・組合せ・重複組合せ）を、線形篩・FPS/NTT・漸化式により高速計算するライブラリです。`atcoder::modint998244353`（Radix-4 NTT）・`modint1000000007`・動的 `modint`（3-mod NTT + Garner）のいずれでもそのまま動作します。
- **ファイル**: `mylib/TwelvefoldWay.hpp`（依存: `FPS.hpp`）
- **エイリアス**: `TW<mint>`（`TwelvefoldWay<mint>` の短縮別名）

| 玉 | 箱 | 1個以内 | 制限なし | 1個以上 |
| :--- | :--- | :--- | :--- | :--- |
| 区別する | 区別する | `P(k, n)` | `mint(k).pow(n)` | `surjection(n, k)` |
| 区別しない | 区別する | `C(k, n)` | `H(k, n)` | `C(n - 1, k - 1)` |
| 区別する | 区別しない | `0` or `1` | `bell(n, k)` / `bell_row` / `bell_all` | `stirling2(n, k)` / `row` / `col` / `table` |
| 区別しない | 区別しない | `0` or `1` | `partition_col` / `partition_all` / `table` | `P(n - k, k)` |

- **主なメソッドと計算量**:
  - **基礎**: `ensure(n)`（自動拡張付き）、`fact(n)`, `inv_fact(n)`, `inv(n)`, `P(n, r)`, `C(n, r)`, `H(n, r)`, `surjection(n, k)`（線形篩 $O(k)$）
  - **第二種スターリング数 $S(n, k)$**: `stirling2(n, k)`（$O(k)$, $n \le 10^{18}$）、`stirling2_row(n)`（$O(N \log N)$）、`stirling2_col(k, max_n)`（$O(N \log N)$）、`stirling2_table(max_n, max_k)`（$O(NK)$）
  - **第一種スターリング数 $s(n, k)$**: `taylor_shift(f, c)`（$O(N \log N)$）、`stirling1_row(n, signed_stirling = false)`（$O(N \log N)$）、`stirling1_col(k, max_n, signed_stirling = false)`（$O(N \log N)$）、`stirling1_table(max_n, max_k, signed_stirling = false)`（$O(NK)$）
  - **ベル数 $B(n, k)$ / $B(n)$**: `bell(n, k)`（$O(\min(n, k))$, $n \le 10^{18}$）、`bell(n)`（$O(n)$）、`bell_all(max_n)`（$O(N \log N)$）、`bell_row(n)`（$O(N \log N)$）
  - **分割数 $P(n)$ / $P(n, k)$**: `partition_all(max_n)`（五角数 + `FPS::inv`, $O(N \log N)$）、`partition_all_sqrt(max_n)`（$O(N\sqrt{N})$, 合成数 mod 対応）、`partition_col(k, max_n)`（$O(N \log N)$）、`partition_table(max_n, max_k)`（$O(NK)$）、`partition_bounded_table(max_n, max_k, max_val)`（$O(NK)$, 各要素 $0 \sim \text{max\_val}$）

```cpp
#include <atcoder/modint>
#include "mylib/TwelvefoldWay.hpp"

using mint = atcoder::modint998244353; // modint1000000007 でもそのまま動作
TwelvefoldWay<mint> tw(200000);       // TW<mint> でも可

mint s = tw.stirling2(1000000000000LL, 100000); // 1点 O(k)
auto s2_row = tw.stirling2_row(200000);         // S(n, 0..n) O(N log N)
auto s1_row = tw.stirling1_row(200000);         // s(n, 0..n) 符号なし O(N log N)
auto b_all  = tw.bell_all(200000);              // B(0..N) O(N log N)
mint b_big  = tw.bell(1000000000000000000LL, 200000); // B(n, k) O(min(n, k))
auto p_all  = tw.partition_all(200000);         // P(0..N) O(N log N)
auto p_col  = tw.partition_col(100000, 200000); // P(0..N, k) O(N log N)
```

<details>
<summary><b>ソースコードを展開 (TwelvefoldWay.hpp)</b></summary>

```cpp
#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <vector>

#include "FPS.hpp"

// ============================================================================
// 写像12相・数え上げ高速計算ライブラリ (TwelvefoldWay / 別名 TW)
// ============================================================================
// atcoder::modint998244353 (Radix-4 NTT) / modint1000000007 / 動的 modint
// (3-mod NTT + Garner) のいずれでもそのまま高速動作します。
//
// 【収録内容】
// ・基礎       : fact / inv_fact / inv / P / C / H / surjection (全射)
// ・第二種 S   : stirling2 (1点 O(k)) / stirling2_row / stirling2_col / table
// ・第一種 s   : taylor_shift / stirling1_row / stirling1_col / table
//                (デフォルト符号なし、signed_stirling = true で符号付き)
// ・ベル数 B   : bell(n, k) (1点 O(min(n,k))) / bell(n) / bell_all / bell_row
// ・分割数 P   : partition_all (O(N log N)) / partition_all_sqrt (O(N√N))
//                partition_col (O(N log N)) / partition_table / bounded_table
// ============================================================================
template <class mint> struct TwelvefoldWay {
private:
  mutable std::vector<mint> fact_{mint(1)};
  mutable std::vector<mint> inv_fact_{mint(1)};

  static std::vector<mint> power_table(int m, long long exp) {
    assert(exp >= 0);
    if (m < 0) return {};
    if (exp == 0) return std::vector<mint>(static_cast<std::size_t>(m + 1), mint(1));
    std::vector<mint> pw(static_cast<std::size_t>(m + 1), mint(0));
    std::vector<int> lp(static_cast<std::size_t>(m + 1), 0);
    std::vector<int> primes;
    primes.reserve(static_cast<std::size_t>(m / 10 + 4));
    if (m >= 1) pw[1] = mint(1);
    const uint64_t uexp = static_cast<uint64_t>(exp);
    for (int i = 2; i <= m; ++i) {
      if (lp[i] == 0) {
        lp[i] = i;
        primes.push_back(i);
        pw[i] = mint(i).pow(uexp);
      }
      for (int p : primes) {
        if (p > lp[i] || 1LL * i * p > m) break;
        lp[i * p] = p;
        pw[i * p] = pw[i] * pw[p];
      }
    }
    return pw;
  }

  FPS<mint> stirling1_doubling(int n) const {
    if (n == 0) return {mint(1)};
    if (n & 1) {
      FPS<mint> f = stirling1_doubling(n - 1);
      FPS<mint> res(static_cast<std::size_t>(n + 1), mint(0));
      mint c(n - 1);
      for (int i = 0; i < n; ++i) {
        res[i] += f[i] * c;
        res[i + 1] += f[i];
      }
      return res;
    }
    int m = n >> 1;
    FPS<mint> f = stirling1_doubling(m);
    FPS<mint> g = taylor_shift(f, mint(m));
    return (f * g).pre(n + 1);
  }

public:
  explicit TwelvefoldWay(int n = 0) {
    if (n > 0) ensure(n);
  }

  // 階乗・階乗逆元テーブルを n まで拡張 (償却 O(1) / 要素)
  void ensure(int n) const {
    if (n < 0) return;
    int old_sz = static_cast<int>(fact_.size());
    if (n < old_sz) return;
    int new_n = (old_sz < (1 << 29)) ? std::max(n, old_sz * 2 - 1) : n;
    fact_.resize(static_cast<std::size_t>(new_n + 1));
    for (int i = old_sz; i <= new_n; ++i) {
      fact_[i] = fact_[i - 1] * mint(i);
    }
    int max_inv = new_n;
    while (max_inv > 0 && fact_[max_inv] == 0) --max_inv;
    inv_fact_.resize(static_cast<std::size_t>(new_n + 1), mint(0));
    if (max_inv >= old_sz) {
      inv_fact_[max_inv] = fact_[max_inv].inv();
      for (int i = max_inv; i > old_sz; --i) {
        inv_fact_[i - 1] = inv_fact_[i] * mint(i);
      }
    }
  }

  mint fact(int n) const {
    if (n < 0) return 0;
    ensure(n);
    return fact_[n];
  }

  mint inv_fact(int n) const {
    if (n < 0) return 0;
    ensure(n);
    return inv_fact_[n];
  }

  mint inv(int n) const {
    assert(n > 0);
    ensure(n);
    return inv_fact_[n] * fact_[n - 1];
  }

  // 順列 nPr
  mint P(int n, int r) const {
    if (n < 0 || r < 0 || n < r) return 0;
    ensure(n);
    return fact_[n] * inv_fact_[n - r];
  }

  // 組合せ nCr
  mint C(int n, int r) const {
    if (n < 0 || r < 0 || n < r) return 0;
    ensure(n);
    return fact_[n] * inv_fact_[r] * inv_fact_[n - r];
  }

  // 重複組合せ nHr = C(n + r - 1, r)
  mint H(int n, int r) const {
    if (n < 0 || r < 0) return 0;
    if (n == 0 && r == 0) return 1;
    if (n == 0) return 0;
    long long s = static_cast<long long>(n) + r - 1;
    return C(static_cast<int>(s), r);
  }

  // 全射数 (玉区別・箱区別・各箱1個以上) = k! * S(n, k)  [O(k)]
  mint surjection(long long n, int k) const {
    if (n < 0 || k < 0 || k > n) return 0;
    if (k == 0) return (n == 0) ? mint(1) : mint(0);
    ensure(k);
    auto pw = power_table(k, n);
    mint ans = 0;
    for (int i = 0; i <= k; ++i) {
      mint term = C(k, i) * pw[i];
      if ((k - i) & 1) ans -= term;
      else ans += term;
    }
    return ans;
  }

  // --------------------------------------------------------------------------
  // 第二種スターリング数 S(n, k)
  // --------------------------------------------------------------------------
  // 1点計算 (線形篩 O(k), n <= 10^18 対応)
  mint stirling2(long long n, int k) const {
    if (n < 0 || k < 0 || k > n) return 0;
    if (k == 0) return (n == 0) ? mint(1) : mint(0);
    ensure(k);
    return surjection(n, k) * inv_fact_[k];
  }

  // 行列挙: S(n, 0..n)  [O(n log n)]
  std::vector<mint> stirling2_row(int n) const {
    if (n < 0) return {};
    if (n == 0) return {mint(1)};
    ensure(n);
    auto pw = power_table(n, n);
    FPS<mint> f(static_cast<std::size_t>(n + 1));
    FPS<mint> g(static_cast<std::size_t>(n + 1));
    for (int i = 0; i <= n; ++i) {
      f[i] = pw[i] * inv_fact_[i];
      g[i] = (i & 1) ? -inv_fact_[i] : inv_fact_[i];
    }
    FPS<mint> h = (f * g).pre(n + 1);
    return std::vector<mint>(h.begin(), h.end());
  }

  // 列列挙: S(0..max_n, k)  [O(max_n log max_n)]
  std::vector<mint> stirling2_col(int k, int max_n) const {
    if (max_n < 0) return {};
    std::vector<mint> res(static_cast<std::size_t>(max_n + 1), mint(0));
    if (k < 0 || k > max_n) return res;
    if (k == 0) {
      res[0] = 1;
      return res;
    }
    ensure(max_n);
    int m = max_n - k + 1;
    FPS<mint> a(static_cast<std::size_t>(m));
    for (int i = 0; i < m; ++i) a[i] = inv_fact_[i + 1];
    FPS<mint> b = a.pow(k, m);
    for (int i = 0; i < m; ++i) {
      res[i + k] = b[i] * fact_[i + k] * inv_fact_[k];
    }
    return res;
  }

  // 漸化式テーブル: S(0..max_n, 0..max_k)  [O(max_n * max_k)]
  std::vector<std::vector<mint>> stirling2_table(int max_n, int max_k) const {
    if (max_n < 0 || max_k < 0) return {};
    std::vector<std::vector<mint>> dp(
        static_cast<std::size_t>(max_n + 1),
        std::vector<mint>(static_cast<std::size_t>(max_k + 1), mint(0)));
    dp[0][0] = 1;
    for (int n = 1; n <= max_n; ++n) {
      int lim = std::min(n, max_k);
      for (int k = 1; k <= lim; ++k) {
        dp[n][k] = dp[n - 1][k - 1] + dp[n - 1][k] * mint(k);
      }
    }
    return dp;
  }

  // --------------------------------------------------------------------------
  // 第一種スターリング数 s(n, k)  (既定: 符号なし, signed_stirling=true で符号付き)
  // --------------------------------------------------------------------------
  // 平行移動 f(x + c)  [O(N log N)]
  FPS<mint> taylor_shift(const FPS<mint> &f, mint c) const {
    int n = static_cast<int>(f.size());
    if (n == 0) return {};
    if (c == 0) return f;
    ensure(n);
    FPS<mint> a(static_cast<std::size_t>(n));
    FPS<mint> b(static_cast<std::size_t>(n));
    mint cp = 1;
    for (int i = 0; i < n; ++i) {
      a[i] = f[i] * fact_[i];
      b[n - 1 - i] = cp * inv_fact_[i];
      cp *= c;
    }
    FPS<mint> prod = a * b;
    FPS<mint> res(static_cast<std::size_t>(n));
    for (int k = 0; k < n; ++k) {
      res[k] = prod[n - 1 + k] * inv_fact_[k];
    }
    return res;
  }

  // 行列挙: s(n, 0..n)  [O(n log n)]
  std::vector<mint> stirling1_row(int n, bool signed_stirling = false) const {
    if (n < 0) return {};
    FPS<mint> f = stirling1_doubling(n);
    std::vector<mint> res(f.begin(), f.end());
    if (signed_stirling) {
      for (int k = 0; k <= n; ++k) {
        if ((n - k) & 1) res[k] = -res[k];
      }
    }
    return res;
  }

  // 列列挙: s(0..max_n, k)  [O(max_n log max_n)]
  std::vector<mint> stirling1_col(int k, int max_n,
                                  bool signed_stirling = false) const {
    if (max_n < 0) return {};
    std::vector<mint> res(static_cast<std::size_t>(max_n + 1), mint(0));
    if (k < 0 || k > max_n) return res;
    if (k == 0) {
      res[0] = 1;
      return res;
    }
    ensure(max_n);
    int m = max_n - k + 1;
    FPS<mint> a(static_cast<std::size_t>(m));
    for (int i = 0; i < m; ++i) a[i] = inv(i + 1);
    FPS<mint> b = a.pow(k, m);
    for (int i = 0; i < m; ++i) {
      int n = i + k;
      mint val = b[i] * fact_[n] * inv_fact_[k];
      if (signed_stirling && ((n - k) & 1)) val = -val;
      res[n] = val;
    }
    return res;
  }

  // 漸化式テーブル: s(0..max_n, 0..max_k)  [O(max_n * max_k)]
  std::vector<std::vector<mint>> stirling1_table(
      int max_n, int max_k, bool signed_stirling = false) const {
    if (max_n < 0 || max_k < 0) return {};
    std::vector<std::vector<mint>> dp(
        static_cast<std::size_t>(max_n + 1),
        std::vector<mint>(static_cast<std::size_t>(max_k + 1), mint(0)));
    dp[0][0] = 1;
    for (int n = 1; n <= max_n; ++n) {
      int lim = std::min(n, max_k);
      for (int k = 1; k <= lim; ++k) {
        dp[n][k] = dp[n - 1][k - 1] + dp[n - 1][k] * mint(n - 1);
      }
    }
    if (signed_stirling) {
      for (int n = 0; n <= max_n; ++n) {
        for (int k = 0; k <= std::min(n, max_k); ++k) {
          if ((n - k) & 1) dp[n][k] = -dp[n][k];
        }
      }
    }
    return dp;
  }

  // --------------------------------------------------------------------------
  // ベル数 B(n, k) / B(n) = B(n, n)
  // --------------------------------------------------------------------------
  // 1点計算 (線形篩 O(min(n, k)), n <= 10^18 対応)
  mint bell(long long n, int k) const {
    if (n < 0 || k < 0) return 0;
    if (n == 0) return 1;
    if (k == 0) return 0;
    int m = (k > n) ? static_cast<int>(n) : k;
    ensure(m);
    auto pw = power_table(m, n);
    std::vector<mint> pref(static_cast<std::size_t>(m + 1), mint(0));
    pref[0] = inv_fact_[0];
    for (int j = 1; j <= m; ++j) {
      pref[j] = pref[j - 1] + ((j & 1) ? -inv_fact_[j] : inv_fact_[j]);
    }
    mint ans = 0;
    for (int i = 0; i <= m; ++i) {
      ans += pw[i] * inv_fact_[i] * pref[m - i];
    }
    return ans;
  }

  // B(n) = B(n, n) 1点計算  [O(n)]
  mint bell(int n) const { return bell(static_cast<long long>(n), n); }

  // 列挙: B(0..max_n)  [O(max_n log max_n), EGF exp(e^x - 1)]
  std::vector<mint> bell_all(int max_n) const {
    if (max_n < 0) return {};
    if (max_n == 0) return {mint(1)};
    ensure(max_n);
    FPS<mint> f(static_cast<std::size_t>(max_n + 1), mint(0));
    for (int i = 1; i <= max_n; ++i) f[i] = inv_fact_[i];
    FPS<mint> g = f.exp(max_n + 1);
    std::vector<mint> res(static_cast<std::size_t>(max_n + 1));
    for (int i = 0; i <= max_n; ++i) res[i] = g[i] * fact_[i];
    return res;
  }

  // 行列挙: B(n, 0..n)  [O(n log n)]
  std::vector<mint> bell_row(int n) const {
    if (n < 0) return {};
    auto res = stirling2_row(n);
    for (int i = 1; i <= n; ++i) res[i] += res[i - 1];
    return res;
  }

  // --------------------------------------------------------------------------
  // 分割数 P(n) / P(n, k)
  // --------------------------------------------------------------------------
  // 列挙: P(0..max_n)  [O(max_n log max_n), オイラー五角数定理 + FPS::inv]
  std::vector<mint> partition_all(int max_n) const {
    if (max_n < 0) return {};
    if (max_n == 0) return {mint(1)};
    FPS<mint> denom(static_cast<std::size_t>(max_n + 1), mint(0));
    denom[0] = 1;
    for (long long j = 1;; ++j) {
      long long p1 = j * (3 * j - 1) / 2;
      long long p2 = j * (3 * j + 1) / 2;
      if (p1 > max_n) break;
      mint s = (j & 1) ? mint(-1) : mint(1);
      denom[p1] += s;
      if (p2 <= max_n) denom[p2] += s;
    }
    FPS<mint> p = denom.inv(max_n + 1);
    return std::vector<mint>(p.begin(), p.end());
  }

  // 列挙: P(0..max_n)  [O(max_n sqrt(max_n)), 任意環・合成数 mod 対応]
  std::vector<mint> partition_all_sqrt(int max_n) const {
    if (max_n < 0) return {};
    std::vector<mint> p(static_cast<std::size_t>(max_n + 1), mint(0));
    p[0] = 1;
    for (int i = 1; i <= max_n; ++i) {
      for (long long j = 1;; ++j) {
        long long p1 = j * (3 * j - 1) / 2;
        long long p2 = j * (3 * j + 1) / 2;
        if (p1 > i) break;
        if (j & 1) {
          p[i] += p[i - p1];
          if (p2 <= i) p[i] += p[i - p2];
        } else {
          p[i] -= p[i - p1];
          if (p2 <= i) p[i] -= p[i - p2];
        }
      }
    }
    return p;
  }

  // 列列挙: P(0..max_n, k)  [O(max_n log max_n), log + exp]
  std::vector<mint> partition_col(int k, int max_n) const {
    if (max_n < 0) return {};
    std::vector<mint> res(static_cast<std::size_t>(max_n + 1), mint(0));
    if (k < 0) return res;
    if (k == 0) {
      res[0] = 1;
      return res;
    }
    int kk = std::min(k, max_n);
    ensure(max_n);
    FPS<mint> f(static_cast<std::size_t>(max_n + 1), mint(0));
    for (int j = 1; j <= kk; ++j) {
      for (int t = 1; 1LL * j * t <= max_n; ++t) {
        f[j * t] += inv(t);
      }
    }
    FPS<mint> g = f.exp(max_n + 1);
    return std::vector<mint>(g.begin(), g.end());
  }

  // 漸化式テーブル: P(0..max_n, 0..max_k)  [O(max_n * max_k)]
  std::vector<std::vector<mint>> partition_table(int max_n, int max_k) const {
    if (max_n < 0 || max_k < 0) return {};
    std::vector<std::vector<mint>> dp(
        static_cast<std::size_t>(max_n + 1),
        std::vector<mint>(static_cast<std::size_t>(max_k + 1), mint(0)));
    for (int k = 0; k <= max_k; ++k) dp[0][k] = 1;
    for (int n = 1; n <= max_n; ++n) {
      for (int k = 1; k <= max_k; ++k) {
        dp[n][k] = dp[n][k - 1] + (n >= k ? dp[n - k][k] : mint(0));
      }
    }
    return dp;
  }

  // 上限付き分割数テーブル: n を k 個の 0 以上 max_val 以下の整数和に分ける方法
  // P'(n, k) = P'(n, k-1) + P'(n-k, k) - P'(n-k-max_val, k-1)  [O(max_n * max_k)]
  std::vector<std::vector<mint>> partition_bounded_table(int max_n, int max_k,
                                                         int max_val) const {
    if (max_n < 0 || max_k < 0 || max_val < 0) return {};
    std::vector<std::vector<mint>> dp(
        static_cast<std::size_t>(max_n + 1),
        std::vector<mint>(static_cast<std::size_t>(max_k + 1), mint(0)));
    for (int k = 0; k <= max_k; ++k) dp[0][k] = 1;
    for (int n = 1; n <= max_n; ++n) {
      for (int k = 1; k <= max_k; ++k) {
        dp[n][k] = dp[n][k - 1];
        if (n >= k) dp[n][k] += dp[n - k][k];
        long long sub = static_cast<long long>(n) - k - max_val;
        if (sub >= 0) dp[n][k] -= dp[static_cast<int>(sub)][k - 1];
      }
    }
    return dp;
  }
};

template <class mint> using TW = TwelvefoldWay<mint>;
```

</details>

---

### 5. 幾何 (Geometry)

#### Geometry (2次元計算幾何)
浮動小数点誤差を考慮した 2次元計算幾何ライブラリです。
- **ファイル**: `mylib/Geometry.hpp`
- **提供される主な機能**:
  - 点・ベクトル: `Point`（四則演算、内積 `dot`、外積 `cross`、絶対値 `abs`、単位ベクトル `unit_vector`）
  - 直線・線分: `Line`, `Segment`（射影 `project`、反射 `reflect`、直交・平行判定）
  - 交差・距離: 直線・線分の交差判定 (`intersect`)、交点計算 (`crosspoint`)、点と線分の距離
  - 多角形: 面積計算 (`area`)、凸性判定 (`is_convex`)、凸包構築 (`convex_hull`, Andrew's Monotone Chain法 $O(N \log N)$)、点の多角形包含判定 (`contains`)
  - 円: `Circle`（円と直線の交点、2円の交差状態判定・交点計算、点から円への接線）

```cpp
#include "mylib/Geometry.hpp"

Point a(0, 0), b(4, 0), c(0, 3);
Segment seg1(a, b), seg2(Point(2, -2), Point(2, 2));

// 線分交差判定
if (intersect(seg1, seg2)) {
    Point p = crosspoint(seg1, seg2); // 交点 (2, 0)
}

// 凸包 (Convex Hull)
vector<Point> pts = {a, b, c, Point(1, 1)};
Polygon ch = convex_hull(pts);
double s = area(ch); // 面積
```

<details>
<summary><b>ソースコードを展開 (Geometry.hpp)</b></summary>

```cpp
#pragma once
#include <algorithm>
#include <cassert>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <utility>
#include <vector>

using namespace std;

// ====================================================================
// 2次元計算幾何ライブラリ (2D Computational Geometry Library)
// ====================================================================

// --- 1. 基本設定と型定義 ---
using Real = double;
const Real EPS = 1e-9;
const Real PI = acos(-1.0);

// 浮動小数点数の微小な誤差(EPS)を考慮した符号判定
inline int sgn(Real a) {
  if (a < -EPS)
    return -1;
  if (a > EPS)
    return 1;
  return 0;
}

// 2つの実数がほぼ等しいか判定
inline bool equals(Real a, Real b) { return sgn(a - b) == 0; }

// 値を [low, high] の範囲に安全に収める (acos 等の NaN 防止)
inline Real clamp_val(Real x, Real low = -1.0, Real high = 1.0) {
  return max(low, min(high, x));
}

// --- 2. Point (点 / ベクトル) 構造体 ---
struct Point {
  Real x, y;

  Point(Real x = 0.0, Real y = 0.0) : x(x), y(y) {}

  // 単項演算子
  Point operator-() const { return Point(-x, -y); }

  // 複合代入演算子
  Point &operator+=(const Point &p) {
    x += p.x;
    y += p.y;
    return *this;
  }
  Point &operator-=(const Point &p) {
    x -= p.x;
    y -= p.y;
    return *this;
  }
  Point &operator*=(Real k) {
    x *= k;
    y *= k;
    return *this;
  }
  Point &operator/=(Real k) {
    assert(sgn(k) != 0);
    x /= k;
    y /= k;
    return *this;
  }

  // 二項演算子
  Point operator+(const Point &p) const { return Point(*this) += p; }
  Point operator-(const Point &p) const { return Point(*this) -= p; }
  Point operator*(Real k) const { return Point(*this) *= k; }
  Point operator/(Real k) const { return Point(*this) /= k; }

  // 比較演算子 (誤差を考慮)
  bool operator==(const Point &p) const {
    return sgn(x - p.x) == 0 && sgn(y - p.y) == 0;
  }
  bool operator!=(const Point &p) const { return !(*this == p); }

  // 辞書式順序 (X優先、同じならY)
  bool operator<(const Point &p) const {
    if (sgn(x - p.x) != 0)
      return sgn(x - p.x) < 0;
    return sgn(y - p.y) < 0;
  }
  bool operator>(const Point &p) const { return p < *this; }

  // 原点中心に反時計回りに theta ラジアン回転
  Point rotate(Real theta) const {
    return Point(x * cos(theta) - y * sin(theta),
                 x * sin(theta) + y * cos(theta));
  }

  // center を中心に反時計回りに theta ラジアン回転
  Point rotate(Real theta, const Point &center) const {
    return center + (*this - center).rotate(theta);
  }

  // 単位法線ベクトル (反時計回りに90度回転した単位ベクトル)
  Point normal_unit() const;
};

inline Point operator*(Real k, const Point &p) { return p * k; }

istream &operator>>(istream &is, Point &p) { return is >> p.x >> p.y; }
ostream &operator<<(ostream &os, const Point &p) {
  return os << "(" << p.x << ", " << p.y << ")";
}

// --- 3. 基本演算関数 ---

// 内積 (dot product)
inline Real dot(const Point &a, const Point &b) {
  return a.x * b.x + a.y * b.y;
}

// 外積 (cross product / 2D外積)
inline Real cross(const Point &a, const Point &b) {
  return a.x * b.y - a.y * b.x;
}

// ベクトルの長さの2乗 (norm)
inline Real norm(const Point &p) { return p.x * p.x + p.y * p.y; }

// ベクトルの長さ (abs)
inline Real abs(const Point &p) { return sqrt(max((Real)0.0, norm(p))); }

// 2点間のユークリッド距離
inline Real distance(const Point &a, const Point &b) { return abs(a - b); }

inline Point Point::normal_unit() const {
  Real len = abs(*this);
  assert(sgn(len) != 0);
  return Point(-y / len, x / len);
}

// --- 4. 直線 (Line) と 線分 (Segment) ---
struct Line {
  Point a, b;
  Line() : a(Point()), b(Point()) {}
  Line(Point a, Point b) : a(a), b(b) {}
};

struct Segment : Line {
  Segment() : Line() {}
  Segment(Point a, Point b) : Line(a, b) {}
};

// --- 5. 進行方向判定 (CCW) ---
const int CCW_COUNTER_CLOCKWISE = 1; // 反時計回り (左側)
const int CCW_CLOCKWISE = -1;        // 時計回り (右側)
const int CCW_ONLINE_BACK = 2;       // C - A - B の順で一直線上
const int CCW_ONLINE_FRONT = -2;     // A - B - C の順で一直線上
const int CCW_ON_SEGMENT = 0;        // A - C - B の順で線分上

// 線分 a-b を基準とした点 c の位置関係
inline int ccw(const Point &a, const Point &b, const Point &c) {
  Point ab = b - a;
  Point ac = c - a;

  int cross_sgn = sgn(cross(ab, ac));
  if (cross_sgn > 0)
    return CCW_COUNTER_CLOCKWISE;
  if (cross_sgn < 0)
    return CCW_CLOCKWISE;

  if (sgn(dot(ab, ac)) < 0)
    return CCW_ONLINE_BACK;
  if (sgn(norm(ab) - norm(ac)) < 0)
    return CCW_ONLINE_FRONT;

  return CCW_ON_SEGMENT;
}

// --- 6. 射影・反射 ---

// 直線 a-b に対して点 c から下ろした垂線の足 (正射影)
inline Point project(const Point &a, const Point &b, const Point &c) {
  Point ab = b - a;
  Point ac = c - a;
  Real t = dot(ac, ab) / norm(ab);
  return a + ab * t;
}
inline Point project(const Line &l, const Point &c) {
  return project(l.a, l.b, c);
}

// 直線 a-b を対称軸として点 c と線対称な位置にある点 (反射)
inline Point reflect(const Point &a, const Point &b, const Point &c) {
  return c + (project(a, b, c) - c) * 2.0;
}
inline Point reflect(const Line &l, const Point &c) {
  return reflect(l.a, l.b, c);
}

// --- 7. 交差判定 ---

// 線分 a-b と線分 c-d が交差するか判定 (端点共有も真)
inline bool intersect(const Point &a, const Point &b, const Point &c,
                      const Point &d) {
  return ccw(a, b, c) * ccw(a, b, d) <= 0 &&
         ccw(c, d, a) * ccw(c, d, b) <= 0;
}
inline bool intersect(const Segment &s1, const Segment &s2) {
  return intersect(s1.a, s1.b, s2.a, s2.b);
}

// 直線 a-b と点 c が平行/直線上か判定
inline bool intersect_line_point(const Point &a, const Point &b,
                                 const Point &c) {
  return sgn(cross(b - a, c - a)) == 0;
}

// 直線 a-b と直線 c-d が交差するか (平行でないか)
inline bool intersect_line_line(const Point &a, const Point &b, const Point &c,
                                const Point &d) {
  return sgn(cross(b - a, d - c)) != 0;
}

// --- 8. 距離 ---

// 直線 a-b と点 c の最短距離
inline Real distance_line_point(const Point &a, const Point &b,
                                const Point &c) {
  return abs(cross(b - a, c - a)) / distance(a, b);
}

// 線分 a-b と点 c の最短距離
inline Real distance_segment_point(const Point &a, const Point &b,
                                   const Point &c) {
  if (a == b)
    return distance(a, c);
  if (sgn(dot(b - a, c - a)) < 0)
    return distance(a, c);
  if (sgn(dot(a - b, c - b)) < 0)
    return distance(b, c);
  return distance_line_point(a, b, c);
}
inline Real distance_segment_point(const Segment &s, const Point &c) {
  return distance_segment_point(s.a, s.b, c);
}

// 線分 a-b と線分 c-d の最短距離 (交差時は 0.0)
inline Real distance_segment_segment(const Point &a, const Point &b,
                                     const Point &c, const Point &d) {
  if (intersect(a, b, c, d))
    return 0.0;
  return min({distance_segment_point(a, b, c),
              distance_segment_point(a, b, d),
              distance_segment_point(c, d, a),
              distance_segment_point(c, d, b)});
}
inline Real distance_segment_segment(const Segment &s1, const Segment &s2) {
  return distance_segment_segment(s1.a, s1.b, s2.a, s2.b);
}

// --- 9. 交点座標 ---

// 直線 a-b と直線 c-d の交点 (平行でないことを前提とする)
inline Point cross_point_line(const Point &a, const Point &b, const Point &c,
                              const Point &d) {
  Point ab = b - a;
  Point cd = d - c;
  Real d1 = cross(ab, cd);
  assert(sgn(d1) != 0); // 平行なら交点なし
  Real d2 = cross(ab, b - c);
  return c + cd * (d2 / d1);
}
inline Point cross_point_line(const Line &l1, const Line &l2) {
  return cross_point_line(l1.a, l1.b, l2.a, l2.b);
}

// 線分 a-b と線分 c-d の交点座標 (交差していることを前提とする)
inline Point cross_point_segment(const Point &a, const Point &b, const Point &c,
                                 const Point &d) {
  assert(intersect(a, b, c, d));
  return cross_point_line(a, b, c, d);
}
inline Point cross_point_segment(const Segment &s1, const Segment &s2) {
  return cross_point_segment(s1.a, s1.b, s2.a, s2.b);
}

// --- 10. 円 (Circle) ---
struct Circle {
  Point c;
  Real r;
  Circle(Point c = Point(0.0, 0.0), Real r = 0.0) : c(c), r(r) {}
};

// 2つの円の交点座標 (交点なし: 0個, 接する: 1個, 交わる: 2個)
inline vector<Point> cross_point_circles(const Circle &c1, const Circle &c2) {
  Real d = distance(c1.c, c2.c);
  // 同心円の場合
  if (sgn(d) == 0) {
    return {};
  }
  // 離れすぎ、または一方が他方に完全内包されている
  if (sgn(d - (c1.r + c2.r)) > 0 || sgn(d - abs(c1.r - c2.r)) < 0) {
    return {};
  }

  // 余弦定理で角度 a を求める (浮動小数点誤差による NaN を clamp で防止)
  Real cos_a = (c1.r * c1.r + d * d - c2.r * c2.r) / (2.0 * c1.r * d);
  Real a = acos(clamp_val(cos_a, -1.0, 1.0));
  Real t = atan2(c2.c.y - c1.c.y, c2.c.x - c1.c.x);

  Point p1 = c1.c + Point(cos(t + a) * c1.r, sin(t + a) * c1.r);
  Point p2 = c1.c + Point(cos(t - a) * c1.r, sin(t - a) * c1.r);

  if (p1 == p2)
    return {p1};
  return {p1, p2};
}

// 円と直線 a-b の交点座標 (0, 1, または 2 個)
inline vector<Point> cross_point_circle_line(const Circle &c, const Point &a,
                                             const Point &b) {
  Real d = distance_line_point(a, b, c.c);
  if (sgn(d - c.r) > 0)
    return {};

  Point pr = project(a, b, c.c);
  if (sgn(d - c.r) == 0)
    return {pr};

  Point v = (b - a) / distance(a, b);
  Real len = sqrt(max((Real)0.0, c.r * c.r - d * d));
  return {pr - v * len, pr + v * len};
}

// --- 11. 多角形 (Polygon) ---
using Polygon = vector<Point>;

// 多角形の面積 (頂点の並び順によらず正の値を返す)
inline Real area(const Polygon &P) {
  int sz = P.size();
  if (sz < 3)
    return 0.0;
  Real res = 0.0;
  for (int i = 0; i < sz; i++) {
    res += cross(P[i], P[(i + 1) % sz]);
  }
  return abs(res) * 0.5;
}

// 点 p と多角形 P の包含判定 (0: 外部, 1: 辺上, 2: 内部)
inline int contains(const Polygon &P, const Point &p) {
  int sz = P.size();
  bool in = false;
  for (int i = 0; i < sz; i++) {
    Point a = P[i] - p;
    Point b = P[(i + 1) % sz] - p;
    if (a.y > b.y)
      swap(a, b);

    // 点pからX軸正方向への半直線と辺が交差するか
    if (sgn(a.y) <= 0 && sgn(b.y) > 0 && sgn(cross(a, b)) < 0)
      in = !in;
    // 点pが辺上にあるか
    if (sgn(cross(a, b)) == 0 && sgn(dot(a, b)) <= 0)
      return 1;
  }
  return in ? 2 : 0;
}

// 凸多角形判定 (反時計回りに与えられた多角形が凸かどうか)
inline bool is_convex(const Polygon &P) {
  int sz = P.size();
  if (sz < 3)
    return true;
  for (int i = 0; i < sz; i++) {
    if (ccw(P[i], P[(i + 1) % sz], P[(i + 2) % sz]) == CCW_CLOCKWISE) {
      return false;
    }
  }
  return true;
}

// 凸包 (Convex Hull: Andrew's Monotone Chain) O(N log N)
// strict = true: 一直線上の余分な点を除去 (厳密な頂点のみ)
// strict = false: 辺上の点も含める
inline Polygon convex_hull(vector<Point> P, bool strict = true) {
  int n = P.size();
  if (n <= 2)
    return P;
  sort(P.begin(), P.end());

  Polygon ch(2 * n);
  int k = 0;

  Real threshold = strict ? 0.0 : -EPS;

  // 下側凸包
  for (int i = 0; i < n; i++) {
    while (k >= 2 && sgn(cross(ch[k - 1] - ch[k - 2], P[i] - ch[k - 1])) <=
                         threshold) {
      k--;
    }
    ch[k++] = P[i];
  }
  // 上側凸包
  for (int i = n - 2, t = k + 1; i >= 0; i--) {
    while (k >= t && sgn(cross(ch[k - 1] - ch[k - 2], P[i] - ch[k - 1])) <=
                         threshold) {
      k--;
    }
    ch[k++] = P[i];
  }

  ch.resize(k - 1);
  return ch;
}

// 凸多角形の直径 (最遠点対間距離) - キャリパー法 O(N)
inline Real convex_diameter(const Polygon &P) {
  int n = P.size();
  if (n <= 1)
    return 0.0;
  if (n == 2)
    return distance(P[0], P[1]);

  int is = 0, js = 0;
  for (int i = 1; i < n; i++) {
    if (P[i].y > P[is].y)
      is = i;
    if (P[i].y < P[js].y)
      js = i;
  }

  Real max_d = distance(P[is], P[js]);
  int i = is, j = js;
  do {
    int ni = (i + 1) % n;
    int nj = (j + 1) % n;
    if (sgn(cross(P[ni] - P[i], P[nj] - P[j])) >= 0) {
      j = nj;
    } else {
      i = ni;
    }
    max_d = max(max_d, distance(P[i], P[j]));
  } while (i != is || j != js);

  return max_d;
}
```

</details>

---

### 6. 探索・最適化 (Search & Optimization)

#### TernarySearch (三分探索)
下に凸・上に凸な単峰性関数の極値（最小値・最大値）を求める実数版・安全設計整数版の三分探索ライブラリです。整数オーバーフロー防止および微小幅での線形全探索フォールバックを備えています。
- **ファイル**: `mylib/TernarySearch.hpp`
- **計算量**: 実数 $O(\text{iter})$、整数 $O(\log_{1.5}(R - L))$

```cpp
#include "mylib/TernarySearch.hpp"

// 実数版 (下に凸の最小値 / 上に凸の最大値)
double x_real = ternary_search_real(0.0, 10.0, [&](double x) {
    return (x - 2.5) * (x - 2.5) + 10.0;
});
double x_max_real = ternary_search_max_real(-10.0, 10.0, f_concave);

// 整数版 ([low, high] で最小値をとる x / {x, min_val} ペア取得)
long long x_int = ternary_search_int(-100LL, 100LL, [&](long long x) {
    return (x - 7) * (x - 7) + 3;
});
auto [best_x, best_val] = ternary_search_min_pair_int(-100LL, 100LL, f_int);
```

<details>
<summary><b>ソースコードを展開 (TernarySearch.hpp)</b></summary>

```cpp
#pragma once
#include <cassert>
#include <type_traits>
#include <utility>

using namespace std;

// ============================================================================
// 三分探索 (Ternary Search)
// ============================================================================
// ・下に凸 / 上に凸な単峰性関数 f(x) の極値 (最小値/最大値) を探索する。
// ・実数版: 反復回数固定 (デフォルト 100 回、精度 ~ (2/3)^100 ≈ 2.4e-18)。
// ・整数版: 幅が 2 以下になるまで 3 分割し、残った数点を全探索して境界バグを防止。
//
// 使用例:
//   double x = ternary_search_real(0.0, 10.0, [&](double x) { return (x - 2.5) * (x - 2.5); });
//   long long k = ternary_search_int(-100LL, 100LL, [&](long long x) { return (x - 7) * (x - 7); });
// ============================================================================

// --- 1. 実数版 (最小値) ---
template <typename T1, typename T2, typename F>
inline auto ternary_search_real(T1 low_in, T2 high_in, F f, int iter = 100) {
  using Real = common_type_t<T1, T2, double>;
  Real low = (Real)low_in;
  Real high = (Real)high_in;
  assert(low <= high);
  for (int i = 0; i < iter; ++i) {
    Real m1 = low + (high - low) / (Real)3.0;
    Real m2 = high - (high - low) / (Real)3.0;
    if (f(m1) < f(m2)) {
      high = m2;
    } else {
      low = m1;
    }
  }
  return (low + high) / (Real)2.0;
}

template <typename T1, typename T2, typename F>
inline auto ternary_search_min_pair_real(T1 low_in, T2 high_in, F f,
                                         int iter = 100) {
  auto x = ternary_search_real(low_in, high_in, f, iter);
  return make_pair(x, f(x));
}

// --- 2. 実数版 (最大値・上に凸) ---
template <typename T1, typename T2, typename F>
inline auto ternary_search_max_real(T1 low_in, T2 high_in, F f,
                                    int iter = 100) {
  using Real = common_type_t<T1, T2, double>;
  Real low = (Real)low_in;
  Real high = (Real)high_in;
  assert(low <= high);
  for (int i = 0; i < iter; ++i) {
    Real m1 = low + (high - low) / (Real)3.0;
    Real m2 = high - (high - low) / (Real)3.0;
    if (f(m1) > f(m2)) {
      high = m2;
    } else {
      low = m1;
    }
  }
  return (low + high) / (Real)2.0;
}

template <typename T1, typename T2, typename F>
inline auto ternary_search_max_pair_real(T1 low_in, T2 high_in, F f,
                                         int iter = 100) {
  auto x = ternary_search_max_real(low_in, high_in, f, iter);
  return make_pair(x, f(x));
}

// --- 3. 整数版 (最小値) ---
template <typename Int1, typename Int2, typename F>
inline auto ternary_search_min_pair_int(Int1 low_in, Int2 high_in, F f) {
  using Int = common_type_t<Int1, Int2>;
  Int low = (Int)low_in;
  Int high = (Int)high_in;
  assert(low <= high);
  while ((__int128)high - (__int128)low > 2) {
    __int128 d = ((__int128)high - (__int128)low) / 3;
    Int m1 = (Int)((__int128)low + d);
    Int m2 = (Int)((__int128)high - d);
    if (f(m1) < f(m2)) {
      high = m2;
    } else {
      low = m1;
    }
  }
  Int best_x = low;
  auto best_val = f(low);
  for (Int x = low + 1; x <= high; ++x) {
    auto val = f(x);
    if (val < best_val) {
      best_val = val;
      best_x = x;
    }
  }
  return make_pair(best_x, best_val);
}

template <typename Int1, typename Int2, typename F>
inline auto ternary_search_int(Int1 low_in, Int2 high_in, F f) {
  return ternary_search_min_pair_int(low_in, high_in, f).first;
}

// --- 4. 整数版 (最大値・上に凸) ---
template <typename Int1, typename Int2, typename F>
inline auto ternary_search_max_pair_int(Int1 low_in, Int2 high_in, F f) {
  using Int = common_type_t<Int1, Int2>;
  Int low = (Int)low_in;
  Int high = (Int)high_in;
  assert(low <= high);
  while ((__int128)high - (__int128)low > 2) {
    __int128 d = ((__int128)high - (__int128)low) / 3;
    Int m1 = (Int)((__int128)low + d);
    Int m2 = (Int)((__int128)high - d);
    if (f(m1) > f(m2)) {
      high = m2;
    } else {
      low = m1;
    }
  }
  Int best_x = low;
  auto best_val = f(low);
  for (Int x = low + 1; x <= high; ++x) {
    auto val = f(x);
    if (val > best_val) {
      best_val = val;
      best_x = x;
    }
  }
  return make_pair(best_x, best_val);
}

template <typename Int1, typename Int2, typename F>
inline auto ternary_search_max_int(Int1 low_in, Int2 high_in, F f) {
  return ternary_search_max_pair_int(low_in, high_in, f).first;
}
```

</details>

---

#### GoldenSectionSearch (黄金分割探索・フィボナッチ探索)
単峰性関数の極値を探索する際、前回評価した関数値を再利用することで 1 ステップあたりの関数呼び出しを **1 回のみ** に抑える高速極値探索ライブラリです（三分探索比で呼び出し回数を約 40〜50% 削減）。整数版では厳密なフィボナッチ探索を用い、評価済み整数を再評価しません。
- **ファイル**: `mylib/GoldenSectionSearch.hpp`
- **計算量**: 反復 $K$ 回で関数評価 $K + 2$ 回（整数版は $O(\log_\phi(R - L))$ 回評価）

```cpp
#include "mylib/GoldenSectionSearch.hpp"

// 実数版 (重い評価関数の最小化・最大化に最適)
double opt_x = golden_section_search_real(-10.0, 10.0, heavy_f, 80);
auto [xmax, vmax] = golden_section_search_max_pair_real(-10.0, 10.0, f_concave, 80);

// 整数版 (フィボナッチ探索・重み付き重複評価なし)
long long k_opt = golden_section_search_int(0LL, 1000000LL, f_int);
auto [kx, kv] = golden_section_search_min_pair_int(0LL, 1000000LL, f_int);
```

<details>
<summary><b>ソースコードを展開 (GoldenSectionSearch.hpp)</b></summary>

```cpp
#pragma once
#include <cassert>
#include <cmath>
#include <type_traits>
#include <utility>
#include <vector>

using namespace std;

// ============================================================================
// 黄金分割探索 / フィボナッチ探索 (Golden Section Search)
// ============================================================================
// ・三分探索と同じく単峰性関数の極値を求めるが、前回計算した評価値を再利用することで
//   各ステップの関数呼び出し回数を「1回」に抑える (関数評価コストを約 40〜50% 削減)。
// ・整数版では厳密な離散版であるフィボナッチ探索を用い、すべての整数点を最大 1 回のみ評価する。
//
// 使用例:
//   double x = golden_section_search_real(-10.0, 10.0, f, 80);
//   long long k = golden_section_search_int(0LL, 1000000LL, f_int);
// ============================================================================

namespace gss_internal {

template <typename Real, typename F, bool Maximize>
inline auto run_real(Real low, Real high, F f, int iter) {
  assert(low <= high);
  const Real phi = ((Real)1.0 + sqrt((Real)5.0)) / (Real)2.0;
  const Real r = (Real)1.0 / phi;

  Real x1 = high - r * (high - low);
  Real x2 = low + r * (high - low);
  auto f1 = f(x1);
  auto f2 = f(x2);

  for (int i = 0; i < iter; ++i) {
    bool go_left = Maximize ? (f1 > f2) : (f1 < f2);
    if (go_left) {
      high = x2;
      x2 = x1;
      f2 = f1;
      x1 = high - r * (high - low);
      f1 = f(x1);
    } else {
      low = x1;
      x1 = x2;
      f1 = f2;
      x2 = low + r * (high - low);
      f2 = f(x2);
    }
  }
  return (low + high) / (Real)2.0;
}

template <typename Int, typename F, bool Maximize>
inline auto run_int(Int low, Int high, F f) {
  assert(low <= high);
  __int128 n = (__int128)high - (__int128)low + 1;
  if (n <= 1) {
    return make_pair(low, f(low));
  }

  vector<__int128> fib = {0, 1, 1};
  while (fib.back() < n + 1) {
    fib.push_back(fib.back() + fib[fib.size() - 2]);
  }

  int k = (int)fib.size() - 1; // k >= 4
  __int128 L = -1;
  __int128 m1 = L + fib[k - 2];
  __int128 m2 = L + fib[k - 1];

  auto f1 = f((Int)((__int128)low + m1));
  using Val = decltype(f1);
  Val f2{};
  bool has_f2 = (m2 < n);
  if (has_f2) {
    f2 = f((Int)((__int128)low + m2));
  }

  Int best_x = (Int)((__int128)low + m1);
  Val best_val = f1;
  if (has_f2) {
    bool better = Maximize ? (f2 > best_val) : (f2 < best_val);
    if (better) {
      best_val = f2;
      best_x = (Int)((__int128)low + m2);
    }
  }

  while (k > 3) {
    bool go_left = !has_f2 || (Maximize ? (f1 > f2) : (f1 < f2));
    k--;
    if (go_left) {
      m2 = m1;
      f2 = f1;
      has_f2 = (m2 < n);
      m1 = L + fib[k - 2];
      if (k > 3) {
        f1 = f((Int)((__int128)low + m1));
        bool better = Maximize ? (f1 > best_val) : (f1 < best_val);
        if (better) {
          best_val = f1;
          best_x = (Int)((__int128)low + m1);
        }
      }
    } else {
      L = m1;
      m1 = m2;
      f1 = f2;
      m2 = L + fib[k - 1];
      has_f2 = (m2 < n);
      if (k > 3 && has_f2) {
        f2 = f((Int)((__int128)low + m2));
        bool better = Maximize ? (f2 > best_val) : (f2 < best_val);
        if (better) {
          best_val = f2;
          best_x = (Int)((__int128)low + m2);
        }
      }
    }
  }
  return make_pair(best_x, best_val);
}

} // namespace gss_internal

// --- 1. 実数版 (最小値) ---
template <typename T1, typename T2, typename F>
inline auto golden_section_search_real(T1 low, T2 high, F f, int iter = 100) {
  using Real = common_type_t<T1, T2, double>;
  return gss_internal::run_real<Real, F, false>((Real)low, (Real)high, f, iter);
}

template <typename T1, typename T2, typename F>
inline auto golden_section_search_min_pair_real(T1 low, T2 high, F f,
                                                int iter = 100) {
  auto x = golden_section_search_real(low, high, f, iter);
  return make_pair(x, f(x));
}

// --- 2. 実数版 (最大値・上に凸) ---
template <typename T1, typename T2, typename F>
inline auto golden_section_search_max_real(T1 low, T2 high, F f,
                                           int iter = 100) {
  using Real = common_type_t<T1, T2, double>;
  return gss_internal::run_real<Real, F, true>((Real)low, (Real)high, f, iter);
}

template <typename T1, typename T2, typename F>
inline auto golden_section_search_max_pair_real(T1 low, T2 high, F f,
                                                int iter = 100) {
  auto x = golden_section_search_max_real(low, high, f, iter);
  return make_pair(x, f(x));
}

// --- 3. 整数版 (最小値 / フィボナッチ探索) ---
template <typename Int1, typename Int2, typename F>
inline auto golden_section_search_min_pair_int(Int1 low, Int2 high, F f) {
  using Int = common_type_t<Int1, Int2>;
  return gss_internal::run_int<Int, F, false>((Int)low, (Int)high, f);
}

template <typename Int1, typename Int2, typename F>
inline auto golden_section_search_int(Int1 low, Int2 high, F f) {
  return golden_section_search_min_pair_int(low, high, f).first;
}

// --- 4. 整数版 (最大値・上に凸 / フィボナッチ探索) ---
template <typename Int1, typename Int2, typename F>
inline auto golden_section_search_max_pair_int(Int1 low, Int2 high, F f) {
  using Int = common_type_t<Int1, Int2>;
  return gss_internal::run_int<Int, F, true>((Int)low, (Int)high, f);
}

template <typename Int1, typename Int2, typename F>
inline auto golden_section_search_max_int(Int1 low, Int2 high, F f) {
  return golden_section_search_max_pair_int(low, high, f).first;
}
```

</details>

---

### 7. ユーティリティ (Utilities)

#### Util (ハッシュ・Top2・グリッド操作・整数安全演算・配列加工・ビット補助)
競技プログラミングで毎回手書きするとバグりやすい小粒なヘルパー関数・構造体を 1 本にまとめた軽量ヘッダーです（内部補助関数はすべて `private:` に隠蔽されています）。
- **ファイル**: `mylib/Util.hpp`

| カテゴリ | 関数・構造体 | 仕様・注意点 |
| :--- | :--- | :--- |
| **1. ハッシュ・Top2** | `SplitMix64` | 実行時ランダムソルト付き 64bit 耐衝突ハッシュ（`unordered_map<ll, V, SplitMix64>`） |
| | `PairHash` | `pair` / `tuple` / ネスト構造・基本型を `SplitMix64` で合成 |
| | `Top2<T, IS_MAX = true>` | `push(v)`, `clear()`, `first`, `second`, `has_first`, `has_second` |
| | `Top2WithId<T, Id = int, IS_MAX = true>` | 異なる ID の上位 2 値管理（同 ID は良い方で更新）。`push(v, id)`, `has_except(ex)`, `best_except(ex)` |
| **2. グリッド操作** | `rotate90(g)` / `rotate90_ccw(g)` / `rotate180(g)` | `vector<string>` / `vector<vector<T>>`・長方形 $H \times W$・空グリッド両対応（時計回り・反時計回り・180 度） |
| | `flip_h(g)` / `flip_v(g)` / `transpose(g)` | 左右反転・上下反転・転置（長方形・空グリッド対応） |
| | `trim_grid(g, empty_val)` | 外周の `empty_val` のみの行・列を削る（全空白なら空 `vector`） |
| | `in_grid(r, c, h, w)` | `0 <= r < h && 0 <= c < w` 判定 |
| **3. 整数・オーバーフロー安全演算** | `floor_div(a, b)` / `ceil_div(a, b)` | 負数でも数学どおりの床・天井除算（`b != 0` を `assert`） |
| | `safe_mod(a, m)` | `0 <= res < m` を返す余り（`m > 0` を `assert`） |
| | `isqrt(n)` / `icbrt(n)` | `__int128_t` 上下補正により `LLONG_MAX` まで誤差ゼロ（`n >= 0` を `assert`） |
| | `sat_add(a, b, lim)` / `sat_mul(a, b, lim)` / `sat_pow(a, e, lim)` | 上限 `lim` でクリップする非負飽和演算（`sat_mul` は `__int128_t` 使用） |
| **4. 配列・文字列加工** | `rle(s)` / `rle(v)` | `string` / `vector<T>` のランレングス圧縮（空なら空 `vector`） |
| | `argsort(v, descending = false)` | `std::stable_sort` で値順の元添字列を返す |
| | `inv_perm(p)` | `0..n-1` 順列の逆置換（`inv[p[i]] = i`） |
| | `unique_sorted(v)` | ソート＋重複削除した配列を返す |
| | `count_in_range(sorted_v, l, r)` | ソート済み配列で `l <= x < r` の個数（`!(l < r)` なら `0`） |
| **5. ビット・DP 補助** | `make_vec<T>(init, d1, d2, ...)` | 任意の次元の `vector` を 1 行で初期化 |
| | `for_submasks(mask, f, include_empty = true)` | `mask >= 0` の部分集合を降順列挙 |
| | `next_combination(mask)` | Gosper's Hack による同じ popcount の次ビット集合（`mask > 0` を `assert`） |
| | `to_base(n, base)` / `from_base(digits, base)` | **MSB-first** の $B$ 進展開（`n == 0` は `{0}`）・復元（`base >= 2`） |

```cpp
#include "mylib/Util.hpp"

// 1. ハッシュ・Top2
std::unordered_map<std::pair<int, int>, int, PairHash> mp;
Top2WithId<long long, int, true> top;
top.push(10, 0);
top.push(20, 1);
long long best_other = top.best_except(1); // 10

// 2. グリッド操作
auto rot = rotate90(grid);
auto trimmed = trim_grid(grid, '.');

// 3. 整数安全演算
long long q = floor_div(-7, 3);            // -3
long long r = isqrt(1000000000000000000LL);
long long p = sat_pow(2, 62, 1000000000000000000LL);

// 4. 配列・文字列加工
auto runs = rle(std::string("aaabbc"));    // {('a',3), ('b',2), ('c',1)}
auto ord = argsort(a);
auto cnt = count_in_range(unique_sorted(a), 2, 10);

// 5. ビット・DP 補助
auto dp = make_vec<long long>(-1, H + 1, W + 1, 2);
for_submasks(mask, [&](int sub) { /* ... */ });
auto digits = to_base(13, 2);              // {1, 1, 0, 1}
```

<details>
<summary><b>ソースコードを展開 (Util.hpp)</b></summary>

```cpp
#pragma once
#include <algorithm>
#include <cassert>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <numeric>
#include <string>
#include <tuple>
#include <type_traits>
#include <utility>
#include <vector>

// ============================================================================
// 小粒ユーティリティ集 (Util.hpp)
// ============================================================================
// 1. ハッシュ・上位 2 つ管理
//    - SplitMix64 / PairHash / Top2<T, IS_MAX> / Top2WithId<T, Id, IS_MAX>
// 2. グリッド操作 (vector<string> / vector<vector<T>>・長方形・空対応)
//    - rotate90 / rotate90_ccw / rotate180 / flip_h / flip_v / transpose
//    - trim_grid / in_grid
// 3. 整数・オーバーフロー安全演算
//    - floor_div / ceil_div / safe_mod / isqrt / icbrt
//    - sat_add / sat_mul / sat_pow
// 4. 配列・文字列の定番加工
//    - rle / argsort / inv_perm / unique_sorted / count_in_range
// 5. ビット・DP 補助
//    - make_vec / for_submasks / next_combination / to_base / from_base
// ============================================================================

// ----------------------------------------------------------------------------
// 1. ハッシュ・上位 2 つ管理
// ----------------------------------------------------------------------------
struct SplitMix64 {
private:
  static std::uint64_t fixed_random() {
    static const std::uint64_t r = static_cast<std::uint64_t>(
        std::chrono::steady_clock::now().time_since_epoch().count());
    return r;
  }

  static std::uint64_t splitmix64(std::uint64_t x) {
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
  }

public:
  std::size_t operator()(std::uint64_t x) const {
    return static_cast<std::size_t>(splitmix64(x + fixed_random()));
  }
};

struct PairHash {
private:
  static std::uint64_t mix(std::uint64_t seed, std::uint64_t v) {
    SplitMix64 h;
    std::uint64_t hv = static_cast<std::uint64_t>(h(v));
    return seed ^ (hv + 0x9e3779b97f4a7c15ULL + (seed << 6) + (seed >> 2));
  }

  template <class A, class B>
  static std::uint64_t hash_one(const std::pair<A, B> &p);

  template <class... Ts>
  static std::uint64_t hash_one(const std::tuple<Ts...> &t);

  template <class T>
  static std::uint64_t hash_one(const T &x) {
    SplitMix64 h;
    return static_cast<std::uint64_t>(
        h(static_cast<std::uint64_t>(std::hash<T>{}(x))));
  }

  template <class Tuple, std::size_t... Is>
  static std::uint64_t hash_tuple_impl(const Tuple &t,
                                       std::index_sequence<Is...>) {
    std::uint64_t seed = 0;
    ((seed = mix(seed, hash_one(std::get<Is>(t)))), ...);
    return seed;
  }

public:
  template <class T>
  std::size_t operator()(const T &x) const {
    return static_cast<std::size_t>(hash_one(x));
  }
};

template <class A, class B>
inline std::uint64_t PairHash::hash_one(const std::pair<A, B> &p) {
  std::uint64_t seed = mix(0, hash_one(p.first));
  return mix(seed, hash_one(p.second));
}

template <class... Ts>
inline std::uint64_t PairHash::hash_one(const std::tuple<Ts...> &t) {
  return hash_tuple_impl(t, std::index_sequence_for<Ts...>{});
}

template <class T, bool IS_MAX = true>
struct Top2 {
private:
  static bool better(const T &a, const T &b) {
    return IS_MAX ? (a > b) : (a < b);
  }

public:
  T first{};
  T second{};
  bool has_first = false;
  bool has_second = false;

  void clear() {
    has_first = false;
    has_second = false;
  }

  void push(const T &v) {
    if (!has_first || better(v, first)) {
      if (has_first) {
        second = first;
        has_second = true;
      }
      first = v;
      has_first = true;
    } else if (!has_second || better(v, second)) {
      second = v;
      has_second = true;
    }
  }
};

template <class T, class Id = int, bool IS_MAX = true>
struct Top2WithId {
private:
  static bool better(const T &a, const T &b) {
    return IS_MAX ? (a > b) : (a < b);
  }

public:
  T val1{};
  T val2{};
  Id id1{};
  Id id2{};
  bool has1 = false;
  bool has2 = false;

  void clear() {
    has1 = false;
    has2 = false;
  }

  void push(const T &v, const Id &id) {
    if (has1 && id1 == id) {
      if (better(v, val1)) val1 = v;
      return;
    }
    if (has2 && id2 == id) {
      if (!better(v, val2)) return;
      if (better(v, val1)) {
        val2 = val1;
        id2 = id1;
        val1 = v;
        id1 = id;
      } else {
        val2 = v;
      }
      return;
    }
    if (!has1 || better(v, val1)) {
      if (has1) {
        val2 = val1;
        id2 = id1;
        has2 = true;
      }
      val1 = v;
      id1 = id;
      has1 = true;
    } else if (!has2 || better(v, val2)) {
      val2 = v;
      id2 = id;
      has2 = true;
    }
  }

  bool has_except(const Id &ex) const {
    if (has1 && id1 != ex) return true;
    if (has2 && id2 != ex) return true;
    return false;
  }

  T best_except(const Id &ex) const {
    assert(has_except(ex));
    return (has1 && id1 != ex) ? val1 : val2;
  }
};

// ----------------------------------------------------------------------------
// 2. グリッド操作 (vector<string> / vector<vector<T>>・長方形・空グリッド対応)
// ----------------------------------------------------------------------------
template <class Grid>
Grid rotate90(const Grid &g) {
  if (g.empty() || g[0].empty()) return {};
  const std::size_t h = g.size();
  const std::size_t w = g[0].size();
  using Row = typename Grid::value_type;
  using Elem = typename Row::value_type;
  Grid res(w, Row(h, Elem{}));
  for (std::size_t r = 0; r < h; ++r) {
    for (std::size_t c = 0; c < w; ++c) {
      res[c][h - 1 - r] = g[r][c];
    }
  }
  return res;
}

template <class Grid>
Grid rotate90_ccw(const Grid &g) {
  if (g.empty() || g[0].empty()) return {};
  const std::size_t h = g.size();
  const std::size_t w = g[0].size();
  using Row = typename Grid::value_type;
  using Elem = typename Row::value_type;
  Grid res(w, Row(h, Elem{}));
  for (std::size_t r = 0; r < h; ++r) {
    for (std::size_t c = 0; c < w; ++c) {
      res[w - 1 - c][r] = g[r][c];
    }
  }
  return res;
}

template <class Grid>
Grid rotate180(const Grid &g) {
  if (g.empty() || g[0].empty()) return {};
  Grid res = g;
  std::reverse(res.begin(), res.end());
  for (auto &row : res) std::reverse(row.begin(), row.end());
  return res;
}

template <class Grid>
Grid flip_h(const Grid &g) {
  Grid res = g;
  for (auto &row : res) std::reverse(row.begin(), row.end());
  return res;
}

template <class Grid>
Grid flip_v(const Grid &g) {
  Grid res = g;
  std::reverse(res.begin(), res.end());
  return res;
}

template <class Grid>
Grid transpose(const Grid &g) {
  if (g.empty() || g[0].empty()) return {};
  const std::size_t h = g.size();
  const std::size_t w = g[0].size();
  using Row = typename Grid::value_type;
  using Elem = typename Row::value_type;
  Grid res(w, Row(h, Elem{}));
  for (std::size_t r = 0; r < h; ++r) {
    for (std::size_t c = 0; c < w; ++c) {
      res[c][r] = g[r][c];
    }
  }
  return res;
}

template <class Grid, class Elem>
Grid trim_grid(const Grid &g, const Elem &empty_val) {
  if (g.empty() || g[0].empty()) return {};
  const std::size_t h = g.size();
  const std::size_t w = g[0].size();
  std::size_t rmin = h, rmax = 0, cmin = w, cmax = 0;
  bool found = false;
  for (std::size_t r = 0; r < h; ++r) {
    for (std::size_t c = 0; c < w; ++c) {
      if (g[r][c] != empty_val) {
        if (!found) {
          rmin = rmax = r;
          cmin = cmax = c;
          found = true;
        } else {
          rmin = std::min(rmin, r);
          rmax = std::max(rmax, r);
          cmin = std::min(cmin, c);
          cmax = std::max(cmax, c);
        }
      }
    }
  }
  if (!found) return {};
  Grid res;
  res.reserve(rmax - rmin + 1);
  for (std::size_t r = rmin; r <= rmax; ++r) {
    res.emplace_back(g[r].begin() + static_cast<std::ptrdiff_t>(cmin),
                     g[r].begin() + static_cast<std::ptrdiff_t>(cmax + 1));
  }
  return res;
}

inline bool in_grid(long long r, long long c, long long h, long long w) {
  return 0 <= r && r < h && 0 <= c && c < w;
}

// ----------------------------------------------------------------------------
// 3. 整数・オーバーフロー安全演算
// ----------------------------------------------------------------------------
inline long long floor_div(long long a, long long b) {
  assert(b != 0);
  long long q = a / b;
  long long r = a % b;
  if (r != 0 && ((a < 0) != (b < 0))) --q;
  return q;
}

inline long long ceil_div(long long a, long long b) {
  assert(b != 0);
  long long q = a / b;
  long long r = a % b;
  if (r != 0 && ((a < 0) == (b < 0))) ++q;
  return q;
}

inline long long safe_mod(long long a, long long m) {
  assert(m > 0);
  long long r = a % m;
  if (r < 0) r += m;
  return r;
}

inline long long isqrt(long long n) {
  assert(n >= 0);
  long long x = static_cast<long long>(std::sqrt(static_cast<long double>(n)));
  while (x > 0 && static_cast<__int128_t>(x) * x > n) --x;
  while (static_cast<__int128_t>(x + 1) * (x + 1) <= n) ++x;
  return x;
}

inline long long icbrt(long long n) {
  assert(n >= 0);
  long long x = static_cast<long long>(std::cbrt(static_cast<long double>(n)));
  while (x > 0 && static_cast<__int128_t>(x) * x * x > n) --x;
  while (static_cast<__int128_t>(x + 1) * (x + 1) * (x + 1) <= n) ++x;
  return x;
}

inline long long sat_add(long long a, long long b, long long lim) {
  assert(a >= 0 && b >= 0 && lim >= 0);
  if (a >= lim || b >= lim - a) return lim;
  return a + b;
}

inline long long sat_mul(long long a, long long b, long long lim) {
  assert(a >= 0 && b >= 0 && lim >= 0);
  __int128_t p = static_cast<__int128_t>(a) * static_cast<__int128_t>(b);
  return (p >= lim) ? lim : static_cast<long long>(p);
}

inline long long sat_pow(long long a, long long e, long long lim) {
  assert(a >= 0 && e >= 0 && lim >= 0);
  if (lim == 0) return 0;
  long long res = 1;
  long long base = (a >= lim) ? lim : a;
  while (e > 0) {
    if (e & 1) res = sat_mul(res, base, lim);
    e >>= 1;
    if (e > 0) base = sat_mul(base, base, lim);
  }
  return res;
}

// ----------------------------------------------------------------------------
// 4. 配列・文字列の定番加工
// ----------------------------------------------------------------------------
inline std::vector<std::pair<char, int>> rle(const std::string &s) {
  std::vector<std::pair<char, int>> res;
  for (char c : s) {
    if (res.empty() || res.back().first != c) {
      res.emplace_back(c, 1);
    } else {
      ++res.back().second;
    }
  }
  return res;
}

template <class T>
std::vector<std::pair<T, int>> rle(const std::vector<T> &v) {
  std::vector<std::pair<T, int>> res;
  for (const T &x : v) {
    if (res.empty() || !(res.back().first == x)) {
      res.emplace_back(x, 1);
    } else {
      ++res.back().second;
    }
  }
  return res;
}

template <class T>
std::vector<int> argsort(const std::vector<T> &v, bool descending = false) {
  std::vector<int> ord(v.size());
  std::iota(ord.begin(), ord.end(), 0);
  if (descending) {
    std::stable_sort(ord.begin(), ord.end(),
                     [&](int i, int j) { return v[i] > v[j]; });
  } else {
    std::stable_sort(ord.begin(), ord.end(),
                     [&](int i, int j) { return v[i] < v[j]; });
  }
  return ord;
}

inline std::vector<int> inv_perm(const std::vector<int> &p) {
  const int n = static_cast<int>(p.size());
  std::vector<int> inv(n, -1);
  for (int i = 0; i < n; ++i) {
    assert(0 <= p[i] && p[i] < n);
    assert(inv[p[i]] == -1);
    inv[p[i]] = i;
  }
  return inv;
}

template <class T>
std::vector<T> unique_sorted(std::vector<T> v) {
  std::sort(v.begin(), v.end());
  v.erase(std::unique(v.begin(), v.end()), v.end());
  return v;
}

template <class T>
std::size_t count_in_range(const std::vector<T> &sorted_v, const T &l,
                           const T &r) {
  if (!(l < r)) return 0;
  return static_cast<std::size_t>(
      std::lower_bound(sorted_v.begin(), sorted_v.end(), r) -
      std::lower_bound(sorted_v.begin(), sorted_v.end(), l));
}

// ----------------------------------------------------------------------------
// 5. ビット・DP 補助
// ----------------------------------------------------------------------------
template <class T, class Head, class... Tail>
auto make_vec(const T &init, Head d, Tail... dims) {
  if constexpr (sizeof...(Tail) == 0) {
    return std::vector<T>(static_cast<std::size_t>(d), init);
  } else {
    return std::vector(static_cast<std::size_t>(d), make_vec(init, dims...));
  }
}

template <class F>
void for_submasks(int mask, F &&f, bool include_empty = true) {
  assert(mask >= 0);
  for (int s = mask;; s = (s - 1) & mask) {
    if (s == 0 && !include_empty) break;
    f(s);
    if (s == 0) break;
  }
}

inline unsigned long long next_combination(unsigned long long mask) {
  assert(mask > 0);
  unsigned long long c = mask & (~mask + 1ULL);
  unsigned long long r = mask + c;
  return (((r ^ mask) >> 2) / c) | r;
}

inline std::vector<int> to_base(long long n, int base) {
  assert(n >= 0 && base >= 2);
  if (n == 0) return {0};
  std::vector<int> digits;
  while (n > 0) {
    digits.push_back(static_cast<int>(n % base));
    n /= base;
  }
  std::reverse(digits.begin(), digits.end());
  return digits;
}

inline long long from_base(const std::vector<int> &digits, int base) {
  assert(base >= 2);
  long long res = 0;
  for (int d : digits) {
    res = res * base + d;
  }
  return res;
}
```

</details>
---

## 一括インクルード (All.hpp)

全ライブラリを一括でインクルードするためのヘッダーファイルです。

<details>
<summary><b>ソースコードを展開 (All.hpp)</b></summary>

```cpp
#pragma once

#include "BellmanFord.hpp"
#include "BiCoef.hpp"
#include "BIT2D.hpp"
#include "CHT.hpp"
#include "CartesianTree.hpp"
#include "CircularLazySegTree.hpp"
#include "CoordinateCompression.hpp"
#include "DifferenceConstraints.hpp"
#include "Dijkstra.hpp"
#include "DisjointSparseTable.hpp"
#include "DoubleRollingHash.hpp"
#include "DynamicSegTree.hpp"
#include "DynamicSegTree2D.hpp"
#include "DynamicStringTreap.hpp"
#include "EulerTour.hpp"
#include "FPS.hpp"
#include "FunctionalGraph.hpp"
#include "Geometry.hpp"
#include "GoldenSectionSearch.hpp"
#include "HLD.hpp"
#include "IntervalSet.hpp"
#include "LazyDynamicSegTree.hpp"
#include "LazyDynamicSegTree2D.hpp"
#include "LazyPersistentSegTree.hpp"
#include "LazyPersistentSegTree2D.hpp"
#include "LazySqrtDecomposition.hpp"
#include "LowestCommonAncestor.hpp"
#include "Manacher.hpp"
#include "Matrix.hpp"
#include "MergeSortTree.hpp"
#include "MergeTechnique.hpp"
#include "MinPlusConvolution.hpp"
#include "MosAlgorithm.hpp"
#include "MultiDimensionalCumulativeSum.hpp"
#include "NumberTheory.hpp"
#include "OrderStatisticSet.hpp"
#include "OsakSieve.hpp"
#include "PersistentSegTree.hpp"
#include "PersistentSegTree2D.hpp"
#include "Prime.hpp"
#include "Rerooting.hpp"
#include "SegTree2D.hpp"
#include "SegTreeBeats.hpp"
#include "SparseTable.hpp"
#include "SqrtDecomposition.hpp"
#include "SqrtTree.hpp"
#include "SuffixAutomaton.hpp"
#include "TernarySearch.hpp"
#include "TopologicalSort.hpp"
#include "TreeDiameter.hpp"
#include "TreeMo.hpp"
#include "Trie.hpp"
#include "TwelvefoldWay.hpp"
#include "TwoPointers.hpp"
#include "UnionFind.hpp"
#include "Util.hpp"
#include "WaveletMatrix.hpp"
#include "WeightedUnionFind.hpp"
#include "ZeroOneBFS.hpp"
#include "ZobristHash.hpp"
```

</details>

---

## 使い方と環境設定

### 1. 全ライブラリの一括インクルード
コンテスト環境で手軽にすべてのライブラリを読み込むには、プロジェクトルートの `mylib.hpp` または `mylib/All.hpp` をインクルードしてください。

```cpp
#include "mylib/All.hpp"
// または
#include "mylib.hpp"
```

### 2. 個別インクルード
ライブラリの依存関係は極小に設計されているため、必要なファイルのみを単体でインクルードして提出コードを軽量に保つことができます。

```cpp
#include "mylib/DisjointSparseTable.hpp"
#include "mylib/NumberTheory.hpp"
```

### 3. コンパイル要件
- **C++ 標準**: C++17 以上
- **依存関係**: Standard Template Library (STL)。AtCoder Library (ACL) と併用可能。
