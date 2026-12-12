# Carnotaur Guardians

Problem C: Carnotaur Guardians.

| Time limit | Memory limit |
| ---------- | ------------ |
| 2 seconds  | 64 MB        |

**Input:** standard input or `input.txt`.
**Output:** standard output or `output.txt`.

Carnotaurs take care of their offspring.
Every dinosaur except the original ancestor has an older dinosaur as its guardian.
If a guardian is eaten, its direct wards come under the care of the eaten dinosaur's guardian.

Carnotaurs do not fight each other.
Instead, they ask their elders to settle disputes.
A dinosaur's guardian, its guardian's guardian, and so on are called its super-guardians.
To settle a dispute between two dinosaurs, find the youngest of their common super-guardians.

There are two special cases.
If one of the disputants is a super-guardian of the other, that disputant settles the dispute.
If a dinosaur disputes with itself, it settles the dispute on its own.

Process the births and disappearances of dinosaurs and help them settle their disputes.

## Input Format

The first line contains an integer $M$ ($1 \le M \le 200\,000$), the number of events.
Each of the next $M$ lines describes one event:

- `+ v`: A new dinosaur is born, and dinosaur $v$ becomes its guardian.
  The newborn receives the smallest positive integer that has never been assigned to any dinosaur.
- `- v`: Dinosaur $v$ is eaten.
- `? u v`: Dinosaurs $u$ and $v$ need to settle a dispute.

Initially, only the original ancestor, dinosaur $1$, exists.
It is guaranteed that the original ancestor will never be eaten.

## Output Format

For each event `? u v`, output on a separate line the number of the dinosaur that settles the dispute.
Output the answers in the order in which the events appear in the input.

## Example

Input:

```text
11
+ 1
+ 1
+ 2
? 2 3
? 1 3
? 2 4
+ 4
+ 4
- 4
? 5 6
? 5 5
```

Output:

```text
1
1
2
2
5
```
