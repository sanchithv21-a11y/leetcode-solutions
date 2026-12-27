# LeetCode Weekly Contest 534

Solutions written in C for **LeetCode Weekly Contest 534**, with full problem statements, summaries, explanations, and approaches.

| # | Problem | Difficulty | Points | File |
| :--- | :--- | :--- | :--- | :--- |
| Q1 | Maximum Reachable Level | Easy | 3 pt | `q1_maximum_reachable_level.c` |
| Q2 | Permutation Difference Between Two Strings II | Medium | 4 pt | `q2_permutation_difference_between_two_strings_2.c` |
| Q3 | Number of Subarrays With Bitwise AND Equal to GCD I | Medium | 5 pt | `q3_number_of_subarrays_with_bitwise_and_equal_to_gcd_I.c` |
| Q4 | Number of Subarrays With Bitwise AND Equal to GCD II | Hard | 7 pt | `q4_number_of_subarrays_with_bitwise_and_equal_to_gcd2.c` |

---

## Q1. Maximum Reachable Level
- **File:** `q1_maximum_reachable_level.c`
- **Difficulty / Points:** Easy (3 pt)

### Full Question
You are given four integers `x`, `fastRate`, `slowRate`, and `t`, where `x` is the current level and `t` is the total available time in minutes.

Advancing from any level `p` to level `p + 1` follows these rules:
- It takes `fastRate` minutes if `p < 70`.
- It takes `slowRate` minutes if `p >= 70`.
- A level is gained only after its full required time has elapsed.
- The level cannot exceed `100`.

Return the maximum level achievable within `t` minutes.

**Examples:**
- `x = 68, fastRate = 2, slowRate = 5, t = 9` -> `71` (`68 -> 70` costs `2 + 2 = 4`, `70 -> 71` costs `5`, total `9`).
- `x = 70, fastRate = 2, slowRate = 5, t = 12` -> `72` (`70 -> 71` costs `5`, `71 -> 72` costs `5`, total `10`, `2` minutes left).

**Constraints:** `1 <= x <= 100`, `1 <= fastRate <= slowRate <= 100`, `1 <= t <= 1000`.

### Summary & Explanation
Simulate climbing one level at a time up to `100`. At each step, pick `fastRate` if the current level is below `70`, otherwise `slowRate`. Subtract the cost from `t` and increment the level only when enough time remains.

### How to Approach
1. Loop `while (x < 100)`.
2. Compute `cost = (x < 70) ? fastRate : slowRate`.
3. If `t < cost`, break; otherwise `t -= cost` and `x++`.
4. Return `x`. *(Because `x <= 100`, simulation is `O(1)` time and `O(1)` space.)*

---

## Q2. Permutation Difference Between Two Strings II
- **File:** `q2_permutation_difference_between_two_strings_2.c`
- **Difficulty / Points:** Medium (4 pt)

### Full Question
You are given two strings `s` and `t` of the same length, consisting of lowercase English letters, where `t` is an anagram of `s`.

A pairing is valid if every index `i` of `s` is paired with exactly one index `j` of `t` such that `s[i] == t[j]`, and every index of `t` is used exactly once.

The permutation difference of a pairing is the sum of `|i - j|` over all pairs `(i, j)`, where `|i - j|` denotes the absolute difference between `i` and `j`.

Return the minimum possible permutation difference among all valid pairings.

A string `t` is an anagram of a string `s` if `t` can be formed by rearranging the characters of `s`, using all the original characters exactly once.

**Examples:**
- `s = "abc", t = "bac"` -> `2` (`|0-1| + |1-0| + |2-2| = 2`).
- `s = "aab", t = "aba"` -> `2` (optimal pairing of `'a'` gives `|0-0| + |1-2| = 1`, `'b'` gives `|2-1| = 1`).
- `s = "abba", t = "baab"` -> `4`.

**Constraints:** `1 <= s.length == t.length <= 5 * 10^5`, lowercase English letters, `t` is an anagram of `s`.

### Summary & Explanation
For each character `c`, both `s` and `t` have the exact same count of `c`. Pairing the `k`-th occurrence of `c` in `s` with the `k`-th occurrence of `c` in `t` (sorted index matching) is optimal because crossing intervals cannot reduce `|i - j|` for 1D points.

