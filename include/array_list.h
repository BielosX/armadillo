#ifndef __ARRAY_LIST_H__
#define __ARRAY_LIST_H__

#include "comparator.h"
#include <stdint.h>
#include <stdlib.h>

struct ArrayList {
  uint64_t capacity;
  uint64_t size;
  size_t item_size;
  void *items;
  Comparator comparator;
};

struct ArrayList *new_array_list_with_capacity(size_t item_size,
                                               uint64_t capacity);
void destroy_array_list(struct ArrayList *list);
void array_list_add(struct ArrayList *list, void *item);
void *array_list_get(struct ArrayList *list, uint64_t index);
void array_list_set(struct ArrayList *list, void *item, uint64_t index);
bool array_list_contains(struct ArrayList *list, void *value);

struct ArrayListIterator {
  struct ArrayList *list;
  uint64_t index;
};

struct ArrayListIterator *new_array_list_iterator(struct ArrayList *list);
void destroy_array_list_iterator(struct ArrayListIterator *iterator);
bool array_list_iterator_has_next(struct ArrayListIterator *iterator);
void *array_list_iterator_next(struct ArrayListIterator *iterator);

#endif
