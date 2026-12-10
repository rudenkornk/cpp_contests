# Encrypted Message

Problem D: Encrypted Message.

| Time limit | Memory limit |
| ---------- | ------------ |
| 1 second   | 64 MB        |

**Input:** standard input or `input.txt`.
**Output:** standard output or `output.txt`.

You are given an encrypted message $Y$ and a sequence of cyclic shifts used to obtain
the encrypted message from the original message $X$.

Each cyclic shift is specified by three parameters $i$, $j$, and $k$.
Applying a cyclic shift with parameters $(i, j, k)$ to the current string $Z$ means
cyclically shifting the substring $Z[i..j]$ to the right $k$ times (from the $i$-th
to the $j$-th character, inclusive).

For example, applying a cyclic shift with parameters $(2, 5, 3)$ to the string
$Z = z_1 z_2 z_3 z_4 z_5 z_6$ produces $z_1 z_3 z_4 z_5 z_2 z_6$.
Characters in messages are numbered starting from one.

Using this information, restore the original message.

## Input Format

The first line contains the encrypted message, a nonempty string consisting of
$N$ lowercase Latin letters, where $1 \le N \le 50000$.
The second line contains the number of shifts $M$, where $1 \le M \le 50000$.

The next $M$ lines contain the sequence of cyclic shifts in the order in which
they were applied to the original message.
Each shift is described by three integers $i$, $j$, and $k$, where
$1 \le i < j \le N$ and $1 \le k \le j-i$.

## Output Format

Output the original message on a single line.

## Example

Input:

```text
logoduck
3
1 3 1
4 5 1
1 4 1
```

Output:

```text
goodluck
```
