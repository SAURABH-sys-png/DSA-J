# DSA-J

My C++ practice archive for LeetCode, Codeforces, CSES and AtCoder, plus data-structure implementations, Modern C++ experiments and college lab code.

Started **8 March 2026**. This snapshot is from **23 October 2026**: about 7.5 months, 263 commits and **555 solution files**.

> **Rule for this repo:** code is kept exactly as written, including drafts, broken attempts and stubs, because it's a record of the journey. Only files that were completely empty were removed.

---

## Layout

```
DSA-J/
├── leetcode/                    (303)
│   ├── arrays-hashing/          112   arrays, two pointers, prefix sums, hashing, intervals, greedy
│   ├── strings/                  37
│   ├── trees/                    29   binary trees + BST
│   ├── math-bits/                20
│   ├── matrix/                   13   2D grids that aren't graph problems (rotate, spiral, sudoku…)
│   ├── linked-lists/             11
│   ├── graphs/                   10   BFS / DFS / islands / clone graph
│   ├── stack-queue/               9
│   ├── dp/                        5
│   ├── design/                    4   LRU cache, MinStack, NumArray
│   ├── contests/                 29   weekly / biweekly contest attempts
│   ├── drafts/                    4   templates and empty skeletons
│   └── with-tests/               20   one folder per problem: solution.cpp + test_cases.txt
├── codeforces/                  (119)
│   ├── contests/<round>/         30   1114, 1123, 1124, 1126, 1127, 1128, 195, 21, 26, unnamed
│   └── problemset/               89   single problems (A_/B_/C_/D_… and older cf_* files)
├── cses/                         (61)
│   ├── introductory/             22
│   ├── sorting-searching/        20
│   ├── dynamic-programming/       6
│   ├── graph/                     8
│   └── other/                     5   named cses_* but not clearly from CSES (some look like AtCoder ABC)
├── atcoder/                      (13)   abc480/, practice/, heuristic/
├── concepts/                     (29)   data-structures/, searching/, greedy/, recursion-graphs/, other/
├── modern-cpp/                    (9)   const/static notes, memory leak demo, HeroArena mini-game
├── college/                       (7)   lab programs (bank account, calculator, linked list…)
├── scratch/                      (12)   throwaway snippets
└── tools/contest-tk/                    tiny compile-and-time runner (main.cpp builds code.cpp, feeds input.txt)
```

Hidden `.cph/` folders hold test cases for the VS Code *Competitive Programming Helper* extension and sit next to the files they belong to.

### Build

```bash
g++ -std=c++17 -O2 -Wall -o sol file.cpp && ./sol < input.txt
```

LeetCode files assume LeetCode's environment, so many of them have no `#include`s and no `TreeNode`/`ListNode` definitions, and their `main()` is empty.

---

## The journey so far

| Month | Commits | What I was working on (from the files) |
|---|---:|---|
| Mar–Apr | 33 | Setup, basics, college code, first LeetCode arrays/strings |
| May | 28 | Bulk of early LeetCode (arrays, two pointers, strings); CSES Introductory |
| Jun | 28 | CSES Sorting & Searching (playlist, room allocation, traffic lights); first CF contest files |
| Jul | 22 | LeetCode contests, DP basics (unique BSTs, CSES coin problems), concept implementations |
| Aug | 23 | **Start of LeetCode Top Interview 150**: arrays, strings, two pointers, sliding window, matrix, hashmaps. First AtCoder |
| Sep | 14 | TI150 intervals, stacks, linked lists, LRU cache. **First graph code on CSES** (Building Roads, Message Route, Building Teams). CF rounds 21, 1123 |
| Oct (to the 23rd) | 3 (+39 uncommitted files) | TI150 binary trees, BFS, BST, graphs. CSES Monsters/Round Trip. CF rounds 1114, 1124, 1126, 1127, 1128, 195. AtCoder ABC 480 |

My LeetCode files follow the **Top Interview 150** list in order. I've attempted about **#1–#92 of 150**. I'm currently in the "Graph General" section (Number of Islands, Surrounded Regions, Clone Graph, Evaluate Division).

