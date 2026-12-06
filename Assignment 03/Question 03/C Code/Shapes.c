/* Assignment 03 (Question 3 - Polymorphic geometry using void* and structs)
 * Name: Abdul Wasy Khanzada
 * Roll No: 26K-0023
 * Course: Programming Fundamentals
 * Course Instructor: Sir Farooque Zaidi
 * Dated: 28/11/2026
 
 -> Every struct starts with "int type" so a void* can be checked to find
    which shape it really points to.
 -> type: Dot = 0, Line = 1, Triangle = 2, Square = 3, Rectangle = 4
*/

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// codes for the property we want
#define AREA 1
#define PERIMETER 2     // perimeter (for a line it is the length)
#define DISTANCE 3      // distance of the shape's centre from (0,0)

// the shape structs (type is always the first member)
typedef struct { int type; float x, y; } Dot;
typedef struct { int type; float x1, y1, x2, y2; } Line;
typedef struct { int type; float x1, y1, x2, y2, x3, y3; } Triangle;
typedef struct { int type; float x, y, side; } Square;          // x,y = bottom left corner
typedef struct { int type; float x, y, width, height; } Rectangle;  // x,y = bottom left corner

// generic function: works for any shape
float calculateProperty(void *shapePtr, int propertyType)
{
    // type is the first member so we can read it directly
    int type = *(int *)shapePtr;    // void* -> int* -> int

    // creating pointers to cast the void* pointer into the correct struct
    Dot *d;
    Line *l;
    Triangle *t;
    Square *s;
    Rectangle *r;

    float area = 0, perimeter = 0;
    float cx = 0, cy = 0;           // centre point of the shape

    switch (type) {
    case 0:     // dot has no area and no perimeter
        d = (Dot *)shapePtr;    // casting void* pointer to Dot* pointer
        cx = d -> x;            // accessing x from the Dot struct
        cy = d -> y;            // accessing y from the Dot struct
        break;

    case 1:     // line: area 0, perimeter = length, centre = midpoint
        l = (Line *)shapePtr;    // casting void* pointer to Line* pointer
        perimeter = sqrtf((l->x2 - l->x1) * (l->x2 - l->x1) +
                          (l->y2 - l->y1) * (l->y2 - l->y1));   // sqrt (x^2 + y^2) = length

        // midpoint formula: (x1+x2)/2, (y1+y2)/2
        cx = (l->x1 + l->x2) / 2;    // accessing x coordinates from the Line struct
        cy = (l->y1 + l->y2) / 2;    // accessing y coordinates from the Line struct
        break;

    case 2:     // triangle: area by the coordinate formula, centre = centroid
        t = (Triangle *)shapePtr;   // casting void* pointer to Triangle* pointer
        // fabsf -> Absolute Value
        // area = |(x1(y2-y3) + x2(y3-y1) + x3(y1-y2)) / 2| -> Coordinate Formula for Area of Triangle
        area = fabsf(t->x1 * (t->y2 - t->y3) + t->x2 * (t->y3 - t->y1) + t->x3 * (t->y1 - t->y2)) / 2;

        // perimeter = sum of lengths of all three sides
        perimeter = sqrtf((t->x2 - t->x1) * (t->x2 - t->x1) + (t->y2 - t->y1) * (t->y2 - t->y1))
                  + sqrtf((t->x3 - t->x2) * (t->x3 - t->x2) + (t->y3 - t->y2) * (t->y3 - t->y2))
                  + sqrtf((t->x1 - t->x3) * (t->x1 - t->x3) + (t->y1 - t->y3) * (t->y1 - t->y3));

        // centroid formula: (x1+x2+x3)/3, (y1+y2+y3)/3
        cx = (t->x1 + t->x2 + t->x3) / 3;
        cy = (t->y1 + t->y2 + t->y3) / 3;
        break;

    case 3:     // square
        s = (Square *)shapePtr;
        area = s->side * s->side;
        perimeter = 4 * s->side;
        cx = s->x + s->side / 2;
        cy = s->y + s->side / 2;
        break;

    case 4:     // rectangle
        r = (Rectangle *)shapePtr;
        area = r->width * r->height;
        perimeter = 2 * (r->width + r->height);
        cx = r->x + r->width / 2;
        cy = r->y + r->height / 2;
        break;

    default:
        printf("Unknown shape type %d\n", type);
        return 0;
    }

    // now return what was asked
    if (propertyType == AREA)
        return area;
    if (propertyType == PERIMETER)
        return perimeter;
    if (propertyType == DISTANCE)
        return sqrtf(cx * cx + cy * cy);

    printf("Unknown property type %d\n", propertyType);
    return 0;
}

int main()
{
    void *shapes[5];                // array of void pointers
    char names[5][12] = {"Dot", "Line", "Triangle", "Square", "Rectangle"};
    int i;

    // making one of each shape using malloc
    Dot *d = (Dot *)malloc(sizeof(Dot));
    Line *l = (Line *)malloc(sizeof(Line));
    Triangle *t = (Triangle *)malloc(sizeof(Triangle));
    Square *s = (Square *)malloc(sizeof(Square));
    Rectangle *r = (Rectangle *)malloc(sizeof(Rectangle));

    // filling the values. Values can also be taken from user input,
    // but for simplicity we are hardcoding them here.
    d->type = 0;    d->x = 3;   d->y = 4;
    l->type = 1;    l->x1 = 0;  l->y1 = 0;  l->x2 = 3;      l->y2 = 4;
    t->type = 2;    t->x1 = 0;  t->y1 = 0;  t->x2 = 4;      t->y2 = 0;
    t->x3 = 0;      t->y3 = 3;
    s->type = 3;    s->x = 1;   s->y = 1;   s->side = 2;
    r->type = 4;    r->x = 2;   r->y = 3;   r->width = 4;   r->height = 5;

    // storing all of them in the void* array
    shapes[0] = d;
    shapes[1] = l;
    shapes[2] = t;
    shapes[3] = s;
    shapes[4] = r;

    // same function call for every shape (polymorphism)
    printf("%-10s %10s %12s %20s\n", "Shape", "Area", "Perimeter", "Distance from (0,0)");
    for (i = 0; i < 5; i++)
    {
        printf("%-10s %10.2f %12.2f %20.2f\n",
               names[*(int *)shapes[i]],
               calculateProperty(shapes[i], AREA),
               calculateProperty(shapes[i], PERIMETER),
               calculateProperty(shapes[i], DISTANCE));
    }

    // free all the memory
    for (i = 0; i < 5; i++)
    {
        free(shapes[i]);
    }

    return 0;
}
