# Maximum Company Size

Problem E: Maximum Company Size.

| Time limit  | Memory limit |
| ----------- | ------------ |
| 0.5 seconds | 64 MB        |

**Input:** standard input or `input.txt`.
**Output:** standard output or `output.txt`.

Choose as many employees as possible from $n$ candidates and organize them into a company.
The company has exactly one director.
Every other employee has exactly one immediate manager, and following the chain of immediate managers must lead to the director.
An employee can have any number of direct reports, including none.

An employee $A$ is a manager of employee $B$ if $A$ can be reached from $B$ by following one or more immediate-manager links.
No employee may distrust any of their managers, whether immediate or higher up in the hierarchy.

The candidates played Durak against one another.
Distrust is defined as follows:

- If $A$ beat $B$ at least once, then $A$ distrusts $B$.
- If $A$ distrusts $B$ and $B$ distrusts $C$, then $A$ distrusts $C$.

For example, if $A$ beat $B$ and $B$ beat $C$, then $A$ distrusts both $B$ and $C$, and $B$ distrusts $C$.
A draw does not create distrust by itself.
Distrust is determined from all games before employees are chosen.
It still applies if some candidates in the chain are not hired.

## Input Format

The first line contains two integers $n$ and $m$ ($1 \le n, m \le 50\,000$), the number of candidates and the number of games.
The candidates are numbered from $1$ to $n$.

Each of the next $m$ lines contains the numbers of two players, each between $1$ and $n$, followed by the result:

- `1`: The first player won.
- `2`: The second player won.
- `3`: The game was a draw.

## Output Format

Output one integer: the maximum number of employees that can be hired under these rules.

## Examples

### Example 1

Input:

```text
4 3
1 2 1
2 3 1
3 4 1
```

Output:

```text
4
```

### Example 2

Input:

```text
3 6
1 2 1
1 2 2
1 3 1
1 3 2
2 3 1
2 3 2
```

Output:

```text
1
```

### Example 3

Input:

```text
9 19
1 6 1
1 7 1
2 6 1
2 7 1
1 2 1
1 2 2
3 6 1
3 7 1
4 6 1
4 7 1
5 6 1
5 7 1
3 4 1
4 5 1
5 3 1
6 8 1
6 9 1
7 8 1
7 9 1
```

Output:

```text
8
```
