# Question 3: Polymorphic geometry engine

| Field | Information |
| :--- | :--- |
| **NAME** | **ABDUL WASY KHANZADA** |
| **ROLL NO** | **26K - 0023** |
| **PROGRAM** | **BS-AI** |
| **SECTION** | **1A** |
| **Program** | **Polymorphic geometry engine** |
| **Pictures** | **C Code Output** |


## Problem

This Program Simulates polymorphism with structs that all start with `int type`. One generic function, `float calculateProperty(void *shapePtr, int propertyType)`, returns the area, perimeter/length or distance from the origin for Dot (0), Line (1), Triangle (2), Square (3) and Rectangle (4).

## Files

- `Shapes.c`: the program


## IPO Chart

| Category | Details |
| :--- | :--- |
| **Input** | • Shape data: type tag and coordinates (Dot, Line, Triangle, Square, Rectangle)<br>• The property wanted: AREA, PERIMETER or DISTANCE |
| **Process** | • Make each shape with `malloc` and set its `type` first<br>• Store the pointers in a `void *` array<br>• In `calculateProperty`: read the type from the first member, cast the pointer, switch on the type<br>• Work out area, perimeter and centre point<br>• Return the property that was asked for<br>• Free all shapes |
| **Output** | • A table with area, perimeter/length and distance from (0,0) for each shape<br>• "Unknown type" message for a bad tag |



## Pseudocode


<img width="3056" height="4080" alt="Q03A" src="https://github.com/user-attachments/assets/a37c4c96-775d-4feb-804b-3b473e6c3c9b" />
<img width="3056" height="4080" alt="Q03B" src="https://github.com/user-attachments/assets/e1995e2e-cee6-4fed-b281-0dab201b35cc" />



## How the program works

1. Each struct has `int type` as its first member, so `*(int *)shapePtr` reads the type of any shape.
2. `calculateProperty` switches on the type, casts the `void *` to the right struct pointer, and works out the area, perimeter and centre point.
3. It then returns the one that `propertyType` asks for (`AREA`, `PERIMETER` or `DISTANCE`).
4. `main` creates one shape of each kind with `malloc`, keeps the pointers in a `void *` array, prints all properties in one loop.

In the end of program all the dynamically allocated memory is freed to prevent memory leakage.


## Output

This program has no keyboard input. The shape values are set in `main()`.
<img width="1920" height="1080" alt="image" src="https://github.com/user-attachments/assets/ddbd8596-5508-47ef-9b81-9d5461c4726a" />


