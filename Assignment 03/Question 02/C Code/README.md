# Question 2: 3D Fast Fourier Transform

| Field | Information |
| :--- | :--- |
| **NAME** | **ABDUL WASY KHANZADA** |
| **ROLL NO** | **26K - 0023** |
| **PROGRAM** | **BS-AI** |
| **SECTION** | **1A** |
| **Program** | **3D Fast Fourier Transform** |

## Problem

Fast fourier transformer is an efficent algorithm for dfts by cooley tukey reducing time complexity to O(nlogn) from O(n^2).
This Program computees a 3D FFT of an N x N x N volume using 1D and 2D FFTs. The volume is stored in one continuous block and accessed through sheet pointers and row pointers.

## Files

- `FFT3D.c`: the program
- `grid3d.txt`: the input file

## How to Run

Run like this:  .\FFT3D.exe

## Output

If grid3D.txt is missing,it prints error and terminates the code.

<img width="1920" height="1080" alt="image" src="https://github.com/user-attachments/assets/27235109-0085-44c4-8112-108512bb394c" />

## How the Program Works

The program reads input from grid3D.txt file and valides N. `allocVolume` makes one block of N³ floats, an array of N sheet pointers, and N row pointers per sheet where `sheets[z][y] = &block[z*N*N + y*N]`. This is done for the real and imaginary parts, for the original volume and for the transposed one.

### The 3 Stages

- Stage 1: `fft2D` on every sheet (1D FFT on each row, then on each column copied into a temporary array).
- Stage 2: transpose with `Transposed[z][y][x] = Original[x][y][z]`.
- Stage 3: 1D FFT along every row of the transposed volume.
- Stage 4: Print the magnitude `sqrt(re^2 + im^2)` of the slice z = 0.

In the end of program  frees all the dynamically allocated memory to prevent memory leakage.