---

## Reality check

### Short version

**Late beginner moving into early intermediate.** I can usually solve easy and medium problems on arrays, strings, hashing, stacks, linked lists and basic trees. **Graphs and DP are where I'm stuck.** For competitive programming: Div 2 **A** always, **B** most of the time, **C** sometimes, **D** rarely. That's roughly a **1000–1300 performance** (estimated from the code, not my actual rating). For interviews: around the level of mid-tier online assessments. **Not yet ready** for strong product-company rounds, because graph and DP mediums aren't reliable yet.

### What has actually improved since July

- **Trees went from weak to decent.** The July snapshot had 7 tree files, one of them buggy. Now there are 29, and the recent ones are clean: `lca.cpp` (textbook LCA), `lc_pre_in.cpp` (build tree from preorder + inorder with an index map), `lc_path_sum.cpp`, `lc_right_side_view.cpp`, `lc_invertbt.cpp`, `lc_max_depth_bt.cpp`.
- **Graphs went from nothing to CSES basics.** Written in my own style and correct: `cses/graph/cses_msg_rt.cpp` (BFS with parent tracking and path reconstruction), `cses_building.cpp` (bipartite colouring), `cses_min_rds.cpp` (connected components), `Counting_Rooms.cpp` (flood fill).
- **Stack and linked-list fluency.** RPN, Simplify Path, Basic Calculator (recursive, handles parentheses), MinStack with a prefix-min array, Reverse Linked List II, Remove Nth, LRU cache (works, but `get` is O(n); see below).
- **Codeforces moved from random singles to real rounds.** 10 contest folders since September, with A/B solved in most of them. `codeforces/contests/1124/C.cpp` (bucket by key + binary search to subtract bad pairs) and `codeforces/contests/1123/C.cpp` (prime factorisation of x, best sum per prime) show real problem-solving.
- **DP basics are in place.** `cses/dynamic-programming/Book_Shop.cpp` is 0/1 knapsack with the 1D reverse loop, and I wrote a greedy version first and then replaced it. `Coin_Combinations_I.cpp` and `Minimizing_Coins.cpp` are correct.

### The uncomfortable part

