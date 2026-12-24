# `SuffixAutomaton` / `MapSuffixAutomaton` (`mylib/SuffixAutomaton.hpp`) 説明書・レシピ集

文字列や汎用列 `vector<T>` の **すべての部分文字列（連続）** を、状態数最大 $2N - 1$・遷移数最大 $3N - 4$ のコンパクトな DAG に圧縮して保持する **接尾辞オートマトン (Suffix Automaton / SAM)** ライブラリです。

---

## 1. 導入と 2 クラスの使い分け

```cpp
#include "mylib/SuffixAutomaton.hpp" // または #include "mylib/All.hpp"
```

用途に合わせて 2 種類を使い分けます（内部構造体 `State` やキャッシュ配列はすべて `private:` に隠蔽されています）。

| クラス | 遷移の持ち方 | 構築計算量 | どんなときに使うか |
| :--- | :--- | :--- | :--- |
| `SuffixAutomaton<SIGMA = 26, BASE = 'a'>` | `std::array<int, SIGMA>` | $O(N)$（クローン時はサイズ `SIGMA` コピー） | **文字種が固定かつ小さいとき（第一選択）**。遷移が $O(1)$ で非常に高速 |
| `MapSuffixAutomaton<T = char>` | `std::map<T, int>` | $O(N \log |\Sigma|)$ | 英大文字・小文字・記号の混在 `std::string` や、整数列 `std::vector<int>` を扱うとき |

### テンプレート指定の例（高速版）
- 英小文字 `'a'..'z'`: `SuffixAutomaton sam(s);`（デフォルト `<26, 'a'>`）
- 英大文字 `'A'..'Z'`: `SuffixAutomaton<26, 'A'> sam(s);`
- 数字 `'0'..'9'`: `SuffixAutomaton<10, '0'> sam(s);`
- ASCII 全般: `SuffixAutomaton<128, 0> sam(s);`

> [!TIP] `reserve(n)` の推奨
> 1文字ずつ `extend(ch)` で構築する場合は、事前に `sam.reserve(N);` を呼んでおくと再確保（メモリコピー）を防げます（最大状態数 $2N + 2$ 分を確保）。文字列・`vector` を渡すコンストラクタでは内部で自動的に `reserve` します。

---

## 2. SAM の仕組みと内部概念

SAM を応用 DP で使いこなすには、**「1つの状態 `v` が何を表しているか」** と **「2つのグラフ構造」** を押さえておくだけで十分です。

### 2.1 1つの状態 `v` = 「同じ終了位置集合 (`endpos`) を持つ部分文字列のグループ」
- ある状態 `v` に属する部分文字列は、**すべて互いに接尾辞（suffix）の関係**にあり、その長さは **連続する区間 `[state_min_len(v), state_len(v)]`** になります。
- 状態 `v`（`v >= 1`）が代表する **異なる部分文字列の個数** は常に：
  $$\text{state\_len}(v) - \text{state\_len}(\text{state\_link}(v)) = \text{state\_len}(v) - \text{state\_min\_len}(v) + 1$$
- したがって `distinct_substrings()` は全状態のこの値の総和です（`extend()` 時に $O(1)$ で差分更新されます）。

### 2.2 2つのグラフ構造
1. **遷移 DAG（`state_next` / `state_transitions`）**
   - 根 `0`（空文字列）から任意のパスを辿ると、**`S` のすべての部分文字列と 1 対 1 に対応**します。
   - 文字 `c` で遷移する = **末尾に `c` を 1 文字追加**する。
   - 辞書順 $k$ 番目・最小循環シフト・存在しない最短文字列・LCS などはすべてこの DAG 上で解きます。
2. **Suffix Link Tree（`state_link` / `suffix_link_tree()`）**
   - 状態 `v` の `link` は、**`v` の最短部分文字列から先頭を削ったときに属する親状態**を指します（`link` を辿る = **先頭から文字を削る**）。
   - 全状態の `link` は根 `0` をルートとする木になり、**本質的に反転文字列 `rev(S)` の Suffix Tree と同型**です。
   - 出現回数 `occ` はこの木の **部分木和（葉側＝長い方から `link` 側へ集約）** で求めます。

