# Postal Robot

Problem A: Postal Robot.

| Time limit | Memory limit |
| ---------- | ------------ |
| 2 seconds  | 512 MB       |

**Input:** standard input or `input.txt`.
**Output:** standard output or `output.txt`.

The postal robot that delivered mail to the various corners of country X has broken down.
Country X can be represented as an $N \times M$ grid, where each cell is either passable or impassable.
Previously, when the robot needed to travel from point $A$ to point $B$, it calculated the shortest path
through free cells and reached its destination, or reported that delivery was impossible.

The robot can move only to cells sharing a side with its current cell.
It must turn when changing its direction of movement.
It can turn left, right, or by 180 degrees to face the opposite direction.
Turns do not contribute to the length of a path.

Due to a malfunction, after turning left the robot cannot turn left again until it has turned right, and vice versa.
180-degree turns are independent of this rule and do not affect it.
However, the robot cannot make more than one turn while in a cell.

Write a modified program that allows the robot to calculate shortest paths despite this malfunction.

## Input Format

The first line contains two integers $N$ and $M$, where $1 \le N, M \le 1000$.
The next $N$ lines contain $M$ characters each.
A `.` denotes a free cell, and a `#` denotes an impassable cell.

The next line contains two integers $r_1$ and $c_1$, where $1 \le r_1 \le N$ and $1 \le c_1 \le M$,
giving the robot's initial position (row number followed by column number).
The final line contains the coordinates of the destination in the same format.

Before taking its first step, the robot may face any direction.
The starting and destination cells are guaranteed to be free.

## Output Format

If no valid path exists, output `-1`.
Otherwise, output $K$, the number of steps in the shortest path.
Then output $K + 1$ lines describing the cells on the route.
The first cell must be the starting position and the last cell must be the destination.

## Example

Input:

```text
5 5
#...#
..#.#
..#.#
..#.#
#....
2 2
2 4
```

Output:

```text
10
2 2
3 2
4 2
5 2
5 3
5 4
5 5
5 4
4 4
3 4
2 4
```