1. **48 of 555 files don't compile**, even after supplying LeetCode's headers and `TreeNode`/`ListNode`. Most of the errors are typos: `szie`, `riht`, `vetor`, `beogn`, `namepspace`, `r_otr` vs `r_ptr`. That means I type straight into LeetCode's editor and save the file without compiling it locally. LeetCode forgives that. A Codeforces contest charges a penalty for every bad submission.
2. **The current frontier is mostly broken drafts.** Of the October LeetCode graph and BFS work, `lc_cnt_islands`, `lc_clone_graph`, `lc_kha_jao`, `lc_lvl_order`, `lc_rev_level`, `lc_kth_sml`, `lc_is_valid_bst`, `lc_min_st` and `lc_max_path_sum` **all fail to compile**. Number of Islands builds a `map<Posi, …>` with no comparator and BFSes over an undefined `ele`. In short, I can't write BFS on a grid from memory yet. That's the single most important gap right now.
3. **Several files don't read like my code.** Compared with my usual style (2-space indent, short names, Hinglish comments), these use 4-space indent, `static inline`, `optional<string>`, `static_cast<int>`/`(void)x`, `// FIX:` notes and editorial-style comments ("back edge to an ancestor -> cycle"):
   - `codeforces/contests/1127/F.cpp` (an interactive minimax, much harder than the 1127/B next to it, which doesn't compile)
   - `codeforces/contests/1114/B.cpp`, `codeforces/contests/1114/D.cpp`, `codeforces/contests/1128/B.cpp`, `codeforces/contests/unnamed/B.cpp`
   - `cses/graph/monsters.cpp`, `cses/graph/smple.cpp` (Round Trip, while my own `cses_round_trip.cpp` is unfinished), `cses/introductory/cses_toh.cpp`
   - `leetcode/graphs/lc_div.cpp`, the first `Solution` in `leetcode/contests/llc_3.cpp`, `leetcode/strings/sub_str_concat.cpp`

   If any of these came from an editorial or an AI, that's fine for learning, but **they don't count toward my level**. A problem counts when I can re-solve it from a blank file a week later.
4. **Chessboard and Queens hardcodes all 92 solutions** (`cses/introductory/Chessboard_and_Queens.cpp`). It gets AC but isn't backtracking, so I still owe myself a real N-Queens.
5. **Nothing on July's "fix this" list was fixed.**
   - `cses_two_knights.cpp` was last touched in May.
   - `lc_no_of_ops_on_zeroes.cpp` still has `if (n = no_of_zeroes)`.
   - `lc_daily_temperatures.cpp` is still O(n²) brute force, and the other copy is still incomplete.
   - I re-attempted Trapping Rain Water twice with the right two-pointer idea. One copy has a typo and the other is empty.
6. **Duplicates instead of one final version.** Same Tree ×4, Best Time to Buy/Sell ×3, Trap Rain Water ×3, RGB string ×3, Count Special Integers ×3, Summary Ranges ×2, Contains Duplicate II ×2. Iterating is good, but there's no marked "final" version.
7. **Wrong approach shipped as a solution.** `cses/dynamic-programming/Array_Description.cpp` multiplies per-zero choice counts. That fails whenever two `0`s are adjacent, which is exactly the case the DP exists for.
8. **Complexity awareness is still weak in places.** The LRU cache moves a key to the front by walking a singly linked list (O(n) per `get`/`put`; it should be a hashmap plus a doubly linked list). `195/C.cpp` is O(n²) over prefix sums. `cf_rot_num.cpp` compares every pair of numbers.
9. **Consistency dropped off.** Commits went 23 → 14 → 3 from August to October, and 39 files sit uncommitted. Problem volume stayed high (83 files in September), so the habit that slipped is committing and closing out work, not practising.
10. **About 30 stubs**: empty `solve()`, empty `class Solution`, AtCoder ABC480 D/E never started, both `NumArray` files (segment tree / Fenwick problem) empty, and `Labyrinth.cpp` reads the grid and stops.

### Strengths

| Area | Level | Evidence |
|---|---|---|
| Ad-hoc / greedy / case analysis | ★★★☆☆ | CF A/B across all rounds, `1128/C`, `cf_swappy`, `21/C` (prefix-count split) |
| Hashing & frequency counting | ★★★★☆ | `lc_word_pat`, `lc_mapping`, `grp_ana`, `long_conse`, `atcoder/practice/th.cpp` |
| Two pointers / sliding window | ★★★☆☆ | `lc_three_sum`, Container With Most Water, Min Size Subarray, `cses_playlist`, `Distinct_Values_Subarrays` |
| Stacks / linked lists | ★★★☆☆ | RPN, Simplify Path, Basic Calculator, Reverse LL II, Remove Nth |
| Binary trees (recursion) | ★★★☆☆ | LCA, build-from-traversals, path sum, invert, depth, right view |
| Sorting + sweep / intervals | ★★★☆☆ | `Restaurant_Customers` (events), `Movie_Festival`, merge/insert intervals, `abc480/C` |
| Ordered structures | ★★★☆☆ | `cses_room_allocation`, `cses_traffic_light`, `cses_towers`, PBDS in `D_Counting_Pairs` |
| Persistence | ★★★★☆ | 7.5 months, 555 files, real contests every week since September |

### Weaknesses

| Area | Level | Evidence |
|---|---|---|
| Graph BFS/DFS from scratch | ★★☆☆☆ | CSES BFS fine; LeetCode grid BFS, clone graph and surrounded regions all broken |
| Shortest paths / DSU / topo sort | ☆☆☆☆☆ | None in the repo |
| DP beyond 1D classics | ★☆☆☆☆ | 5 LeetCode DP files, 4 CSES. No grid/LIS/interval/bitmask DP of my own |
| Segment tree / BIT | ☆☆☆☆☆ | Both `NumArray` files empty |
| Binary search on the answer | ★☆☆☆☆ | Only `lc_maxi_safeness` |
| Compile-before-save discipline | ★☆☆☆☆ | 48 non-compiling files, mostly typos |
| Finishing what I start | ★★☆☆☆ | ~30 stubs, the old fix-list untouched |
| Complexity reasoning | ★★☆☆☆ | O(n) LRU, O(n²) brute force left as final |

---

## Known-broken files (left as-is on purpose)

- **Typos / unfinished (35):** e.g. `leetcode/trees/lc_kth_sml.cpp` (`riht`), `leetcode/arrays-hashing/lc_dl.cpp` (`szie`), `leetcode/trees/lc_min_st.cpp` (`vetor`), `leetcode/drafts/sumGame.cpp` (`usinng`, `retur`), `codeforces/contests/1126/B.cpp`, `codeforces/contests/1127/B.cpp`, `codeforces/contests/21/D.cpp`, `cses/graph/cses_round_trip.cpp`.
- **Broken by a generated demo `main()` (10):** `lc_three_sum`, `lc_sudoku_validator`, `lc_students_sandwiches`, `lc_time_required_buy_tickets`, `lc_rotate_matrix_90`, `lc_search_2d_grid`, `lc_min_operations_grid`, `lc_count_kth_roots`, `lc_daily_temperatures_incomplete`, `lc_max_path_score_incomplete`. An earlier tool appended a `main()` containing control characters (`^A ^B = {…}`). The `Solution` class above it is mine and may be fine.
- **`©leetcode` pasted at the end (3):** `leetcode/contests/llc_3.cpp`, `llc_mv.cpp`, `llc_bit_wise_rem.cpp`.

---

## Plan: next 8 weeks

> Fewer new files and more finished ones. Every file I touch from now on should compile locally before it's saved.

**Weeks 1–2: graphs I (the current frontier).**
- Rewrite Number of Islands, Surrounded Regions, Clone Graph, Level Order and Zigzag from a blank file, without looking at old attempts.
- Then CSES: Labyrinth (with path), Round Trip in my own code, Monsters re-solved, Building Teams/Roads again from memory.
- Continue TI150: Course Schedule I/II (topological sort), Snakes and Ladders, Word Ladder.

**Weeks 3–4: graphs II + DSU.**
- CSES Shortest Routes I/II (Dijkstra, Floyd), Road Reparation (Kruskal + DSU), Road Construction (DSU), Course Schedule (topo sort).
- Write a personal `template.cpp` containing DSU, Dijkstra and BFS-on-grid.

**Weeks 5–6: DP.**
- CSES DP in order: Dice Combinations, Coin Combinations II, Grid Paths, Edit Distance, Rectangle Cutting, Money Sums, Increasing Subsequence.
- Fix `Array_Description.cpp` with real DP.
- TI150 1D and multi-D DP (Climbing Stairs → House Robber → Word Break → LIS → LCS → Edit Distance).

**Weeks 7–8: binary search + segment tree/BIT + close-out.**
- TI150 binary search and heap sections. Implement `NumArray` with a Fenwick tree. CSES Static/Dynamic Range Sum.
- Close-out pass: fix the files in "Known-broken" and keep one final version per problem.

**Every week:** 2 live Codeforces Div 2 / Div 3 rounds and 1 AtCoder ABC. Upsolve the first problem I couldn't do, and re-solve anything from the "doesn't read like my code" list from scratch. Commit at least every few days.

---

## Stats snapshot (23 Oct 2026)

| Metric | Value |
|---|---:|
| Solution files (`.cpp`/`.c`) | 555 |
| Don't compile (with LeetCode headers supplied) | 48 |
| Stubs / near-empty | ~30 |
| LeetCode Top Interview 150 attempted | ~92 / 150 |
| CSES problems attempted | ~55 (Intro ≈ done, Sorting & Searching ≈ half, DP 5, Graph 8) |
| Codeforces contest folders | 10 |
| AtCoder contests | ABC 480 (A–C) + practice |
| Commits | 263 |
