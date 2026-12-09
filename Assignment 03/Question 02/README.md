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


## IPO Chart

| Category | Details |
| :--- | :--- |
| **Input** | • `grid3d.txt`<br>• `N` on the first line<br>• `N³` float values (the 3D data) |
| **Process** | • Check `N` is a power of 2<br>• Make one big block of `N³` floats and map sheet pointers and row pointers onto it (real and imaginary parts, original and transposed volume)<br>• Stage 1: 2D FFT on every sheet<br>• Stage 2: transpose, `Transposed[z][y][x] = Original[x][y][z]`<br>• Stage 3: 1D FFT along every row of the transposed volume<br>• Find magnitude = `sqrt(real² + imag²)`<br>• Free everything |
| **Output** | • Magnitude of the frequency spectrum for the slice `z = 0` (an `N × N` table)<br>• Error message if the file is missing or `N` is not a power of 2 |


## Pseudocode
<img width="3056" height="4080" alt="Q02A" src="https://github.com/user-attachments/assets/c54d3b7a-1e3d-42f5-9521-f2e3ca57a270" />
<img width="3056" height="4080" alt="Q02B" src="https://github.com/user-attachments/assets/53b53c68-9ec9-409a-938c-4bacc99cee40" />
<img width="3056" height="4080" alt="Q02C" src="https://github.com/user-attachments/assets/4402026c-cfb7-4fec-971b-16bde6ace212" />



## How the Program Works

The program reads input from grid3D.txt file and valides N. `allocVolume` makes one block of N³ floats, an array of N sheet pointers, and N row pointers per sheet where `sheets[z][y] = &block[z*N*N + y*N]`. This is done for the real and imaginary parts, for the original volume and for the transposed one.

### The 3 Stages

- Stage 1: `fft2D` on every sheet (1D FFT on each row, then on each column copied into a temporary array).
- Stage 2: transpose with `Transposed[z][y][x] = Original[x][y][z]`.
- Stage 3: 1D FFT along every row of the transposed volume.
- Stage 4: Print the magnitude `sqrt(re^2 + im^2)` of the slice z = 0.

In the end of program it frees all the dynamically allocated memory to prevent memory leakage.


## How to Run

Run like this:  .\FFT3D.exe

## Output

If grid3D.txt is missing,it prints error and terminates the code.

<img width="1920" height="1080" alt="image" src="https://github.com/user-attachments/assets/27235109-0085-44c4-8112-108512bb394c" />

