*This project has been created as part of the 42 curriculum by clbranas, jucourbe.*

# Push_swap

## Description

Push_swap is a sorting project: given a list of unique integers in stack `a` and an empty stack `b`, the program must print on stdout the shortest possible sequence of push_swap operations (`sa`, `sb`, `ss`, `pa`, `pb`, `ra`, `rb`, `rr`, `rra`, `rrb`, `rrr`) that sorts `a` in ascending order, smallest number on top.

The project implements **four distinct sorting strategies** — Simple (O(n²)), Medium (O(n√n)), Complex (O(n log n)) and a custom Adaptive strategy — plus a mandatory **disorder metric** and an optional **benchmark mode**. A bonus `checker` program validates operation streams.

## Instructions

### Compilation

```bash
make            # builds push_swap
make bonus      # builds the bonus checker
```

The Makefile compiles with `cc -Wall -Wextra -Werror`, does not relink, and provides `all`, `clean`, `fclean` and `re`.

### Usage

```bash
./push_swap 2 1 3 6 5 8          # default strategy: adaptive
./push_swap --simple 5 4 3 2 1   # force the O(n²) strategy
./push_swap --medium ...         # force the O(n√n) strategy
./push_swap --complex ...        # force the O(n log n) strategy
./push_swap --adaptive ...       # force the adaptive strategy (default)
```

Arguments may be quoted or unquoted; the parser accepts `"2 1 3"` and `2 1 3`, explicit `+` signs, leading zeros and `-0`. Invalid input (non-integers, duplicates, out-of-range values, unknown flags) prints `Error\n` on stderr and exits with status 1. With no arguments, the program prints nothing.

### Benchmark mode

`--bench` keeps the operation stream on stdout and prints the metrics on **stderr**:

```bash
shuf -i 0-9999 -n 500 > args.txt
./push_swap --bench $(cat args.txt) 2> bench.txt | ./checker $(cat args.txt)
OK
cat bench.txt
[bench] disorder: 50.82%
[bench] strategy: Adaptive / (n log n)
[bench] total_ops: 6784
[bench] sa: 0 sb: 0 ss: 0 pa: 2284 pb: 2284
[bench] ra: 2216 rb: 0 rr: 0 rra: 0 rrb: 0 rrr: 0
```

### Bonus checker

```bash
./checker 3 1 2 6 5 4    # reads operations on stdin, prints OK or KO
```

It executes each operation read on stdin, then prints `OK` if `a` is sorted and `b` empty, `KO` otherwise, and `Error` on invalid input or an unknown instruction.

### Measured performance

| Input size | Average ops | Subject target |
| --- | --- | --- |
| 100 numbers | ~645 (max 690) | excellent < 700 |
| 500 numbers | ~5800–6800 | good < 8000, minimum 12000 |

## Algorithms and design

### Disorder metric

Before any move, the program computes the disorder of stack `a`:

```
mistakes / total_pairs
```

over all pairs `(i, j)` with `i < j`, where a pair counts as a mistake when `a[i] > a[j]`. The result lies in `[0, 1]`: 0 for a sorted stack, 1 for a fully reversed one. It is computed once on the initial stack, before sorting, and drives the Adaptive strategy.

### Strategies

1. **Simple — O(n²)** (`ft_selection_sort.c`): repeated selection of the minimal remaining element, pushed to the bottom of the stack with rotations and `pb`/`pa`. The operation count grows quadratically in the number of elements; used for tiny stacks and low-disorder inputs.

2. **Medium — O(n√n)** (`chunck_based_algo.c`): chunk-based sorting. Values are normalized to `0..n-1` (`ft_normalise.c`), split into `√n` buckets pushed to `b`, then pushed back in sorted order. Each element crosses `a → b → a` with a bounded number of rotations per bucket, giving an O(n√n) operation bound.

3. **Complex — O(n log n)** (`ft_radix_sort.c`): radix (LSD) over the normalized values, using `pb`/`pa` as bit filters on stack `b` and rotations on `a`. Each of the `log(n)` bit passes costs O(n) operations, hence O(n log n) in the push_swap operation model.

4. **Adaptive — custom** (`main.c: select_algorithm`): measures the disorder and selects the internal method per regime:
   - `disorder < 0.2` → Simple, O(n²). Nearly sorted inputs have few inversions, so the selection method converges in a small, quadratic-bounded number of operations.
   - `0.2 ≤ disorder < 0.5` → Medium (chunk-based), O(n√n).
   - `disorder ≥ 0.5` → Complex (radix), O(n log n).

   **Threshold rationale**: 0.2 and 0.5 split the disorder range in three comparable bands. Below 0.2 the quadratic constant is small enough to beat the chunking overhead; above 0.5 the input is closer to random than to sorted, where radix's guaranteed O(n log n) dominates. Stacks of size ≤ 5 are handled by the simple method regardless: a constant-size stack is sortable in a bounded number of operations, which belongs to every complexity class at once.

   **Space**: all strategies work on the two stacks in place (O(n) integers for `a`, `b` and the normalized copy); no auxiliary dynamic structure grows with `n` beyond that.

## Repository layout

```
push_swap
├── Makefile
├── push_swap.h            # shared types, operation and strategy constants
├── main.c                 # entry point, strategy selection
├── parser.c, ft_parser_utils.c, ft_split.c   # argument parsing / validation
├── do_op.c, stack_ops.c   # operation execution and printing
├── ft_disorder.c          # disorder metric
├── ft_normalise.c         # value normalization for radix/chunks
├── ft_selection_sort.c    # Simple   O(n²)
├── chunck_based_algo.c    # Medium   O(n√n)
├── ft_radix_sort.c        # Complex  O(n log n)
├── bench.c                # --bench metrics (stderr)
├── ft_printf/             # local printf implementation
└── source_bonus/          # bonus checker + get_next_line
```

Both learners contributed to parsing, the sorting strategies and the checker, and can defend any part of the code.

## Resources

- [Push swap subject (42)](https://example.com/subject) — project specification
- Knuth, D. — *The Art of Computer Programming*, Vol. 3: Sorting and Searching — Big-O notation and sorting complexity
- Radix sort (LSD) — classical least-significant-digit pass analysis
- `man 3` write / malloc / free — authorized external functions
- checker_linux / community test scripts — operation validation during development

### AI usage

AI tools were used for: designing test scenarios (parser edge cases, exhaustive permutation tests), diagnosing a memory leak in the bonus checker, discussing the `--bench` output channels (stdout/stderr) against the subject, and reviewing this README. All generated code was reviewed, tested and rewritten where necessary; the algorithmic choices and their complexity justification are the authors'.