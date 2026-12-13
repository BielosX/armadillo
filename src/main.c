#include "array_list.h"
#include "linked_list.h"
#include <stdio.h>

bool compare_int(void *left, void *right) {
  int *l = (int *)left;
  int *r = (int *)right;
  return *l == *r;
}

int main() {
  struct ArrayList *array_list = new_array_list_with_capacity(sizeof(int), 8);
  array_list->comparator = compare_int;
  array_list_add(array_list, &(int){5});
  array_list_add(array_list, &(int){7});
  array_list_add(array_list, &(int){9});
  struct ArrayListIterator *array_list_iterator =
      new_array_list_iterator(array_list);
  while (array_list_iterator_has_next(array_list_iterator)) {
    int *next = (int *)array_list_iterator_next(array_list_iterator);
    printf("%d\n", *next);
  }
  bool contains = array_list_contains(array_list, &(int){7});
  printf("Contains 7: %d\n", contains);
  contains = array_list_contains(array_list, &(int){30});
  printf("Contains 30: %d\n", contains);
  destroy_array_list_iterator(array_list_iterator);
  destroy_array_list(array_list);

  struct LinkedList *linked_list = new_linked_list(sizeof(int));
  linked_list->comparator = compare_int;
  linked_list_add_last(linked_list, &(int){11});
  linked_list_add_last(linked_list, &(int){12});
  linked_list_add_last(linked_list, &(int){13});
  printf("linked list size: %llu\n", linked_list->size);
  printf("head: %d\n", *(int *)linked_list->head->item);
  printf("tail: %d\n", *(int *)linked_list->tail->item);
  printf("Value at index 0: %d\n", *(int *)linked_list_get(linked_list, 0));
  printf("Value at index 1: %d\n", *(int *)linked_list_get(linked_list, 1));
  printf("Value at index 2: %d\n", *(int *)linked_list_get(linked_list, 2));
  struct LinkedListIterator *linked_list_iterator =
      new_linked_list_iterator(linked_list);
  while (linked_list_iterator_has_next(linked_list_iterator)) {
    int *next = (int *)linked_list_iterator_next(linked_list_iterator);
    printf("%d\n", *next);
  }
  contains = linked_list_contains(linked_list, &(int){13});
  printf("Contains 13: %d\n", contains);
  contains = linked_list_contains(linked_list, &(int){57});
  printf("Contains 57: %d\n", contains);
  destroy_linked_list_iterator(linked_list_iterator);
  destroy_linked_list(linked_list);
  return 0;
}
