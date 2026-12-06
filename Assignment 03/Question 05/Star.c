/* Assignment 03 (Question 5 - Star pattern)
 * Name: Abdul Wasy Khanzada
 * Roll No: 26K-0023
 * Course: Programming Fundamentals
 * Course Instructor: Sir Farooque Zaidi
 * Dated: 04/12/2026


 * PATTERN DESCRIPTION (N must be an odd number, N >= 3)                -> (Take N = 5 as an example)
 -> Total rows   = 3N - 2                                               -> (N = 5, rows = 13)
 -> Total columns = 4N - 3  (rows and columns are counted from 0)       -> (N = 5, columns = 17)
 -> The centre line of the star is column 2N - 2. The top point (one
    star) is on this line in row 0.                                     -> (N = 5, centre column = 8)
 -> Top point: two sides go down and outward by 1 column per row until
    row N - 2.                                                          -> (N = 5, top point = row 0, sides go down to row 3)
 -> Row N - 1 is the shoulder line. It has two horizontal arms, each    -> (N = 5, shoulder line = row 4, left arm = column 0 to 4,
    made of N stars, one at the left edge and one at the right edge.        right arm = column 12 to 16)
 -> Arm sides: from the end of each arm a side goes down and inward by
    1 column per row, for N - 1 rows (until row 2N - 2).                -> (N = 5, arm sides go down to row 8)
 -> Legs: from there two legs go down and outward by 1 column per row   
    until the bottom row (row 3N - 3), where the two foot stars are on  -> (N = 5, legs go down to row 12,
    column 0 and the last column (4N - 4).                                  foot stars at column 0 and 16)
 -> Inside the legs, each foot also has an inner edge that goes 2
    columns inward for every row up. It starts next to the centre line  -> (N = 5, inner edges start at row 9, 
    in row 2N - 1 and has N - 2 stars on each side.                         column 7 and 9, and go up to row 11,
 -> Everything else is blank.
*/

#include <stdio.h>

int main() {
    int N;          // size of the pattern
    // asking the user for pattern size N
    printf("Enter an odd value of N (3 or more): ");
    scanf("%d", &N);

    // Validating the input
    if (N < 3 || N % 2 == 0) {
        printf("Invalid input! N must be odd and at least 3.\n");
        return 1;
    }

    // calculating the parameters of the pattern
    int rows = 3 * N - 2;
    int cols = 4 * N - 3;
    int center = 2 * N - 2;

    int star;       // 1 if we should print a star at (i, j)
    int t;          // t -> distance from the shoulder line or legs
    int s;          // s -> distance from the inner edge of the legs
        
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            star = 0;   // blank unless one of the rules below says star

            if (i <= N - 2) {
                // top point: two sides going outward
                if (j == center - i || j == center + i)
                    star = 1;
            }
            else if (i == N - 1) {
                // shoulder line: arm of N stars at each end
                if (j < N || j >= cols - N)
                    star = 1;
            }
            else if (i <= 2 * N - 2) {
                // sides under the arms: coming inward by 1 per row
                t = i - (N - 1);        // distance from the shoulder line
                if (j == t || j == cols - 1 - t)
                    star = 1;
            }
            else {
                // legs part (rows 2N-1 to 3N-3)

                // outer edge of each leg goes outward by 1 per row
                t = i - (2 * N - 2);
                if (j == N - 1 - t || j == 3 * N - 3 + t)
                    star = 1;

                // inner edge of each leg: 2 columns per row, N-2 stars
                s = i - (2 * N - 1);
                if (s <= N - 3)
                {
                    if (j == center - 1 - 2 * s || j == center + 1 + 2 * s)
                        star = 1;
                }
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
