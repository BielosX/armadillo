#ifndef __LINKED_LIST_H__
#define __LINKED_LIST_H__

#include "comparator.h"
#include <stdint.h>
#include <stdlib.h>

struct LinkedListItem {
  void *item;
  struct LinkedListItem *next;
};

struct LinkedList {
  size_t item_size;
  uint64_t size;
  Comparator comparator;
  struct LinkedListItem *head;
  struct LinkedListItem *tail;
};

struct LinkedList *new_linked_list(size_t item_size);
void destroy_linked_list(struct LinkedList *list);
void linked_list_add_last(struct LinkedList *list, void *item);
void linked_list_add_first(struct LinkedList *list, void *item);
bool linked_list_contains(struct LinkedList *list, void *value);
void *linked_list_get(struct LinkedList *list, uint64_t index);
void *linked_list_remove_last(struct LinkedList *list);
void *linked_list_remove_first(struct LinkedList *list);
void linked_list_set(struct LinkedList *list, void *item, uint64_t index);

struct LinkedListIterator {
  struct LinkedList *list;
  struct LinkedListItem *current;
};

struct LinkedListIterator *new_linked_list_iterator(struct LinkedList *list);
void destroy_linked_list_iterator(struct LinkedListIterator *iterator);
bool linked_list_iterator_has_next(struct LinkedListIterator *iterator);
void *linked_list_iterator_next(struct LinkedListIterator *iterator);

#endif
