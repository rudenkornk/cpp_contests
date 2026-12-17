# Spanning Tree

Problem D: Spanning Tree.

| Time limit  | Memory limit |
| ----------- | ------------ |
| 2.5 seconds | 128 MB       |

**Input:** standard input or `input.txt`.
**Output:** standard output or `output.txt`.

You are given a connected undirected graph $G$ with $n$ vertices and $m$ edges.
Each edge has a positive integer weight.
A spanning tree of $G$ is a tree that contains all vertices and uses only edges of $G$.

Find a spanning tree whose heaviest edge has the smallest possible weight among all spanning trees of $G$.
Output only that weight.

The required worst-case running time is $O(m + n \log m)$.

## Input Format

The first line contains two integers $n$ and $m$ ($2 \le n \le 10\,000$, $1 \le m \le 1\,000\,000$):
the numbers of vertices and edges, respectively.
Vertices are numbered from $1$ to $n$.

Each of the next $m$ lines contains three integers $a$, $b$, and $c$ ($1 \le a, b \le n$,
$1 \le c \le 1\,000\,000\,000$), giving the endpoints and weight of one edge.

Self-loops ($a = b$) and parallel edges are allowed.
Each line describes a separate edge, even if another edge has the same endpoints and weight.

## Output Format

Output one integer: the smallest possible weight of the heaviest edge in a spanning tree.

## Example

Input:

```text
4 4
1 2 1
2 3 2
3 4 3
4 1 4
```

Output:

```text
3
```
