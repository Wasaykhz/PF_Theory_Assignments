# Question 7: Convex hull engine

| Field | Information |
| :--- | :--- |
| **NAME** | **ABDUL WASY KHANZADA** |
| **ROLL NO** | **26K - 0023** |
| **PROGRAM** | **BS-AI** |
| **SECTION** | **1A** |
| **Program** | **Convex hull engine** |
| **Pictures** | **C Code Output** |


## Problem

The program reads N points from `points.txt`, finds their convex hull, and prints every hull edge with its length and the total perimeter, using type-tagged `Dot` (type 0) and `Line` (type 1) structs and `calculateProperty()`.

## Files

- `ConvexHull.c`: the program
- `points.txt`, `points1.txt`, `points2.txt`: the three input files
- 

## IPO Chart

| Category | Details |
| :--- | :--- |
| **Input** | • `points.txt`<br>• `N` (number of points, `N >= 3`)<br>• `N` lines of `x,y` coordinates |
| **Process** | • Read the points into an array of Dot (`type = 0`)<br>• `computeConvexHull`: sort a copy of the points, remove repeated points<br>• Build the lower hull (left to right) and upper hull (right to left), removing points that do not make a left turn (cross product)<br>• Make one Line (`type = 1`) for each side of the hull<br>• Get the length of each Line with `calculateProperty` and add them for the perimeter<br>• Free both arrays |
| **Output** | • Each hull edge: coordinates and length<br>• Total perimeter<br>• Message if all points are on one line, or the file is missing |


## Pseudocode

<img width="3056" height="4080" alt="Q07A" src="https://github.com/user-attachments/assets/68564351-c965-496a-ac28-5bbf94a82409" />
<img width="3056" height="4080" alt="Q07B" src="https://github.com/user-attachments/assets/01c7562e-f056-470a-a3c9-5870728a6a00" />


## How the program works

- The program read N and point coordinates (x,y) from the input file storing into array of `Dot` Struct pointer of type 0.
- `computeConvexHull` Computes the convex hull using Andrew's Monotone Chain algorithm. It sorts the point coordinates in ascending order of x and y, and removes repeated pointes leaving unique ones only.
- It Builds the Lower Hull from left to right and Upper Hull from right to left.
- It returns a new array of `Line` structs (type 1), one for each side of the hull.
- `main` calls `calculateProperty` on each Line to get its length, adds the lengths for the perimeter, prints everything and frees both arrays.


## How to compile and run

```
>> gcc ConvexHull.c -o hull -lm
>> ConvexHull.exe
```

## Test runs

The program always reads a file named `points.txt` from the current folder, so change the file name to `points.txt` first and then run.

**Run 1:** `points.txt`

<img width="1920" height="1080" alt="image" src="https://github.com/user-attachments/assets/46108928-562b-48cb-aabf-7810c6708b01" />


**Run 2:** `points1.txt`      -> Change name to `points.txt` before you run the code

<img width="1920" height="1080" alt="image" src="https://github.com/user-attachments/assets/bb93018d-a7db-456b-a52c-e6e51e699085" />


**Run 3:** `points2.txt`      -> Change name to `points.txt` before you run the code

<img width="1920" height="1080" alt="image" src="https://github.com/user-attachments/assets/f48a13cb-9e96-4d5a-a1b4-150ccc9932f8" />

If there are less than 3 points or colinear points, then there is no Hull so program prints a message and exits. It also removes the points in the middle of line.