### 2.3 具体例：`S = "ababa"` の全状態テーブル
実際に `SuffixAutomaton sam("ababa");` を構築すると、状態数は **6**、異なる部分文字列数は **9**（`a, ab, aba, abab, ababa, b, ba, bab, baba`）になります。

| 状態 `v` | 属する部分文字列 | `state_len` | `state_min_len` | `state_link` | `state_occ` | `state_first_pos`（終了位置） | 遷移（`state_next`） |
| :---: | :--- | :---: | :---: | :---: | :---: | :---: | :--- |
| `0` | `""`（空文字列） | `0` | `0` | `-1` | `5` | `-1` | `a→1`, `b→2` |
| `1` | `"a"` | `1` | `1` | `0` | `3` | `0` | `b→2` |
| `2` | `"b"`, `"ab"` | `2` | `1` | `0` | `2` | `1` | `a→3` |
| `3` | `"ba"`, `"aba"` | `3` | `2` | `1` | `2` | `2` | `b→4` |
| `4` | `"bab"`, `"abab"` | `4` | `3` | `2` | `1` | `3` | `a→5` |
| `5` | `"baba"`, `"ababa"` | `5` | `4` | `3` | `1` | `4` | （なし） |

---

## 3. 公開 API 完全リファレンス

### 3.1 構築・基本情報

| メソッド | 意味・戻り値 | 計算量 |
| :--- | :--- | :--- |
| `SuffixAutomaton()` / `MapSuffixAutomaton()` | 空の SAM を生成（根状態 `0` のみ） | $O(1)$ |
| `SuffixAutomaton(s)` | 文字列 `s` から直接構築（自動で `reserve`） | $O(\|s\|)$ |
| `MapSuffixAutomaton(s)` / `(v)` / `(first, last)` | `string`（`T=char` 時）・`vector<T>`・イテレータ範囲から構築 | $O(N \log \|\Sigma\|)$ |
| `clear()` | 空状態へリセット | $O(1)$ |
| `reserve(n)` | 状態配列を `2*n + 2` 分事前確保 | $O(n)$ |
| `extend(c)` | 末尾に 1 文字/1 要素を追加し、**追加後の状態 ID (`last`)** を返す | 償却 $O(1)$ / $O(\log \|\Sigma\|)$ |
| `extend(s)` / `(v)` / `(first, last)` | 列をまとめて末尾に追加（`Map` 版は `vector<T>` / イテレータ対応） | $O(\|s\|)$ / $O(\|s\| \log \|\Sigma\|)$ |
| `length()` | 追加済み文字数 $N$（`long long`） | $O(1)$ |
| `state_count()` | 現在の状態数（根 `0` を含む） | $O(1)$ |
| `distinct_substrings()` | **空でない**異なる部分文字列の総数（オンライン取得可） | $O(1)$ |

### 3.2 クエリ系メソッド

| メソッド | 意味・仕様 | 計算量（初回のみ前計算あり） |
| :--- | :--- | :--- |
| `contains(p)` | 部分文字列 `p` を含むか（`true` / `false`） | $O(\|P\|)$ / $O(\|P\| \log \|\Sigma\|)$ |
| `count_occurrences(p)` | `p` の出現回数（未存在 `0`、**空列は `n + 1`**） | $O(\|P\|)$（初回 $O(N)$ キャッシュ） |
| `first_occurrence(p)` | `p` の初回出現の **0-indexed 開始位置**（未存在 `-1`、空列 `0`） | $O(\|P\|)$ / $O(\|P\| \log \|\Sigma\|)$ |
| `longest_common_substring(t)` | `{len, pos_in_sam, pos_in_t}` を返す（共通部分なしは `{0, 0, 0}`） | $O(\|t\|)$ / $O(\|t\| \log \|\Sigma\|)$ |
| `kth_distinct_substring(k)` | 辞書順 `k` 番目（**1-indexed**）の異なる非空部分文字列 `string`（`1 <= k <= distinct_substrings()`） | 初回 $O(N \|\Sigma\|)$、クエリ $O(\|\text{ans}\|)$ |
| `kth_distinct_substring_vec(k)` | `MapSuffixAutomaton` 専用。`vector<T>` 版 | 初回 $O(N)$、クエリ $O(\|\text{ans}\| \log \|\Sigma\|)$ |

