#include <stdio.h>

#define SIZE 5

void swap(int *a, int *b) {
  int c = *a;
  *a = *b;
  *b = c;
}
void insertion_sort(int l[], int length) {
  for (int i = 1; i < length; i++) {
    int j = i;
    while ((j > 0) && (l[j] < l[j - 1])) {
      swap(&l[j], &l[j - 1]);
      j -= 1;
    }
  }
}

void pretty_print(int l[], int length) {
  printf("{");
  for (int i = 0; i < length; i++) {
    printf("%d,", l[i]);
  }

  printf("}");
}
int main() {
  int arr[SIZE] = {4, 3, 5, 9, 6};

  insertion_sort(arr, SIZE);
  pretty_print(arr, SIZE);
}
