# DNA Pattern Matching using KMP (Linear and Circular)

A C program that finds all occurrences of a pattern in a DNA sequence (characters `A`, `C`, `G`, `T`) using the Knuth–Morris–Pratt algorithm, for both linear and circular sequences. In a circular sequence, the last character is connected to the first.

---

## Files

```
.
├── kmp_dna.c
├── input.txt
└── README.md
```

## Input format

`input.txt` has two lines:

```
<DNA sequence>
<pattern>
```

The pattern length does not exceed the sequence length. Indices are 0-based and printed in ascending order, including overlapping matches. If there is no match, the program prints `Not Found`.

## Approach

**Linear matching.** Build the LPS (longest proper prefix that is also a suffix) array for the pattern. Scan the text once. On a mismatch, the pattern index falls back to `lps[j-1]`, so the text index never moves backward. After a full match, set `j = lps[j-1]` to find overlapping occurrences.

**Circular matching.** Build the extended text:

```
T = seq + seq[0..m-2]      (length n + m - 1)
```

Run the same KMP search on `T`. Every match start is at most `n - 1`, so no start index is duplicated.

## Examples

**Case 1** (`input.txt`):
```
ATATAT
ATA
```
Output:
```
Linear Matching: 0 2
Circular Matching: 0 2 4
```

**Case 2** (`input.txt`):
```
ACGT
TAC
```
Output:
```
Linear Matching: Not Found
Circular Matching: 3
```

## KMP vs Rabin–Karp

| Aspect | KMP | Rabin–Karp |
|---|---|---|
| Matching technique | Character comparison guided by the LPS array | Rolling hash comparison; characters are verified only when hashes match |
| Preprocessing | O(m) LPS array | O(m) pattern hash |
| Time (average) | O(n + m) | O(n + m) |
| Time (worst) | O(n + m), guaranteed | O(n · m) when collisions force repeated verification |
| Extra space | O(m) | O(1) |
| Determinism | Exact and deterministic | Depends on the hash function and modulus |
| Circular matching | Extend the text by m-1 characters | Same extension; the rolling hash continues across the wrap-around |
| Multiple patterns | One run per pattern | Easily extended with a set of pattern hashes |

KMP is the better choice when a guaranteed linear worst case is needed. DNA's small four-letter alphabet makes repetitive patterns, and so hash collisions, more likely.

## Compile and run

```bash
gcc kmp_dna.c -o kmp_dna
./kmp_dna
```

## Complexity

- **Time:** O(m) to build the LPS array, plus O(n) for the linear search and O(n + m) for the circular search, so O(n + m) overall
- **Space:** O(n + m)