※ `MapSuffixAutomaton` では `contains` / `count_occurrences` / `first_occurrence` / `longest_common_substring` のすべてで、`string`（`T=char` 時）・`vector<T>`・イテレータ範囲 `(first, last)` を受け取れます。

### 3.3 状態・構造アクセサ（応用 DP 用）

| メソッド | 意味・注意点 | 計算量 |
| :--- | :--- | :--- |
| `topo_order()` | 全状態 ID を `state_len` 昇順に並べた `const vector<int>&`。<br>**逆順（`sz-1` → `0`）** に回すと、遷移 DAG の子→親 DP も Suffix Link Tree の子→親集約もそのまま書ける | 初回 $O(N)$（キャッシュ） |
| `suffix_link_tree()` | 根 `0` の Suffix Link Tree の隣接リスト（`vector<vector<int>>`、親→子方向） | $O(N)$ |
| `state_len(v)` | 状態 `v` に属する**最長**部分文字列の長さ | $O(1)$ |
| `state_min_len(v)` | 状態 `v` に属する**最短**部分文字列の長さ（`v==0` は `0`） | $O(1)$ |
| `state_link(v)` | 状態 `v` の Suffix Link 親（`v==0` は `-1`） | $O(1)$ |
| `state_occ(v)` | 状態 `v` の出現回数（**`v==0` は `n` になる**） | 初回 $O(N)$（キャッシュ） |
| `state_first_pos(v)` | 初回出現の **0-indexed 終了位置**（開始位置は `state_first_pos(v) - len + 1`、`v==0` は `-1`） | $O(1)$ |
| `state_next(v, ch)` | 状態 `v` から文字/要素 `ch` での遷移先状態 ID（なければ `-1`。固定配列版で範囲外文字も安全に `-1`） | $O(1)$ / $O(\log \|\Sigma\|)$ |
| `state_transitions(v)` | 固定配列版は `const array<int, SIGMA>&`、`Map` 版は `const map<T, int>&` | $O(1)$ |

---

## 4. 実践レシピ集（すべて動作確認済み）

### レシピ 1：オンラインで異なる部分文字列数を追う
`distinct_substrings()` だけはキャッシュを使わず $O(1)$ で返るため、1 文字ずつ追加しながらでも全体 $O(N)$ です。

```cpp
SuffixAutomaton sam;
sam.reserve(s.size());
for (char c : s) {
  sam.extend(c);
  long long kinds = sam.distinct_substrings();
  // "ababa" なら 1, 3, 5, 7, 9
}
```

### レシピ 2：異なる部分文字列の長さ総和 ＆ 長さごとの個数（いもす法）
各状態 `v >= 1` が長さ区間 `[lo, hi]` を 1 つずつカバーしている性質を使います。

```cpp
SuffixAutomaton sam(s);
int n = (int)s.size();
std::vector<long long> diff(n + 2, 0);
long long total_len = 0;

for (int v = 1; v < sam.state_count(); ++v) {
  long long lo = sam.state_min_len(v);
  long long hi = sam.state_len(v);
  diff[lo] += 1;
  diff[hi + 1] -= 1;
  total_len += (lo + hi) * (hi - lo + 1) / 2;
}

std::vector<long long> cnt_by_len(n + 1, 0);
for (int len = 1; len <= n; ++len) {
  cnt_by_len[len] = cnt_by_len[len - 1] + diff[len];
}
```

### レシピ 3：$\max(\text{部分文字列の長さ} \times \text{出現回数})$
同じ状態内の部分文字列は出現回数がすべて等しいため、最長の `state_len(v)` だけ見ればよいです。

```cpp
SuffixAutomaton sam(s);
long long ans = 0;
for (int v = 1; v < sam.state_count(); ++v) {
  ans = std::max(ans, 1LL * sam.state_len(v) * sam.state_occ(v));
}
```

