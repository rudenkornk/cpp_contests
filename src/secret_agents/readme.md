# Secret Agents

Problem E: Secret Agents.

| Time limit  | Memory limit |
| ----------- | ------------ |
| 2.5 seconds | 64 MB        |

**Input:** standard input or `input.txt`.
**Output:** standard output or `output.txt`.

Several secret agents are patrolling an area in search of a criminal.
They communicate using identical radios, each with a maximum transmission distance $R$.
The agents remain at their initial positions and do not move.

As soon as any agent spots the criminal, that agent must pass the news and coordinates
to all other agents.
An agent can transmit the message to agents within radio range, who can then relay
it to their own neighbors, and so on.

Given the initial positions of the agents, determine the minimum value of $R$
that allows every agent to receive the message, regardless of which agent sends it first.

## Input Format

The first line contains the number of agents $n$, where $1 \le n \le 1000$.
Each of the next $n$ lines contains two integers $x$ and $y$, the coordinates of an agent,
where $-10^9 \le x, y \le 10^9$.

## Output Format

Output a single real number with ten digits after the decimal point:
the minimum possible value of $R$.
The answer must differ from the correct answer by no more than $10^{-4}$.
Ten decimal places are recommended to avoid rounding errors.

## Example

Input:

```text
4
0 0
2 0
2 2
0 2
```

Output:

```text
2.0000000000
```
