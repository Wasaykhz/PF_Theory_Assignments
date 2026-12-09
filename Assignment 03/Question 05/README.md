# Question 5: Star pattern 

| Field | Information |
| :--- | :--- |
| **NAME** | **ABDUL WASY KHANZADA** |
| **ROLL NO** | **26K - 0023** |
| **PROGRAM** | **BS-AI** |
| **SECTION** | **1A** |
| **Program** | **Star pattern** |
| **Pictures** | **C Code Output** |

## Problem

Print a five-pointed star outline of `*` for an odd value of N, with the pattern described in the header comment of the source file.

## Files

- `Star.c`: the program


## IPO Chart

| Category | Details |
| :--- | :--- |
| **Input** | • `N` (an odd number, 3 or more) |
| **Process** | • Check `N` is odd and at least 3<br>• `rows = 3N-2`, `columns = 4N-3`, `centre column = 2N-2`<br>• Visit every row `i` and column `j`<br>• Decide if `(i, j)` is on the star: top point, arms, sides, legs (outer and inner edge)<br>• Print `*` or a space |
| **Output** | • The five-pointed star outline made of `*`<br>• Error message for a wrong `N` |


## Pseudocode

<img width="3056" height="4080" alt="Q05A" src="https://github.com/user-attachments/assets/53c82059-49c9-42dd-a2cd-8daebc738d95" />
<img width="4072" height="1113" alt="Q05B" src="https://github.com/user-attachments/assets/9f87b77f-ca13-4006-beca-e97a6060058b" />


## How the program works

1. Ask for N and check that it is odd and at least 3.
2. Work out the number of rows, the number of columns and the centre column from N.
3. Two nested loops visit every position (row `i`, column `j`).
4. An `if / else if` chain decides whether the position is on the outline, using the rules above. A flag `star` is set to 1 if it is.
5. Print `*` when `star` is 1, otherwise a space, and print a newline after each row.

Pattern rules (rows and columns are counted from 0):

| Part | Rows | Where the stars are |
|---|---|---|
| Size | 3N - 2 rows | 4N - 3 columns, centre column is 2N - 2 |
| Top point | 0 to N - 2 | columns centre - i and centre + i |
| Shoulder line | N - 1 | an arm of N stars at each end |
| Sides under the arms | N to 2N - 2 | columns t and (last column - t), t = row - (N - 1) |
| Outer edge of the legs | 2N - 1 to 3N - 3 | columns N - 1 - t and 3N - 3 + t, t = row - (2N - 2) |


## Output

**Run 1:** N = 5

<img width="1920" height="1080" alt="image" src="https://github.com/user-attachments/assets/f08e4474-60c7-42e6-88c6-7bd7df547e22" />


**Run 1:** N = 11

<img width="1920" height="1080" alt="image" src="https://github.com/user-attachments/assets/6e32a04c-b648-4d25-9c1e-08cbf96c94fb" />


**Invalid input:** N = 4

<img width="1920" height="1080" alt="image" src="https://github.com/user-attachments/assets/b532ec82-dcfe-4ce2-87fb-8c6901131ae8" />

| Inner edge of the legs | 2N - 1 to 3N - 4 | columns centre - 1 - 2s and centre + 1 + 2s, s = row - (2N - 1) |

I worked out the rules from the N = 3 and N = 5 figures in assignment pdf
