/* Assignment 03 (Question 1 - Conway's Game of Life)
 * Name: Abdul Wasy Khanzada
 * Roll No: 26K-0023
 * Course: Programming Fundamentals
 * Course Instructor: Sir Farooque Zaidi
 * Dated: 28/11/2026
 -> Uses dynamic 2D arrays (int **), command line argument and file handling.
 -> Run like this:  .\ConwaysGameOfLife.exe input.txt
*/

#include <stdio.h>
#include <stdlib.h>

// Defining functions for clean code
// Function for displaying generations
void DisplayGen(int **gen, int n, int G){
    printf("Generation: %d\n",G);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (gen[i][j] == 1)     printf("* ");
            else    printf(". "); 
        }
        printf("\n");    
    }
    printf("\n");
}

// Function for counting living neighbors/cells around index (i,j)
// 1 for living , 0 for dead
int count_live_neighbors(int **curr, int N, int i, int j){
    int live = 0;
    // counting the living neighbours (8 cells around)
    for (int di = -1; di <= 1; di++) {
        for (int dj = -1; dj <= 1; dj++) {
            if (di == 0 && dj == 0)
                continue;           // skipping the cell itself

            // ni, nj --> (ni,nj) -->  index of neighbor cells
            int ni = i + di;
            int nj = j + dj;

            // since cells outside the grid are treated as dead
            if (ni >= 0 && ni < N && nj >= 0 && nj < N) {
                live = live + curr[ni][nj];
            }
        }
    }
    return live;
}

// Using Command line arguments to include the file(input.txt) as argument.
int main(int argc, char *argv[]){

    // argc (No of arguments) should be two: 1) .exe file   2) input.txt file
    if (argc != 2) {
        printf("File(input.txt) Not Found!\n");
        return 1;
    }

    //Opening input.txt file for scanning input!!
    FILE *fp = fopen(argv[1],"r");
    if (fp == NULL) {   // Validating if file is opening or not.
        printf("File Could not open: %s\n", argv[1]);
        return 1;
    }
    
    // Scanning grid size and no of dimensions from input.txt
    int N;      // dimension of board / Grid Size
    int G;      // Numbe rof generations
    fscanf(fp, "%d", &N); 
    fscanf(fp, "%d", &G);
    
    // Validing grid Size and no of dimensions
    if (N < 1 || G < 0) {
        printf("Error: N and G must be positive integers.");
        fclose(fp);
        return 1;
    }

    // Allocating Grid using dynnamic memory allocation
    // 1) Allocating pointer to poiner for every row
    int **current = (int **) malloc (N * sizeof(int *));
    int **Next = (int **) malloc (N * sizeof(int *));

    // Validating memory allocation for rows
    if (current == NULL || Next == NULL) {
        printf("Error: Memory Allocation Failed");
        fclose(fp);
        return 1;
    }

    // 2) Allocating N elements/Integers to every row
    for (int i = 0; i < N; i++) {
        current[i] = (int *)malloc(N * sizeof(int));
        Next[i] = (int *)malloc(N * sizeof(int));

        // Validating memory allocation for collumns
        if (current[i] == NULL || Next[i] == NULL) {
            printf("Error: Memory Allocation Failed");
            fclose(fp);
            return 1;
        }
    }

    // reading the initial input grid from the file
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            fscanf(fp, "%d", &current[i][j]);
        }
    }
    fclose(fp);   // we are done with the file
    
    
    int **temp;     // it will be used for Swapping of current and next generation pointers(dynamic array)

    // Evaluating G Generations
    for (int g = 0; g < G; g++) {
        if (g == 0) {
            DisplayGen(current, N, g);
            continue;
        }
        // Now, we will iterate through every cell to check if it lives or dies.
        for (int r = 0; r < N; r++) {
            for (int c = 0; c < N; c++) {
                // Counting neighbors of cell -> (r,c)
                int count = count_live_neighbors(current, N, r, c);

                // Applying 4 Golden Rules
                if (current[r][c] == 1) {
                    // Rule No 01: Any live cell with two or three live neighbors lives on to the next generation.
                    if (count == 2 || count == 3)   Next[r][c] = 1;

                    // Rule No 02: dies of under or over population
                    else Next[r][c] = 0;
                }
                else {
                    // Rule No 03: Any dead cell with exactly three live neighbors becomes a live cell (reproduction). 
                    if (count == 3)     Next[r][c] = 1;
                    // Rule No 04: dead remains dead if rule 03 in invalid
                    else Next[r][c] = 0;
                }
            }
        }
        
        // Displaying gth generation
        DisplayGen(Next, N, g);

        // Copying Next generation into current for upcoming generations
        temp = current;
        current = Next;
        Next = temp;
    }
    
    // Freeing Memory for preventing memory leakage.
    for (int i = 0; i < N; i++) {
        free(current[i]);
        free(Next[i]);
    }
    free(current);
    free(Next);

    return 0;
}