### レシピ 4：3 つ以上の文字列の最長共通部分文字列 (Multiple LCS)
`strs[0]` で SAM を作り、残りの文字列それぞれについて状態ごとの最大一致長を `topo_order()` 逆順で伝播させます。

```cpp
SuffixAutomaton sam(strs[0]);
int sz = sam.state_count();
const auto &topo = sam.topo_order();
std::vector<int> best(sz);
for (int v = 0; v < sz; ++v) best[v] = sam.state_len(v);

for (size_t i = 1; i < strs.size(); ++i) {
  std::vector<int> cur(sz, 0);
  int v = 0, l = 0;
  for (char ch : strs[i]) {
    while (v != 0 && sam.state_next(v, ch) == -1) {
      v = sam.state_link(v);
      l = sam.state_len(v);
    }
    int nxt = sam.state_next(v, ch);
    if (nxt != -1) { v = nxt; ++l; }
    cur[v] = std::max(cur[v], l);
  }
  for (int idx = sz - 1; idx >= 1; --idx) {
    int u = topo[idx];
    int p = sam.state_link(u);
    cur[p] = std::max(cur[p], std::min(cur[u], sam.state_len(p)));
  }
  for (int u = 0; u < sz; ++u) best[u] = std::min(best[u], cur[u]);
}

int lcs_len = 0, lcs_state = 0;
for (int v = 1; v < sz; ++v) {
  if (best[v] > lcs_len) { lcs_len = best[v]; lcs_state = v; }
}
// 復元: strs[0].substr(sam.state_first_pos(lcs_state) - lcs_len + 1, lcs_len)
```

### レシピ 5：最小循環シフト（$O(N |\Sigma|)$）
`s + s` で SAM を構築し、根 `0` から「存在する最小の文字遷移」を $N$ 回辿るだけです。

```cpp
int n = (int)s.size();
SuffixAutomaton sam(s + s);
std::string min_shift;
min_shift.reserve(n);
int v = 0;
for (int step = 0; step < n; ++step) {
  for (int c = 0; c < 26; ++c) {
    char ch = char('a' + c);
    int to = sam.state_next(v, ch);
    if (to != -1) {
      min_shift.push_back(ch);
      v = to;
      break;
    }
  }
}
// "cabab" -> "ababc"
```

### レシピ 6：重複あり辞書順 $k$ 番目の部分文字列
`kth_distinct_substring` は重複なしですが、`topo_order()` 逆順 DP で `state_occ(v)` を重みにすれば重複あり版も簡単に書けます。

```cpp
SuffixAutomaton sam(s);
int sz = sam.state_count();
const auto &topo = sam.topo_order();
std::vector<long long> dp(sz, 0);
for (int idx = sz - 1; idx >= 0; --idx) {
  int v = topo[idx];
  dp[v] = (v == 0 ? 0 : sam.state_occ(v));
  for (int c = 0; c < 26; ++c) {
    int to = sam.state_next(v, char('a' + c));
    if (to != -1) dp[v] += dp[to];
  }
}

auto kth_dup = [&](long long k) -> std::string {
  assert(1 <= k && k <= dp[0]);
  std::string res;
  int v = 0;
  while (k > 0) {
    for (int c = 0; c < 26; ++c) {
      char ch = char('a' + c);
      int to = sam.state_next(v, ch);
      if (to == -1) continue;
      if (k <= dp[to]) {
        res.push_back(ch);
        k -= sam.state_occ(to);
        v = to;
        break;
      }
      k -= dp[to];
    }
  }
  return res;
};
```

### レシピ 7：$S$ に含まれない最短文字列（辞書順最小）
遷移が存在しない文字を長さ `1` として、`topo_order()` 逆順で最短遷移を選びます。

