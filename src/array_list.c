#include "array_list.h"
#include "comparator.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static inline void *get_item_address(struct ArrayList *list, uint64_t index) {
  return (void *)((uint8_t *)list->items + index * list->item_size);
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
  list->comparator = same_address_comparator;
  list->item_size = item_size;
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

void array_list_add(struct ArrayList *list, void *item) {
  if (list->size == list->capacity) {
    uint64_t new_capacity = list->capacity << 1;
    size_t new_size = list->item_size * (size_t)new_capacity;
    void *new_items = malloc(new_size);
    memcpy(new_items, list->items, new_size);
    free(list->items);
    list->items = new_items;
    list->capacity = new_capacity;
  }
  memcpy(get_item_address(list, list->size), item, list->item_size);
  list->size++;
}

void *array_list_get(struct ArrayList *list, uint64_t index) {
  if (index >= list->size) {
    return NULL;
  }
  return get_item_address(list, index);
}

bool array_list_contains(struct ArrayList *list, void *value) {
  for (uint64_t idx = 0; idx < list->size; idx++) {
    void *item = array_list_get(list, idx);
    if (list->comparator(item, value, list)) {
      return true;
    }
  }
  return false;
}

void array_list_set(struct ArrayList *list, void *item, uint64_t index) {
  if (index < list->size) {
    void *entry = array_list_get(list, index);
    memcpy(entry, item, list->item_size);
  }
}

struct ArrayListIterator *new_array_list_iterator(struct ArrayList *list) {
  struct ArrayListIterator *iterator =
      (struct ArrayListIterator *)malloc(sizeof(struct ArrayListIterator));
  iterator->list = list;
  iterator->index = 0;
  return iterator;
}

void destroy_array_list_iterator(struct ArrayListIterator *iterator) {
  free(iterator);
}

bool array_list_iterator_has_next(struct ArrayListIterator *iterator) {
  return iterator->index < iterator->list->size;
}

void *array_list_iterator_next(struct ArrayListIterator *iterator) {
  void *ptr = array_list_get(iterator->list, iterator->index);
  iterator->index++;
  return ptr;
}
