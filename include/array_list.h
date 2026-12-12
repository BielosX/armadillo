#ifndef __ARRAY_LIST_H__
#define __ARRAY_LIST_H__

#include <stdint.h>
#include <stdlib.h>

struct ArrayList {
  uint64_t capacity;
  uint64_t size;
  void *items;
};

struct ArrayList *new_array_list_with_capacity(size_t item_size,
                                               uint64_t capacity);
void destroy_array_list(struct ArrayList *list);
void array_list_add(struct ArrayList *list, size_t item_size, void *item);
void *array_list_get(struct ArrayList *list, size_t item_size, uint64_t index);

#endif
