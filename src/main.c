#include "array_list.h"
#include <stdio.h>

int main() {
  struct ArrayList *list = new_array_list_with_capacity(sizeof(int), 8);
  int value = 5;
  array_list_add(list, &value);
  value = 7;
  array_list_add(list, &value);
  value = 9;
  array_list_add(list, &value);
  struct ArrayListIterator *iterator = new_array_list_iterator(list);
  while(array_list_iterator_has_next(iterator)) {
      int *next = (int*)array_list_iterator_next(iterator);
      printf("%d\n", *next);
  }
  destroy_array_list_iterator(iterator);
  destroy_array_list(list);
  return 0;
}
