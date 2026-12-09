# Question 6: First N taxicab numbers

| Field | Information |
| :--- | :--- |
| **NAME** | **ABDUL WASY KHANZADA** |
| **ROLL NO** | **26K - 0023** |
| **PROGRAM** | **BS-AI** |
| **SECTION** | **1A** |
| **Program** | **First N taxicab numbers** |
| **Pictures** | **C Code Output** |


## Problem

Read N from the command line and print the first N numbers that can be written as a sum of two positive cubes in at least two different ways, with no fixed upper limit.

## Files

- `TaxiCabProblem.c`: the program


## IPO Chart

| Category | Details |
| :--- | :--- |
| **Input** | • `N` from the command line (`argv[1]`) |
| **Process** | • Check `argc == 2` and `N >= 1`<br>• Start with an area of search `m = 20`<br>• Make all sums `a³ + b³` for `1 <= a <= b <= m` (`unsigned long long`)<br>• Sort the sums<br>• Count groups of equal sums that are `<= m³` (these are taxicab numbers)<br>• If fewer than `N` are found, double `m` and repeat<br>• Print the first `N` groups, free memory |
| **Output** | • `N` lines like `1. 1729 = 1^3 + 12^3 = 9^3 + 10^3`<br>• Usage or error message for a bad argument |


## Pseudocode

<img width="3056" height="4080" alt="Q06A" src="https://github.com/user-attachments/assets/76d2a529-0235-41a6-bfa0-82ba70de6ec9" />
<img width="3056" height="4080" alt="Q06B" src="https://github.com/user-attachments/assets/5ebf2cba-2c8d-415e-98b9-c105476a15b2" />


## How the program works

1. Check `argc == 2` and that `N >= 1`.
2. Start with an area of search `m = 20`, where `a` and `b` go from 1 to `m`.
3. Build every sum `a^3 + b^3` with `a <= b` in a `malloc`’d array of structs (`unsigned long long` sums) and sort it with `qsort`.
4. Equal sums sit next to each other. A run of two or more equal sums is a taxicab number.
5. Only sums up to `m^3` are counted, because a larger sum could have another way that uses a number above `m`.
6. If fewer than N numbers were found, free the array, double `m` and repeat.
7. Print the first N runs with all their cube pairs, then free the memory.


## Output

**Run 1:** `./TaxiCabProblem.exe 5`

<img width="1920" height="1080" alt="image" src="https://github.com/user-attachments/assets/4657b37f-4947-45a0-bac0-0c9b27fc0721" />


**Run 2:** `./TaxiCabProblem.exe 10`

<img width="1920" height="1080" alt="image" src="https://github.com/user-attachments/assets/70638821-3df9-4222-923e-a318cf34376f" />


**Invalid input:** `./TaxiCabProblem.exe 0`

```
Error: N must be a whole number >= 1.
```
