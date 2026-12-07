/* Assignment 03 (Question 7 - Convex hull engine)
 * Name: Abdul Wasy Khanzada
 * Roll No: 26K-0023
 * Course: Programming Fundamentals
 * Course Instructor: Sir Farooque Zaidi
 * Dated: 04/12/2026

 * Program Description: This program reads points from points.txt,
   finds the convex hull using the monotone chain method,
   and prints every hull edge, its length, and the total perimeter.
   The Dot and Line structs and calculateProperty() are similar to those
   in Question 3 but use double precision for calculations.
*/

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Property codes
#define AREA 1
#define LENGTH 2        // length of a line (perimeter)
#define DISTANCE 3      // distance from the origin

typedef struct { int type; double x; double y; } Dot;                 // type is always 0
typedef struct { int type; double x1, y1; double x2, y2; } Line;      // type is always 1

// generic function, it checks the type tag first (like Question 3)
double calculateProperty(void *shapePtr, int propertyType) {
    int type = *(int *)shapePtr;        // void* -> int* -> int

    if (type == 0) {
        // Safe to cast back to Dot* now that we verified type == 0
        Dot *d = (Dot *)shapePtr;
        if (propertyType == DISTANCE)
            // Distance from origin: sqrt(x^2 + y^2)
            return sqrt(d->x * d->x + d->y * d->y);
        return 0;       // A single 0D point has no area or length
    }
    else if (type == 1) {
        Line *l = (Line *)shapePtr;     // void* -> Line* (*l)
        if (propertyType == LENGTH)
            // Euclidean distance formula: sqrt((x2 - x1)^2 + (y2 - y1)^2)
            return sqrt((l->x2 - l->x1) * (l->x2 - l->x1) + (l->y2 - l->y1) * (l->y2 - l->y1));
        if (propertyType == DISTANCE)   // Distance from origin (0,0) to the line's midpoint
            return sqrt(((l->x1 + l->x2) / 2) * ((l->x1 + l->x2) / 2) + ((l->y1 + l->y2) / 2) * ((l->y1 + l->y2) / 2));
        return 0;                       // A 1D line segment has no 2D area
    }

    printf("Unknown shape type %d\n", type);
    return 0;
}

// 2D Cross Product of vectors AB = (b - a) and AC = (c - a).
// Determines the turn direction when walking from a -> b -> c:
//   > 0 : Counterclockwise (left) turn  -> keeps the hull convex
//   < 0 : Clockwise (right) turn        -> creates a dent (must pop 'b')
//   = 0 : Collinear (straight line)     -> 'b' is redundant (must pop 'b')
double cross(Dot a, Dot b, Dot c) {
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}

