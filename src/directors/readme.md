# Directors

Problem A: Directors.

| Time limit  | Memory limit |
| ----------- | ------------ |
| 0.5 seconds | 64 MB        |

**Input:** standard input or `input.txt`.
**Output:** standard output or `output.txt`.

A corporation employs $n$ employees.
Initially, no employee has an immediate manager.
Over time, employees are assigned other employees as their immediate managers.
Once an employee has been assigned an immediate manager, this assignment cannot be canceled or changed.
The management relationships must not contain cycles.

An employee without an immediate manager is called a director.
To find the director of employee $a$, follow the chain of immediate managers until a director is reached.
If employee $a$ is a director, the answer is $a$ itself.

Process a sequence of queries of two types: assign employee $a$ as the immediate manager of employee $b$,
or find the director of employee $a$.
Invalid assignments must be rejected.

## Input Format

The first line contains two integers $n$ and $m$, where $1 \le n, m \le 100000$:
the numbers of employees and queries, respectively.
Employees are numbered from $1$ to $n$.

Each of the next $m$ lines contains one query:

- Two integers $a$ and $b$: assign employee $a$ as the immediate manager of employee $b$.
- One integer $a$: find the director of employee $a$.

All employee numbers are in the range from $1$ to $n$.

## Output Format

Output the answer to each query on a separate line in the order in which the queries were received.

For a manager assignment query, output `1` and perform the assignment if both conditions hold:

- Employee $b$ has not yet been assigned an immediate manager.
- Assigning employee $a$ as the manager of employee $b$ does not create a cycle, including a self-loop when $a = b$.

Otherwise, output `0` and leave the management relationships unchanged.

For a director query, output the employee number of the director of employee $a$.
Output exactly $m$ answers in total.

## Example

Input:

```text
4 22
1
2
3
4
1 2
3 2
1
2
2 3
1
2
3
3 4
1
2
3
4
4 1
1
2
3
4
```

Output:

```text
1
2
3
4
1
0
1
1
1
1
1
1
1
1
1
1
1
0
1
1
1
1
```

## Notes

The required time complexity is $o(m \log n) + O(n)$.
Here, $o$ is little-o notation, not big-O notation.
