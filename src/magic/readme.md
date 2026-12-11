# Magic

Problem B: Magic.

| Time limit | Memory limit |
| ---------- | ------------ |
| 1 second   | 64 MB        |

**Input:** standard input or `input.txt`.
**Output:** standard output or `output.txt`.

The cities of a fairy-tale country are connected by two-way roads.
It is possible to travel from any city to any other city.
No road connects a city to itself, and at most one road connects any pair of distinct cities.

A yellow wizard and a blue wizard are traveling to a conference in the capital, city $f$.
Each wizard paints every road they travel along in their own color.
A road used by both wizards turns green.
Both wizards dislike green and want to choose their routes so that as few roads as possible turn green.
Initially, all roads are unpainted.

Solve the problem for $k$ pairs of starting cities.
The pairs are considered independently: all roads are initially unpainted for each pair.

## Input Format

The first line contains two integers $n$ and $m$, the numbers of cities and roads
($1 \le n \le 100\,000$, $1 \le m \le 500\,000$).
The cities are numbered from $1$ to $n$.

The second line contains an integer $f$, the number of the capital city ($1 \le f \le n$).

Each of the next $m$ lines contains two integers $a_i$ and $b_i$,
the numbers of the cities connected by a road.

The next line contains an integer $k$, the number of pairs of starting cities ($1 \le k \le 100\,000$).
Each of the next $k$ lines contains two integers: the starting cities of the yellow and blue wizards, respectively.

## Output Format

For each pair, output on a separate line the minimum number of roads that turn green
when both wizards reach the capital.
Output the answers in the same order as the pairs in the input.

## Example

Input:

```text
6 6
1
1 2
2 3
3 4
4 2
4 5
3 6
2
5 6
6 6
```

Output:

```text
1
2
```