```cpp
constexpr int SIG = 3; // 例: 'a'..'c'
SuffixAutomaton<SIG, 'a'> sam(s);
int sz = sam.state_count();
const auto &topo = sam.topo_order();
const int INF = 1e9;
std::vector<int> dp(sz, INF);
std::vector<char> choice(sz, 'a');

for (int idx = sz - 1; idx >= 0; --idx) {
  int v = topo[idx];
  for (int c = 0; c < SIG; ++c) {
    char ch = char('a' + c);
    int to = sam.state_next(v, ch);
    if (to == -1) { dp[v] = 1; choice[v] = ch; break; }
    if (dp[to] + 1 < dp[v]) { dp[v] = dp[to] + 1; choice[v] = ch; }
  }
}

std::string absent;
int v = 0;
while (true) {
  char ch = choice[v];
  absent.push_back(ch);
  int to = sam.state_next(v, ch);
  if (to == -1) break;
  v = to;
}
```

### レシピ 8：$S[l, r)$ の出現回数クエリを $O(\log N)$ で答える
`extend(s[i])` の返り値を `pref_state[i + 1]` に記録しておき、Suffix Link Tree 上のダブリングで `state_len(p) >= r - l` を満たす最も浅い祖先まで登ります。

```cpp
int n = (int)s.size();
SuffixAutomaton sam;
sam.reserve(n);
std::vector<int> pref_state(n + 1, 0);
for (int i = 0; i < n; ++i) pref_state[i + 1] = sam.extend(s[i]);

int sz = sam.state_count();
int LOG = 1;
while ((1 << LOG) <= sz) ++LOG;
std::vector<std::vector<int>> up(LOG, std::vector<int>(sz, -1));
for (int v = 1; v < sz; ++v) up[0][v] = sam.state_link(v);
for (int k = 1; k < LOG; ++k) {
  for (int v = 0; v < sz; ++v) {
    int mid = up[k - 1][v];
    if (mid != -1) up[k][v] = up[k - 1][mid];
  }
}

auto count_sub = [&](int l, int r) -> long long {
  int len = r - l;
  if (len == 0) return n + 1;
  int v = pref_state[r];
  for (int k = LOG - 1; k >= 0; --k) {
    int p = up[k][v];
    if (p != -1 && sam.state_len(p) >= len) v = p;
  }
  return sam.state_occ(v);
};
```

---

## 5. ハマりどころ・注意点

1. **`extend()` とキャッシュ無効化の罠（TLE 注意）**
   - `extend()` を呼ぶたびに内部キャッシュ（`topo`, `occ`, `sub_dp`）が無効化されます。
   - したがって `extend()` のたびに `count_occurrences()` / `state_occ()` / `topo_order()` / `kth_distinct_substring()` を呼ぶと **$O(N^2)$ で TLE** します。オンラインで毎ステップ呼んでよいのは **`distinct_substrings()`（$O(1)$）** や `contains()` / `first_occurrence()` のみです。
2. **`state_first_pos(v)` は「終了位置」**
   - 開始位置が欲しいときは **`state_first_pos(v) - len + 1`** にします（`first_occurrence(p)` はすでに開始位置を返します）。
3. **`state_occ(0)` と `count_occurrences("")` の違い**
   - `state_occ(0)` は全非空状態の集約結果として **`n`** になります。一方 `count_occurrences("")` は空文字列の挿入位置数として **`n + 1`** を返します。
4. **固定配列版 `SuffixAutomaton<SIGMA, BASE>` の範囲外文字**
   - `extend(c)` 時のみ `assert(0 <= c - BASE && c - BASE < SIGMA)` で落ちます。
   - `contains` / `count_occurrences` / `first_occurrence` / `longest_common_substring` / `state_next` では範囲外文字は安全に不一致（`false` / `0` / `-1`）として扱われます。
5. **LCS の混同注意**
   - `longest_common_substring` は **連続する** 最長共通部分文字列（Substring）です。非連続の最長共通部分列（Subsequence）ではありません。
6. **メモリ消費の目安**
   - `SuffixAutomaton<26, 'a'>` は 1 状態あたり 120 バイトです。$N = 5 \times 10^5$（最大状態数 $\approx 10^6$）では `st_` だけで約 120 MB、各キャッシュ込みで **最大約 140 MB** ほど使います。メモリ制限が厳しい問題では `SIGMA` を小さくするか、`MapSuffixAutomaton` を検討してください。
