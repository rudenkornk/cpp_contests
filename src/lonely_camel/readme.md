# Lonely Camel

Problem B: Lonely Camel.

| Time limit | Memory limit |
| ---------- | ------------ |
| 3 seconds  | 64 MB        |

**Input:** standard input or `input.txt`.
**Output:** standard output or `output.txt`.

Peter the camel dislikes other camels so much that he tries to meet them as rarely as possible.
Fortunately, his desert is vast, so such encounters are quite rare.
Like all other camels, Peter spends his life wandering from one oasis to another.

Paths between many oases were established long ago, and all camels strictly follow them.
The existence of a path from oasis $a$ to oasis $b$ does not imply that there is a path in the opposite direction
(otherwise, the return journey might require walking uphill, which camels strongly dislike).
Some paths lead from an oasis back to itself, and there may be several paths between the same two oases.

While traveling between oases, Peter may encounter several other camels.
Over the years, he has made a map indicating how many camels he will meet on each path.
Help Peter travel between two given oases while encountering as few other camels as possible.

## Input Format

The first line contains two integers $N$ and $M$, where $1 \le N \le 5000$ and $0 \le M \le 20000$:
the numbers of oases and paths, respectively.

Each of the next $M$ lines contains three integers $a_i$, $b_i$, and $c_i$,
where $1 \le a_i, b_i \le N$ and $0 \le c_i \le 2$.
Peter will encounter $c_i$ camels while following the path from oasis $a_i$ to oasis $b_i$.

The next line contains an integer $K$, where $0 \le K \le 10000$ and $0 \le K \cdot N \le 2 \cdot 10^7$:
the number of Peter's queries.
Each of the next $K$ lines contains two integers $x_i$ and $y_i$, where $1 \le x_i, y_i \le N$,
indicating that Peter needs to travel from oasis $x_i$ to oasis $y_i$.

## Output Format

Output the answer to each query on a separate line.
If no path exists for a query, output `-1` for that query.

## Example

Input:

```text
5 4
1 2 2
2 3 0
2 4 2
3 4 1
2
1 4
2 5
```

Output:

```text
3
-1
```
