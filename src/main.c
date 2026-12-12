#include "array_list.h"
#include <stdio.h>

int main() {
  struct ArrayList *list = new_array_list_with_capacity(sizeof(int), 8);
  int value = 5;
  array_list_add(list, sizeof(int), &value);
  value = 7;
  array_list_add(list, sizeof(int), &value);
  value = 9;
  array_list_add(list, sizeof(int), &value);
  for (int x = 0; x < list->size; x++) {
    printf("%d\n", *((int *)array_list_get(list, sizeof(int), x)));
  }
  destroy_array_list(list);
  return 0;
}
