# Question 4: Pentagon pattern

## Problem

Print a pentagon outline of `*` for an odd value of N, with the pattern described in the header comment of the source file.

## Files

- `Pentagon.c`: the program

## Output

For N = 5

<img width="1920" height="1080" alt="image" src="https://github.com/user-attachments/assets/c07d9d19-d1a3-42dd-97ff-dd035f25a53f" />


For N = 11

<img width="1920" height="1080" alt="image" src="https://github.com/user-attachments/assets/5a825235-276a-4b6d-9c12-d2024fbea52f" />


**Invalid input:** N = 6

<img width="1920" height="1080" alt="image" src="https://github.com/user-attachments/assets/2f58f3eb-cfc8-43d2-a1ed-60a8a85f6cc9" />


## How the program works

1. Ask for N and check that it is odd and at least 3.
2. Work out the number of rows, the number of columns and the centre column from N.
3. Two nested loops visit every position (row `i`, column `j`).
4. An `if / else if` chain decides whether the position is on the outline, using the rules above. A flag `star` is set to 1 if it is.
5. Print `*` when `star` is 1, otherwise a space, and print a newline after each row.

Pattern rules (rows and columns are counted from 0):

| Part | Rows | Where the stars are |
|---|---|---|
| Size | 2N - 1 rows | 4N - 3 columns, centre column is 2N - 2 |
| Top corner and upper sides | 0 to N - 1 | columns centre - 2i and centre + 2i |
| Lower sides | N to 2N - 3 | columns t and (last column - t), t = row - (N - 1) |
| Base | last row | N stars, one space apart, from column N - 1 to 3N - 3 |

I worked out the rules from the N = 3 and N = 5 figures in assignment pdf.
