/* Assignment (2 - 3D FFT using pointer mapping)
 * Name: Abdul Wasy Khanzada
 * Roll No: 26K-0023
 * Course: Programming Fundamentals
 * Course Instructor: Sir Farooque Zaidi
 * Dated: 05/12/2026
 * Program: Fast fourier transformer an efficent algorithm for dfts by cooley tukey 
   reducing time complexity to O(nlogn) from O(n^2)

 * Steps: 
    1. 2D FFT on every sheet  
    2. Transpose of volume 
    3. Finish the transform along the remaining(z) axis
    4. Print the z = 0 slice
 
 * Note: this simple FFT needs N to be a power of 2 (2, 4, 8, 16 ...)
 */


#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979

// ---------- 1D FFT (in place) ---------- (*_^)
// Computes the 1D Discrete Fourier Transform of size N directly inside 'real' and 'imag'.
void fft1D(float *real, float *imag, int N)
{
    int i, j, bit, len, k;
    float tmp, ur, ui, vr, vi;
    double angle, wr, wi;

    // Step 1: Bit-reversal permutation
    // Reordering input elements so butterfly pairs sit next to each other for bottom-up merging.
    j = 0;
    for (i = 1; i < N; i++)
    {
        // Find the next bit-reversed index 'j' by adding 1 from the most significant bit downwards
        bit = N >> 1;
        while (j & bit)
        {
            j = j ^ bit;    // Flip 1 bits to 0 (carry propagation)
            bit = bit >> 1; // Move to the next bit to the right
        }
        j = j ^ bit;        // Set the first 0 bit encountered to 1

        // Swap elements only when i < j so each pair is swapped once (not swapped back)
        if (i < j)
        {
            tmp = real[i]; real[i] = real[j]; real[j] = tmp;
            tmp = imag[i]; imag[i] = imag[j]; imag[j] = tmp;
        }
    }

    // Step 2: Iterative Butterfly Merging
    // Combines smaller sub-DFTs of size 'len/2' into larger DFTs of size 'len' (2, 4, 8 ... N)
    for (len = 2; len <= N; len = len * 2)
    {
        // Base rotation angle for the current sub-transform length
        angle = -2.0 * PI / len;

        // Loop over every sub-block of size 'len' in the array
        for (i = 0; i < N; i = i + len)
        {
            // Perform 'len / 2' butterfly operations within the current sub-block
            for (k = 0; k < len / 2; k++)
            {
                // Compute twiddle factor W_len^k = cos(angle*k) + i*sin(angle*k)
                wr = cos(angle * k);    // Twiddle factor (real part)
                wi = sin(angle * k);    // Twiddle factor (imaginary part)

                // 'u' is the even-indexed term from the first half of the sub-block
                ur = real[i + k];
                ui = imag[i + k];

                // 'v' is the odd-indexed term from the second half multiplied by the twiddle factor:
                // (a + bi) * (wr + wi*i) = (a*wr - b*wi) + (a*wi + b*wr)*i
                vr = real[i + k + len / 2] * wr - imag[i + k + len / 2] * wi;
                vi = real[i + k + len / 2] * wi + imag[i + k + len / 2] * wr;

                // Butterfly combination: top gets (u + v), bottom gets (u - v)
                real[i + k] = ur + vr;
                imag[i + k] = ui + vi;
                real[i + k + len / 2] = ur - vr;
                imag[i + k + len / 2] = ui - vi;
            }
        }
    }
}

// ---------- 2D FFT on one N x N sheet ----------
// Applies row-column decomposition: 1D FFT across all rows, then 1D FFT down all columns.
void fft2D(float **real_sheet, float **imag_sheet, int N)
{
    int i, j;

    // Temporary contiguous 1D buffers needed because columns are not stored contiguously in memory
    float *colReal = (float *)malloc(N * sizeof(float));
    float *colImag = (float *)malloc(N * sizeof(float));

    // 1. FFT along all rows (each row is already contiguous in memory, so we pass it directly)
    for (i = 0; i < N; i++)
    {
        fft1D(real_sheet[i], imag_sheet[i], N);
    }

    // 2. FFT along all columns: copy columns into temp buffer, transform, and copy results back
    for (j = 0; j < N; j++)
    {
        // Extract column 'j' across all rows 'i'
        for (i = 0; i < N; i++)
        {
            colReal[i] = real_sheet[i][j];
            colImag[i] = imag_sheet[i][j];
        }

        // Run 1D FFT on the extracted column
        fft1D(colReal, colImag, N);

        // Write the transformed column values back into the 2D sheet
        for (i = 0; i < N; i++)
        {
            real_sheet[i][j] = colReal[i];
            imag_sheet[i][j] = colImag[i];
        }
    }

    // Free temporary column buffers to prevent memory leaks
    free(colReal);
    free(colImag);
}

