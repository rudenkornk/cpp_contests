# Coin Board

Problem C: Board with Coins.

| Time limit | Memory limit |
| ---------- | ------------ |
| 1 second   | 64 MB        |

**Input:** standard input or `input.txt`.
**Output:** standard output or `output.txt`.

You are given a board consisting of $N \times M$ cells, with $N$ rows and $M$ columns.
Each cell contains a coin lying either heads up or tails up.
In one action, you may flip any two coins that are adjacent horizontally or vertically.

Determine the minimum number of actions needed to arrange the coins in a checkerboard pattern,
with heads and tails alternating (there are exactly two such patterns),
or report that this is impossible.

## Input Format

The first line contains two integers $N$ and $M$, where $1 \le N \cdot M \le 20$, giving the dimensions of the board.
The next $N$ lines contain $M$ characters each, describing the board.
A `0` denotes a coin lying heads up, and a `1` denotes a coin lying tails up.

## Output Format

Output the minimum number of actions, or `-1` if no solution exists.

## Example 1

Input:

```text
2 3
001
011
```

Output:

```text
2
```

## Example 2

Input:

```text
2 2
01
00
```

Output:

```text
-1
```

## Notes

In the first example, one optimal sequence of flips is:

```text
001
011

010
011

010
101
```
