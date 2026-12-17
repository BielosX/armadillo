#ifndef __DOUBLY_LINKED_LIST__
#define __DOUBLY_LINKED_LIST__

#include "comparator.h"
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

struct DoublyLinkedListItem {
  struct DoublyLinkedListItem *next;
  struct DoublyLinkedListItem *prev;
  void *item;
};

struct DoublyLinkedList {
  size_t item_size;
  uint64_t size;
  Comparator comparator;
  struct DoublyLinkedListItem *head;
  struct DoublyLinkedListItem *tail;
};

struct DoublyLinkedList *new_doubly_linked_list(size_t item_size);
void destroy_doubly_linked_list(struct DoublyLinkedList *list);
void doubly_linked_list_add_last(struct DoublyLinkedList *list, void *value);
struct DoublyLinkedList *doubly_linked_list_of(size_t item_size, uint64_t count,
                                               ...);
void *doubly_linked_list_get(struct DoublyLinkedList *list, uint64_t index);
void doubly_linked_list_set(struct DoublyLinkedList *list, void *item,
                            uint64_t index);
void *doubly_linked_list_remove_last(struct DoublyLinkedList *list);
void *doubly_linked_list_remove_first(struct DoublyLinkedList *list);
bool doubly_linked_list_contains(struct DoublyLinkedList *list, void *value);

struct DoublyLinkedListIterator {
  struct DoublyLinkedList *list;
  struct DoublyLinkedListItem *current;
  struct DoublyLinkedListItem *last_returned;
};

void init_doubly_linked_list_iterator(struct DoublyLinkedListIterator *iterator,
                                      struct DoublyLinkedList *list);
struct DoublyLinkedListIterator *
new_doubly_linked_list_iterator(struct DoublyLinkedList *list);
void destroy_doubly_linked_list_iterator(
    struct DoublyLinkedListIterator *iterator);
bool doubly_linked_list_iterator_has_next(
    struct DoublyLinkedListIterator *iterator);
void *
doubly_linked_list_iterator_next(struct DoublyLinkedListIterator *iterator);
void doubly_linked_list_remove(struct DoublyLinkedListIterator *iterator);

#endif
