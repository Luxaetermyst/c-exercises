# c-exercises

C programming exercises (algorithms and data structures), organized by topic.

## Directory Structure

```
c-exercises/
├── Arrays/
│   ├── One-Dimensional/
│   │   ├── Prefix-sum/
│   │   │   ├── balance_substring/
│   │   │   ├── divisible_by_d/
│   │   │   ├── game_on_array/
│   │   │   ├── maximum_subarray_sum/
│   │   │   ├── prefix_sum/
│   │   │   └── subarray_sum/
│   │   ├── Searching/
│   │   │   ├── binary_search_basic/
│   │   │   ├── binary_search_basic_2/
│   │   │   ├── consecutive_integers/
│   │   │   ├── count_query/
│   │   │   ├── counting_pairs/
│   │   │   ├── gnimmah_distance/
│   │   │   ├── hamming_number/
│   │   │   ├── subarray/
│   │   │   ├── the_k-th_candy/
│   │   │   └── triangle_edges/
│   │   └── Two-pointers/
│   │       └── large_subarray/
│   └── Two-Dimensional/
│       ├── min_path_sum/
│       └── queen_attack/
├── Number-Theory/
│   └── sum_sum_sum/
├── .gitignore
├── README.md
└── run.sh
```

Each problem has its own folder with `main.c` (solution) and `input.txt` (sample input).

## Build and Run

Requires GCC and a bash shell (Linux, macOS, or WSL on Windows).

```bash
chmod +x run.sh                     # only needed once
./run.sh <path-to-problem>          # uses input.txt if it exists, otherwise reads from the keyboard
./run.sh <path-to-problem> --manual # reads from the keyboard
```

On Windows, run the same commands inside a WSL terminal, or prefix each one with `wsl` when using PowerShell/CMD.

## Problems

### Arrays

#### One-Dimensional

##### Prefix-sum

| # | Problem | Time | Space | Code |
|---|---------|------|-------|------|
| 1 | Balance substring | O(n) | O(n) | [main.c](Arrays/One-Dimensional/Prefix-sum/balance_substring/main.c) |
| 2 | Divisible by d | O(n + d) | O(n + d) | [main.c](Arrays/One-Dimensional/Prefix-sum/divisible_by_d/main.c) |
| 3 | Game on array | O(n) | O(n) | [main.c](Arrays/One-Dimensional/Prefix-sum/game_on_array/main.c) |
| 4 | Maximum subarray sum | O(n) | O(1) | [main.c](Arrays/One-Dimensional/Prefix-sum/maximum_subarray_sum/main.c) |
| 5 | Prefix sum | O(n + q) | O(n) | [main.c](Arrays/One-Dimensional/Prefix-sum/prefix_sum/main.c) |
| 6 | Subarray sum | O(n log(n)) | O(n) | [main.c](Arrays/One-Dimensional/Prefix-sum/subarray_sum/main.c) |

##### Searching

| # | Problem | Time | Space | Code |
|---|---------|------|-------|------|
| 1 | Binary search | O(n + qlog(n)) | O(n + q) | [main.c](Arrays/One-Dimensional/Searching/binary_search_basic/main.c) |
| 2 | Binary search 2 | O(n + qlog(n)) | O(n + q) | [main.c](Arrays/One-Dimensional/Searching/binary_search_basic_2/main.c) |
| 3 | Count search | O((n + q)log(n)) | O(n + q) | [main.c](Arrays/One-Dimensional/Searching/count_query/main.c) |
| 4 | Counting pairs | O(nlog(n)) | O(n) | [main.c](Arrays/One-Dimensional/Searching/counting_pairs/main.c) |
| 5 | Consecutive integers | O(nlog(n)) | O(n) | [main.c](Arrays/One-Dimensional/Searching/consecutive_integers/main.c) |
| 6 | Gnimmah distance | O((n + m) log(n)) | O(n) | [main.c](Arrays/One-Dimensional/Searching/gnimmah_distance/main.c) |
| 7 | Hamming number | O(Klog(K) + qlog(K)) | O(K + q) | [main.c](Arrays/One-Dimensional/Searching/hamming_number/main.c) |
| 8 | Subarray | O(n log(n)) | O(n) | [main.c](Arrays/One-Dimensional/Searching/subarray/main.c) |
| 9 | The k-th candy | O((n + q) log(n)) | O(n + q) | [main.c](Arrays/One-Dimensional/Searching/the_k-th_candy/main.c) |
| 10 | Triangle edges | O(n^2 log(n)) | O(n) | [main.c](Arrays/One-Dimensional/Searching/triangle_edges/main.c) |

##### Two-Pointers

| # | Problem | Time | Space | Code |
|---|---------|------|-------|------|
| 1 | Large subarray | O(n) | O(n) | [main.c](Arrays/One-Dimensional/Two-Pointers/large_subarray/main.c) |

#### Two-Dimensional

| # | Problem | Time | Space | Code |
|---|---------|------|-------|------|
| 1 | Min path sum | O(m·n) | O(m·n) | [main.c](Arrays/Two-Dimensional/min_path_sum/main.c) |
| 2 | Queens attack | O(N²) | O(N²) | [main.c](Arrays/Two-Dimensional/queen_attack/main.c) |

### Number Theory

| # | Problem | Time | Space | Code |
|---|---------|------|-------|------|
| 1 | Sum sum sum | O(√n) | O(1) | [main.c](Number-Theory/sum_sum_sum/main.c) |