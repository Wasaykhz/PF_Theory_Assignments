/* Assignment 03 (Question 6 - First N taxicab numbers)
 * Name: Abdul Wasy Khanzada
 * Roll No: 26K-0023
 * Course: Programming Fundamentals
 * Course Instructor: Sir Farooque Zaidi
 * Dated: 28/11/2026
 * 
 * Run like this:  ./TaxiCabProblem.exe 10
 *
 * Idea: make all sums a^3 + b^3 for a and b up to m, sort them, and look for
 * equal sums sitting next to each other. If we do not find N numbers we
 * double m and try again, so there is no fixed upper limit.
*/

#include <stdio.h>
#include <stdlib.h>

// one cube sum and the two numbers that made it
struct Pair {
    unsigned long long sum;
    int a;
    int b;
};

// this tells qsort how to compare two pairs (smaller sum first)
int compareSums(const void *p1, const void *p2)
{
    const struct Pair *x = (const struct Pair *)p1;
    const struct Pair *y = (const struct Pair *)p2;

    if (x->sum < y->sum) return -1;
    if (x->sum > y->sum) return 1;
    return 0;
}

int main(int argc, char *argv[])
{
    int N;                          // how many taxicab numbers we want
    int m = 20;                     // area of search, a and b go from 1 to m
    int a, b;
    int total;                      // number of pairs in the area of search
    int k;                          // index in the pairs array
    int i, j, r;                    // i = start of a run, j = end of the run
    int found;                      // taxicab numbers found in this area of search
    int printed;                    // taxicab numbers printed so far
    unsigned long long limit;       // sums up to m^3 are fully known
    struct Pair *pairs;

    // check the command line argument
    if (argc != 2) {
        printf("Usage: %s N\n", argv[0]);
        return 1;
    }
    N = atoi(argv[1]);
    if (N < 1) {
        printf("Error: N must be a whole number >= 1.\n");
        return 1;
    }

    // keep making the area of search bigger until it has N taxicab numbers
    while (1) {
        total = m * (m + 1) / 2;    // pairs with 1 <= a <= b <= m
        pairs = (struct Pair *)malloc(total * sizeof(struct Pair));
        if (pairs == NULL)
        {
            printf("Memory allocation failed.\n");
            return 1;
        }

        // make every sum a^3 + b^3
        k = 0;
        for (a = 1; a <= m; a++) {
            for (b = a; b <= m; b++) {
                pairs[k].sum = (unsigned long long)a * a * a + (unsigned long long)b * b * b;
                pairs[k].a = a;
                pairs[k].b = b;
                k++;
            }
        }

        // sort them so equal sums come together
        qsort(pairs, total, sizeof(struct Pair), compareSums);

        // a sum that is <= m^3 cannot use a cube bigger than m^3, so all its
        // ways are inside the area of search. Bigger sums may be missing some ways.
        limit = (unsigned long long)m * m * m;

        // count the runs of 2 or more equal sums (these are taxicab numbers)
        found = 0;
        i = 0;
        while (i < total && pairs[i].sum <= limit) {
            j = i;
            while (j + 1 < total && pairs[j + 1].sum == pairs[i].sum)
                j++;                // j is the last pair with this sum
            if (j > i)
                found++;
            i = j + 1;
        }

        if (found >= N)
            break;                  // we have enough, stop

        free(pairs);                // not enough, so double the area of search
        m = m * 2;
    }

    // print the first N taxicab numbers
    printed = 0;
    i = 0;
    while (i < total && printed < N) {
        j = i;
        while (j + 1 < total && pairs[j + 1].sum == pairs[i].sum)
            j++;

        if (j > i) {                 // same sum made in 2 or more ways
            printed++;
            printf("%d. %llu = ", printed, pairs[i].sum);
            for (r = i; r <= j; r++)
            {
                printf("%d^3 + %d^3", pairs[r].a, pairs[r].b);
                if (r < j)
                    printf(" = ");
            }
            printf("\n");
        }
        i = j + 1;
    }

    free(pairs);                    // give the memory back
    return 0;
}
