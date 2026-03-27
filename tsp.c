// some solutuions/heuristics for the travelling salesman problem
// (https://en.wikipedia.org/wiki/Travelling_salesman_problem) this is part of
// solving chapter one quesitons from `algorithm design manual` question 1:30.
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct {
  double x;
  double y;
} Point;

typedef struct {
  Point x;
  int index;
  double dist;
} IndexedPoint;

void pop(Point arr[], int *size, int index) {
  for (int i = index; i < *size - 1; i++)
    arr[i] = arr[i + 1];
  (*size)--;
}
void prntray(Point points[], int size) {
  for (int i = 0; i < size; i++) {
    printf("(%.02lf,%.02lf)", points[i].x, points[i].y);
  }
  printf("\n");
}

double distance(Point a, Point b) {
  return sqrt(pow((a.x - b.x), 2) + pow((a.y - b.y), 2));
}

IndexedPoint next_point(Point points[], int size, Point initial) {
  Point visited[] = {};
  double lowest_distance = INFINITY;
  IndexedPoint next;
  for (int i = 0; i < size; i++) {
    double dist = distance(initial, points[i]);
    if (dist < lowest_distance) {
      lowest_distance = dist;
      IndexedPoint p = {points[i], i, dist};
      next = p;
    }
  }
  return next;
}

Point *solve(Point points[], int size) {
  int index = 0;
  Point path[size];
  path[index++] = points[0];
  IndexedPoint last = {points[0], 0};
  int orginial_size = size;
  double total_dist = 0;
  pop(points, &size, 0);
  while (index != orginial_size) {
    last = next_point(points, size, last.x);
    pop(points, &size, last.index);
    path[index++] = last.x;
    total_dist += last.dist;
  }
  prntray(path, orginial_size);
  printf("\ntotal distance: %lf\n", total_dist);
  Point *ptr = (Point *)malloc(size * sizeof(Point));
  memcpy(ptr, path, orginial_size * sizeof(Point));
  return ptr;
}

int main() {
  Point Points[6] = {{0, 0}, {2, 0}, {4, 0}, {1, 2}, {3, 2}, {5, 2}};
  solve(Points, 6);
}
