# Minimum Road Cost

Problem F: Minimum Road Cost.

| Time limit  | Memory limit |
| ----------- | ------------ |
| 0.5 seconds | 64 MB        |

**Input:** standard input or `input.txt`.
**Output:** standard output or `output.txt`.

The cities of Pandeia are connected by two-way roads.
Initially, every city is reachable from every other city.
Each road has a known cost of destruction.

Destroy exactly one road so that some pair of cities can no longer reach one another.
Find the minimum cost of doing this or determine that it is impossible.

## Input Format

The first line contains two integers $n$ and $m$ ($1 \le n, m \le 50\,000$), the numbers of cities and roads.
The cities are numbered from $1$ to $n$.

Each of the next $m$ lines contains three integers $a$, $b$, and $c$ ($1 \le a, b \le n$, $a \ne b$,
$1 \le c \le 1\,000\,000\,000$).
The road connects cities $a$ and $b$, and its destruction costs $c$.
There is at most one road between any pair of distinct cities.

## Output Format

Output one integer: the minimum cost of destroying a road that disconnects the road network.
If no such road exists, output `-1`.

## Examples

### Example 1

Input:

```text
7 8
1 2 1
2 3 2
3 4 3
4 1 4
3 5 5
5 6 6
6 7 7
7 5 8
```

Output:

```text
5
```

### Example 2

Input:

```text
6 7
1 2 1
2 3 2
3 1 3
2 4 4
4 5 5
5 6 6
6 2 7
```

Output:

```text
-1
```