// Computes the convex hull using Andrew's Monotone Chain algorithm.
// Parameters:
//   points        - input array of Dots (read-only)
//   n             - total number of input points
//   hullEdgeCount - output parameter set to the number of edges in the returned array
// Returns:
//   A dynamically allocated array of Line structs representing the hull boundary,
//   or NULL if fewer than 3 non-collinear points exist.
Line *computeConvexHull(const Dot *points, int n, int *hullEdgeCount) {
    int i, j;
    

    *hullEdgeCount = 0;

    // 1. Copy input points into a temporary array so the original array remains intact
    Dot *sorted;            // Working copy of points to sort without mutating caller's data
    sorted = (Dot *)malloc(n * sizeof(Dot));
    for (i = 0; i < n; i++)     sorted[i] = points[i];

    // 2. Sorting primarily by x ascending and if x coordinates match, do y ascending.
    Dot tmp;                // Used for swapping in sorting
    for (i = 1; i < n; i++) {
        tmp = sorted[i];
        j = i - 1;
        while (j >= 0 && (sorted[j].x > tmp.x || (sorted[j].x == tmp.x && sorted[j].y > tmp.y))) {
            sorted[j + 1] = sorted[j];
            j--;
        }
        sorted[j + 1] = tmp;
    }

    // 3. Now Since points are sorted. identical points are adjecent. so we'll keep only
    //    unique points. 'uc' => unique count.
    int uc = 1;
    for (i = 1; i < n; i++) {
        if (sorted[i].x != sorted[uc - 1].x || sorted[i].y != sorted[uc - 1].y) {
            sorted[uc] = sorted[i];
            uc++;
        }
    }

    // validating minimum 3 distinct points required for a enclosed 2D polygon
    if (uc < 3) {
        free(sorted);
        return NULL;
    }

    // Allocating index memory: (2 * uc) -> worst case holds all uc points for lower + uc points for upper
    int *hull;              // Stack storing indices (into 'sorted') of current hull vertices
    hull = (int *)malloc(2 * uc * sizeof(int));
    int k = 0;  // 'k' tracks the current number of vertices on the hull stack

    // 4. Building the Lower Hull (scanning left-to-right from index 0 to uc - 1)
    for (i = 0; i < uc; i++) {
        // While the stack has at least 2 points and adding sorted[i] makes a right turn
        // or straight line (cross <= 0), pop the previous vertex (hull[k - 1]).
        while (k >= 2 && cross(sorted[hull[k - 2]], sorted[hull[k - 1]], sorted[i]) <= 0)
            k--;
        hull[k] = i;    // Push current point's index onto the hull stack
        k++;
    }

    // 5. Building the Upper Hull (scanning right-to-left from index uc - 2 down to 0)
    //    We start at uc - 2 because sorted[uc - 1] (rightmost point) is already at the top of the stack.
    //    't' sets a floor so we don't pop vertices belonging to the completed lower hull.
    int t = k + 1;
    for (i = uc - 2; i >= 0; i--) {
        while (k >= t && cross(sorted[hull[k - 2]], sorted[hull[k - 1]], sorted[i]) <= 0)
            k--;
        hull[k] = i;
        k++;
    }
    k--;    // Removing the last pushed index because sorted[0] was pushed at both start and end

    // If all points lay along a single straight line, the collapsed hull has fewer than 3 vertices
    if (k < 3) {
        free(sorted);
        free(hull);
        return NULL;
    }

    // 6. Convert the ordered hull vertices into k connected Line segments
    Line *edges = (Line *)malloc(k * sizeof(Line));     // Final array of Line structs returned to caller
    for (i = 0; i < k; i++) {
        edges[i].type = 1;                              // Setting tag = 1 so calculateProperty() knows this is a Line
        edges[i].x1 = sorted[hull[i]].x;                // Edge start point
        edges[i].y1 = sorted[hull[i]].y;
        // (i + 1) % k wraps the final edge (i = k - 1) back to vertex 0 to close the polygon
        edges[i].x2 = sorted[hull[(i + 1) % k]].x;      // Edge end point
        edges[i].y2 = sorted[hull[(i + 1) % k]].y;
    }

    *hullEdgeCount = k;     // Pass the total edge count back to main()
    free(sorted);           // Clean up internal temporary arrays before returning
    free(hull);
    return edges;
}

int main() {
    int i;

    // 1. Open the input file containing point count and coordinates
    FILE *fp = fopen("points.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open points.txt\n");
        return 1;
    }

    // Reading the total number of points from the first line
    int n;
    fscanf(fp, "%d", &n);
    if (n < 3) {
        printf("Error: need at least 3 points.\n");
        fclose(fp);
        return 1;
    }

    // 2. Dynamically allocate the Dot array and parse each "x,y" coordinate pair
    Dot *points = (Dot *)malloc(n * sizeof(Dot));
    for (i = 0; i < n; i++) {
        points[i].type = 0;                                     // Setting tag = 0 so calculateProperty() knows this is a Point
        fscanf(fp, "%lf,%lf", &points[i].x, &points[i].y);      // '%lf' reads double values separated by a comma
    }
    fclose(fp);

    // 3. Running the monotone chain algorithm to get the array of hull Line edges
    int edgeCount;
    Line *edges = computeConvexHull(points, n, &edgeCount);

    // Checking degenerate input where all points are collinear
    if (edges == NULL) {
        printf("No convex hull: the points are on one straight line.\n");
        free(points);
        return 0;
    }

    double length, perimeter = 0;
    // 4. Printing each edge and accumulating total perimeter using the generic calculateProperty()
    printf("<--- Convex Hull Edges {*_^} --->\n", edgeCount);
    printf("Total Edges: %d\n", edgeCount);
    for (i = 0; i < edgeCount; i++) {
        length = calculateProperty(&edges[i], LENGTH);      // Passes &edges[i] as void* with property code LENGTH
        perimeter = perimeter + length;
        printf("Edge %d: (%.4f, %.4f) -> (%.4f, %.4f)  [length = %.4f]\n",
               i + 1, edges[i].x1, edges[i].y1, edges[i].x2, edges[i].y2, length);
    }
    printf("Total perimeter = %.4f\n", perimeter);

    // 5. Releasing all heap-allocated memory before the program exits
    free(points);
    free(edges);
    return 0;
}
