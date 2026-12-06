/* Assignment 03 (Question 4 - Pentagon pattern)
 * Name: Abdul Wasy Khanzada
 * Roll No: 26K-0023
 * Course: Programming Fundamentals
 * Course Instructor: Sir Farooque Zaidi
 * Dated: 4/12/2026
 

 * PATTERN DESCRIPTION (N must be an odd number, N >= 3)    (Take N = 5 as an example)
 -> Total rows   = 2N - 1   ->  (N = 5, rows = 9)
 -> Total columns = 4N - 3  (columns and rows are counted from 0)     ->  (N = 5, columns = 17)
 -> The centre line of the shape is column 2N - 2. The top corner (a single star)
    is on this line in row 0.        ->  (N = 5, centre column = 8)
 -> The widest row is row N - 1. It has one star at column 0 and one at
    the last column (4N - 4).     ->  (N = 5, widest row = row 4, stars at columns 0 and 16)
 -> Top part (rows 0 to N-1): two sloping sides, both going 2 columns
    outward for every row down. Each side has N stars.
 -> Bottom part (rows N to 2N-3): two sloping sides coming back in by
    1 column for every row down.
 -> Last row (2N - 2): the base of the pentagon. It has N stars with one
    space between them, from column N - 1 to column 3N - 3.
 -> Everything else is blank.
*/

#include <stdio.h>

int main() {
    int N;                      // size of the pattern
    // ask the user for N
    printf("Enter an odd value of N (3 or more): ");
    scanf("%d", &N);

    // Validating the input
    if (N < 3 || N % 2 == 0){
        printf("Invalid input! N must be odd and at least 3.\n");
        return 1;
    }

    // calculate the size of the pattern
    int rows = 2 * N - 1;       // total rows = 2N - 1
    int cols = 4 * N - 3;       // total columns = 4N - 3
    int center = 2 * N - 2;     // centre column = 2N - 2

    
    int t;                      // how far we are below the widest row
    int star;                   // 1 if we should print a star at (i, j)
    // go through every row and every column
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            star = 0;   // assume blank, then check if this spot is on the outline/border of the pentagon

            if (i <= N - 1)
            {
                // top part: the two sides go outward from the centre
                if (j == center - 2 * i || j == center + 2 * i)
                    star = 1;
            }
            else if (i < rows - 1)
            {
                // bottom sloping sides: they come back in by 1 per row
                t = i - (N - 1);
                if (j == t || j == cols - 1 - t)
                    star = 1;
            }
            else
            {
                // last row: N stars with a space between them
                if (j >= N - 1 && j <= 3 * N - 3 && j % 2 == 0)
                    star = 1;
            }

            if (star == 1)
                printf("*");
            else
                printf(" ");
        }
        printf("\n");   // next row
    }

    return 0;
}