### How to Approach
1. Group/store the indices of each letter `'a'..'z'` in `s` and `t` in order.
2. For each letter, sum `|idx_s[k] - idx_t[k]|` across all `k`.
3. Use `long long` for the total sum (max is `O(n^2)` in the worst case, so check types carefully if needed; linear scan with queues/arrays is `O(n)`).

---

## Q3. Number of Subarrays With Bitwise AND Equal to GCD I
- **File:** `q3_number_of_subarrays_with_bitwise_and_equal_to_gcd_I.c`
- **Difficulty / Points:** Medium (5 pt)

### Full Question
You are given an integer array `nums`.

Return the number of subarrays `a` of `nums` in which the bitwise AND of all elements in `a` equals `gcd(a)`.

A subarray is a contiguous non-empty sequence of elements within an array. Two subarrays are different if they start or end at different indices.

The term `gcd(a)` denotes the greatest common divisor of all elements in the array `a`.

**Examples:**
- `nums = [2,6,3]` -> `4` (`[2]`, `[6]`, `[3]`, `[2,6]`).
- `nums = [1,3,7]` -> `5` (`[1]`, `[3]`, `[7]`, `[1,3]`, `[1,3,7]`).
- `nums = [4,4,4]` -> `6` (all subarrays).

**Constraints:** `1 <= nums.length <= 10^5`, `1 <= nums[i] <= 10^9`.

### Summary & Explanation
Count subarrays `[l..r]` where `AND(nums[l..r]) == GCD(nums[l..r])`. Both `AND` and `GCD` are monotonically non-increasing as you extend a subarray to the right, and `AND(a) <= GCD(a)` always holds for positive integers.

### How to Approach
1. Fix the right endpoint `r` (or left endpoint `l`) and maintain the distinct `(and_val, gcd_val)` states over subarrays ending at `r` using the **log-distinct-prefixes / monotonic-segment** trick (at most `O(log(max(nums)))` distinct values per operation).
2. Count how many subarrays in each segment satisfy `and_val == gcd_val`.
3. Accumulate in `long long` to avoid overflow.

---

## Q4. Number of Subarrays With Bitwise AND Equal to GCD II
- **File:** `q4_number_of_subarrays_with_bitwise_and_equal_to_gcd2.c`
- **Difficulty / Points:** Hard (7 pt)

### Full Question
You are given an integer array `nums` and a 2D integer array `queries`, where `queries[i] = [li, ri]`.

For each query `i`, find the number of subarrays `a` contained entirely within the inclusive range `nums[li..ri]` in which the bitwise AND of all elements in `a` equals `gcd(a)`.

Return an array `ans` where `ans[i]` is the answer to the `i`-th query.

A subarray is a contiguous non-empty sequence of elements within an array. Two subarrays are different if they start or end at different indices.

The term `gcd(a)` denotes the greatest common divisor of all elements in the array `a`.

**Examples:**
- `nums = [2,6,3], queries = [[0,2],[1,2],[0,1]]` -> `[4,2,3]`.
- `nums = [1,3,7], queries = [[0,2],[1,2]]` -> `[5,2]`.
- `nums = [4,4,4], queries = [[0,2],[1,1],[1,2]]` -> `[6,1,3]`.

**Constraints:** `1 <= nums.length <= 10^5`, `1 <= nums[i] <= 10^9`, `1 <= queries.length <= 10^5`, `queries[i] = [li, ri]`, `0 <= li <= ri < nums.length`.

### Summary & Explanation
Same validity condition as Q3, but now you must answer up to `10^5` range queries `[li, ri]` quickly.

### How to Approach
1. Notice that for any fixed right endpoint `r`, the values of `AND(nums[l..r])` and `GCD(nums[l..r])` form a small number of contiguous `l`-blocks (`O(log(max(nums)))` blocks).
2. Precompute the maximal segments/blocks (or use offline queries sorted by `r` / binary search + sparse table / segment tree over monotonic blocks) so each query `[li, ri]` is answered in `O(log n * log(max))` or amortized `O(1)` after sorting.
3. Keep GCD iterative and counts in `long long` / `long long*` for `ans`.
