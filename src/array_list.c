#include "array_list.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static inline void *get_item_address(struct ArrayList *list, size_t item_size,
                                     uint64_t index) {
  return (void *)((uint8_t *)list->items + index * item_size);
}

struct ArrayList *new_array_list_with_capacity(size_t item_size,
                                               uint64_t capacity) {
  if (capacity <= 0) {
    return NULL;
  }
  struct ArrayList *list = (struct ArrayList *)malloc(sizeof(struct ArrayList));
  if (list == NULL) {
    return NULL;
  }
  list->size = 0;
  list->capacity = capacity;
  list->items = malloc((size_t)capacity * item_size);
  if (list->items == NULL) {
    free(list);
    return NULL;
  }
  return list;
}

void destroy_array_list(struct ArrayList *list) {
  free(list->items);
  free(list);
}

void array_list_add(struct ArrayList *list, size_t item_size, void *item) {
  if (list->size == list->capacity) {
    uint64_t new_capacity = list->capacity << 1;
    size_t new_size = item_size * (size_t)new_capacity;
    void *new_items = malloc(new_size);
    memcpy(new_items, list->items, new_size);
    free(list->items);
    list->items = new_items;
    list->capacity = new_capacity;
  }
  memcpy(get_item_address(list, item_size, list->size), item, item_size);
  list->size++;
}

void *array_list_get(struct ArrayList *list, size_t item_size, uint64_t index) {
  if (index >= list->size) {
    return NULL;
  }
  return get_item_address(list, item_size, index);
}