// ---------- Allocate a 3D volume using pointer mapping ----------
// Allocates one contiguous 1D block of N*N*N floats for cache efficiency, then builds a
// 3D pointer hierarchy (sheets -> rows -> elements) so it can be indexed like arr[z][y][x].
float ***allocVolume(int N, float **blockOut)
{
    int z, y;
    // Allocate the raw 3D data as a single flat zero-initialized array
    float *block = (float *)calloc(N * N * N, sizeof(float));

    // Allocate the top-level array of 'N' 2D sheet pointers (z-axis)
    float ***sheets = (float ***)malloc(N * sizeof(float **));

    for (z = 0; z < N; z++)
    {
        // Allocate an array of 'N' row pointers (y-axis) for sheet 'z'
        sheets[z] = (float **)malloc(N * sizeof(float *));
        for (y = 0; y < N; y++)
        {
            // Map row 'y' of sheet 'z' to its exact starting offset inside the flat 1D block
            sheets[z][y] = &block[z * N * N + y * N];
        }
    }

    *blockOut = block;      // Return the flat block's base address via pointer so main() can free it
    return sheets;
}

// ---------- Free the 3D pointer hierarchy and underlying data block ----------
void freeVolume(float ***sheets, float *block, int N)
{
    int z;
    // Free each sheet's row-pointer array first
    for (z = 0; z < N; z++)
    {
        free(sheets[z]);
    }
    free(sheets);   // Free the top-level sheet-pointer array
    free(block);    // Free the single contiguous block of float data
}

int main() {
    int x, y, z;

    // Reading input(grid3d.txt) file
    FILE *fp = fopen("grid3d.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open grid3d.txt\n");
        return 1;
    }
    int N;
    fscanf(fp, "%d", &N);   // First integer in the file is the cube dimension N

    // Validate that N is a power of 2 using bitwise trick: powers of 2 have only one '1' bit
    if (N < 2 || (N & (N - 1)) != 0)
    {
        printf("Error: N must be a power of 2.\n");
        fclose(fp);
        return 1;
    }

    float *realBlock, *imagBlock;           // Underlying flat memory blocks for original volume
    float *tRealBlock, *tImagBlock;         // Underlying flat memory blocks for transposed volume                  

    // Allocate 3D volumes for real and imaginary parts (both original and transposed)
    // 3D pointer-mapped views of the original volume
    float ***real = allocVolume(N, &realBlock);
    float ***imag = allocVolume(N, &imagBlock);     // Initialized to 0.0 via calloc since input is real-valued

    // 3D pointer-mapped views of the transposed volume
    float ***tReal = allocVolume(N, &tRealBlock);
    float ***tImag = allocVolume(N, &tImagBlock);

    // Scanning the real volume from grid3d.txt (ordered by sheet z, row y, column x)
    for (z = 0; z < N; z++) {
        for (y = 0; y < N; y++) {
            for (x = 0; x < N; x++)     fscanf(fp, "%f", &real[z][y][x]);
        }
    }
    fclose(fp);     // We are done with the file

    // ---------- Stage 1: 2D FFT on every xy-sheet ----------
    // Transforms along both the x-axis (rows) and y-axis (columns) for each slice z
    for (z = 0; z < N; z++)     fft2D(real[z], imag[z], N);

    // ---------- Stage 2: 3D Transpose (swap x and z axes) ----------
    // Maps Transposed[z][y][x] = Original[x][y][z] so the untransformed z-axis moves
    // into the contiguous x-axis (row) position for fast 1D FFT processing.
    for (z = 0; z < N; z++) {
        for (y = 0; y < N; y++) {
            for (x = 0; x < N; x++) {
                tReal[z][y][x] = real[x][y][z];
                tImag[z][y][x] = imag[x][y][z];
            }
        }
    }

    // ---------- Stage 3: 1D FFT along the remaining axis ----------
    // After transposing, each row in tReal[z][y] holds values along the original z-axis.
    // Applying 1D FFT to every row completes the full 3D Fourier Transform.
    for (z = 0; z < N; z++) {
        for (y = 0; y < N; y++) fft1D(tReal[z][y], tImag[z][y], N);
    }

    // ---------- Print output (*_^) ----------
    // Calculate and print the magnitude sqrt(Re^2 + Im^2) for the z = 0 frequency slice
    float magnitude;
    printf("Magnitude of the frequency spectrum, slice z = 0:\n");
    for (y = 0; y < N; y++) {
        for (x = 0; x < N; x++) {
            magnitude = sqrt(tReal[0][y][x] * tReal[0][y][x] + tImag[0][y][x] * tImag[0][y][x]);
            printf("%-9.4f ", magnitude);
        }
        printf("\n");
    }

    // Releasing all dynamically allocated pointer tables and contiguous memory blocks
    freeVolume(real, realBlock, N);
    freeVolume(imag, imagBlock, N);
    freeVolume(tReal, tRealBlock, N);
    freeVolume(tImag, tImagBlock, N);

    return 0;
}
