# Question 1: Conway’s Game of Life

| Field | Information |
| :--- | :--- |
| **NAME** | **ABDUL WASY KHANZADA** |
| **ROLL NO** | **26K - 0023** |
| **PROGRAM** | **BS-AI** |
| **SECTION** | **1A** |
| **Program** | **Conway’s Game of Life** |
| **Pictures** | **C Code Output** |


## Problem

This Program stimulate Conway's Game of life. It Uses dynamic 2D arrays (int **), command line argument and file handling. Input is taken from a file(input.txt) using command line argument.

## Files

- `ConwaysGameOfLife.c`: the program
- `input.txt`: the input file
- Input format: line 1 is N, line 2 is G, then N lines of N numbers (0 or 1)


## IPO Chart

| Category | Details |
| :--- | :--- |
| **Input** | • File name from the command line (`argv[1]`)<br>• `N` (grid size)<br>• `G` (number of generations)<br>• `N × N` starting grid of `0` and `1` |
| **Process** | • Check that exactly one argument was given (`argc == 2`)<br>• Open the file<br>• Make `curr_grid` and `next_grid` with `malloc` (`int **`)<br>• For each generation: count live neighbours of every cell, apply the 4 rules into `next_grid`, then swap the grids<br>• Free all memory |
| **Output** | • Error message if the file name is missing or the file cannot be opened<br>• The grid for generation `0` up to `G` (`*` live, `.` dead) |


## Pseudocode

<img width="1500" height= "auto" alt="Q01A" src="https://github.com/user-attachments/assets/8e9461ee-13d6-43d8-b0f4-7534a3614dd6" />
<img width="3056" height="4080" alt="Q01B" src="https://github.com/user-attachments/assets/fb0a0c43-f33f-4fcd-835f-de243de3c2f9" />


## How the Program Works

I have used 3 dynamically allocated arrays for storing current generation of cells, implementing rules for next generations, and swapping.
This program takes input through command line argument from a text file, copies it into current gen array, then applies 4 golden rules of game and stores outcome into Next gen array, then prints it. Then for upcoming generations, it copies next gen array into current gen array, and repeats the process of applying golden rule. It repeats this process until Gth Generation.
### The 4 Golden Rules
- Rule No 01: Any live cell with two or three live neighbors lives on to the next generation.
- Rule No 02: Any live cell with less than 2 or more three 3 neighbors dies of under or over population.
- Rule No 03: Any dead cell with exactly three live neighbors becomes a live cell (reproduction).
- Rule No 04: Dead remains dead if rule 03 in invalid.

In the end of program all the dynamically allocated memory is freed to prevent memory leakage.


## How to Run

Run like this:  .\ConwaysGameOfLife.exe input.txt

## Output

If input.txt is missing,it prints error and terminates the code.

<img width="1920" height="1080" alt="image" src="https://github.com/user-attachments/assets/8711479f-81ec-45e6-97cb-2ad91c89eb36" />
<img width="1920" height="1080" alt="image" src="https://github.com/user-attachments/assets/2191124c-69bc-43dc-b158-8cf715d322ed" />
<img width="1920" height="1080" alt="image" src="https://github.com/user-attachments/assets/9e1b50a9-9b1d-4278-b0c9-35a1757ca579" />
<img width="1920" height="319" alt="image" src="https://github.com/user-attachments/assets/6dc33cf2-7c70-4242-aa66-7374d19665c6" />
