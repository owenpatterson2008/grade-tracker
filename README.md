# Grade Tracker

A command-line program written in C that reads my course marks from a text file, calculates my current weighted average, and works out what mark I need on the remaining work to reach a target grade.
My third programming project as a first-year engineering student at Dalhousie University.

## What it does
- Reads every assessment from `grades.txt` (name, weight %, mark %)
- Calculates the weighted average of the work graded so far
- **"What do I need?" feature:** asks for a target final grade and calculates the mark needed on the rest of the course
- Tells you when a target is impossible (needs more than 100%) or already secured
- Saves the results to `report.txt`

## Input file format
One assessment per line: name, weight (%), mark (%). Names can't contain spaces, so use underscores.

```
Assignment_1 5 88
Midterm 25 74
Lab_3 5 82
```

A sample `grades.txt` is included in this repository.

## The math
- Weighted average = sum of (weight × mark) ÷ total weight graded
- Mark needed = (target × 100 − sum of (weight × mark)) ÷ (100 − total weight graded)

## How to run
Put `grades.txt` in the same folder as the program, then compile and run:

```
gcc grade_tracker.c -o grade_tracker
./grade_tracker
```

On [onlinegdb.com](https://www.onlinegdb.com), add `grades.txt` as a second file in the project before clicking Run.

## Example
Using the sample file (60% of the course graded, 81.75% average so far):

```
Is there a specific grade that you want to reach?
Enter 1 for yes and 0 for No: 1
What final grade do you want (%)? 85
You need 89.88% on the remaining 40% of the course.
```

`report.txt` then contains:

```
your current weighted average is: 81.75
To finish with 85%, you need 89.88% on the remaining work
```

## Testing
| Case | Result |
|---|---|
| Target 85% | Needs 89.88% (matches hand calculation: 3595 ÷ 40) |
| Target 110% | "Not possible" |
| Target 30% | "Already secured" |
| `grades.txt` missing | "Could not open file" instead of crashing |

## What I learned
- **File input and output:** opening files with `fopen`, reading them line by line with `fscanf`, writing a report with `fprintf`, and closing them with `fclose`.
- **Arrays:** storing each assessment's weight and mark in arrays, with a size limit so the program can't run past the end of them.
- **Safe file reading:** checking that `fopen` didn't return `NULL`, and checking that `fscanf` read all three values on each line.
- **Pointers:** returning the calculated mark from a function through a pointer parameter.
- **Edge cases:** handling impossible targets, targets already reached, and avoiding a divide-by-zero when all work is graded.
