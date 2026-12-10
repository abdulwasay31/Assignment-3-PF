#include <stdio.h>
#include <stdlib.h>
#include <math.h>
/* Property types */
#define AREA 1
#define PERIMETER 2
#define DISTANCE 3
/* Shape types */
#define DOT 0
#define LINE 1
#define TRIANGLE 2
#define SQUARE 3
#define RECTANGLE 4
struct Dot { int type; float x, y; };
struct Line { int type; float x1, y1, x2, y2; };
struct Triangle { int type; float x1, y1, x2, y2, x3, y3; };
struct Square { int type; float x, y, side; };
struct Rectangle { int type; float x, y, width, height; };
float dist(float x1, float y1, float x2, float y2)
{
 return sqrtf((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1));
}
/* propertyType: 1 = Area, 2 = Perimeter/Length, 3 = Distance from Origin */
float calculateProperty(void *shapePtr, int propertyType)
{
 int type = *(int *)shapePtr;
 switch (type)
 {
 case DOT:
 {
 struct Dot *d = (struct Dot *)shapePtr;
 if (propertyType == AREA || propertyType == PERIMETER) return 0;
 return dist(0, 0, d->x, d->y);
 }
 case LINE:
 {
 struct Line *l = (struct Line *)shapePtr;
 if (propertyType == AREA) return 0;
 if (propertyType == PERIMETER) return dist(l->x1, l->y1, l->x2, l->y2);
 /* distance of the midpoint from origin */
 return dist(0, 0, (l->x1 + l->x2) / 2, (l->y1 + l->y2) / 2);
 }
 case TRIANGLE:
 {
 struct Triangle *t = (struct Triangle *)shapePtr;
 if (propertyType == AREA)
 return fabsf(t->x1 * (t->y2 - t->y3) + t->x2 * (t->y3 - t->y1) + t->x3 * (t->y1 - t->y2)) / 2;
 if (propertyType == PERIMETER)
 return dist(t->x1, t->y1, t->x2, t->y2) + dist(t->x2, t->y2, t->x3, t->y3) + dist(t->x3, t->y3, t->x1, t-> /* distance of the centroid from origin */
 return dist(0, 0, (t->x1 + t->x2 + t->x3) / 3, (t->y1 + t->y2 + t->y3) / 3);
 }
 case SQUARE:
 {
 struct Square *s = (struct Square *)shapePtr;
 if (propertyType == AREA) return s->side * s->side;
 if (propertyType == PERIMETER) return 4 * s->side;
 /* (x, y) is the bottom-left corner; distance of the centre from origin */
 return dist(0, 0, s->x + s->side / 2, s->y + s->side / 2);
 }
 case RECTANGLE:
 {
 struct Rectangle *r = (struct Rectangle *)shapePtr;
 if (propertyType == AREA) return r->width * r->height;
 if (propertyType == PERIMETER) return 2 * (r->width + r->height);
 return dist(0, 0, r->x + r->width / 2, r->y + r->height / 2);
 }
 default:
 printf("Unknown shape type!\n");
 return -1;
 }
}
int main()
{
 void *shapes[5];
 const char *names[5] = {"Dot", "Line", "Triangle", "Square", "Rectangle"};
 int i;
 struct Dot *d = malloc(sizeof(struct Dot));
 struct Line *l = malloc(sizeof(struct Line));
 struct Triangle *t = malloc(sizeof(struct Triangle));
 struct Square *s = malloc(sizeof(struct Square));
 struct Rectangle *r = malloc(sizeof(struct Rectangle));
 if (!d || !l || !t || !s || !r)
 {
 printf("Memory allocation failed.\n");
 free(d); free(l); free(t); free(s); free(r);
 return 1;
 }
 d->type = DOT; d->x = 3; d->y = 4;
 l->type = LINE; l->x1 = 0; l->y1 = 0; l->x2 = 6; l->y2 = 8;
 t->type = TRIANGLE; t->x1 = 0; t->y1 = 0; t->x2 = 4; t->y2 = 0; t->x3 = 0; t->y3 = 3;
 s->type = SQUARE; s->x = 1; s->y = 1; s->side = 5;
 r->type = RECTANGLE; r->x = 2; r->y = 2; r->width = 6; r->height = 4;
 shapes[0] = d; shapes[1] = l; shapes[2] = t; shapes[3] = s; shapes[4] = r;
 for (i = 0; i < 5; i++)
 {
 printf("%s:\n", names[i]);
 printf(" Area : %.2f\n", calculateProperty(shapes[i], AREA));
 printf(" Perimeter / Length : %.2f\n", calculateProperty(shapes[i], PERIMETER));
 printf(" Distance from origin : %.2f\n\n", calculateProperty(shapes[i], DISTANCE));
 }
 for (i = 0; i < 5; i++)
 free(shapes[i]);
 return 0;
}
Q!
