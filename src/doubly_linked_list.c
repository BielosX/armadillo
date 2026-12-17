#include "doubly_linked_list.h"
#include "comparator.h"
#include <stdarg.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

struct DoublyLinkedList *new_doubly_linked_list(size_t item_size) {
  struct DoublyLinkedList *list =
      (struct DoublyLinkedList *)malloc(sizeof(struct DoublyLinkedList));
  if (list == NULL) {
    return NULL;
  }
  list->item_size = item_size;
  list->size = 0;
  list->head = NULL;
  list->tail = NULL;
  list->comparator = same_address_comparator;
  return list;
}

void destroy_doubly_linked_list(struct DoublyLinkedList *list) {
  struct DoublyLinkedListItem *current = list->head;
  while (current != NULL) {
    struct DoublyLinkedListItem *next = current->next;
    free(current->item);
    free(current);
    current = next;
  }
  free(list);
}

void doubly_linked_list_add_last(struct DoublyLinkedList *list, void *value) {
  struct DoublyLinkedListItem *item = (struct DoublyLinkedListItem *)malloc(
      sizeof(struct DoublyLinkedListItem));
  if (item == NULL) {
    return;
  }
  item->next = NULL;
  item->prev = NULL;
  item->item = malloc(list->item_size);
  if (item->item == NULL) {
    free(item);
    return;
  }
  memcpy(item->item, value, list->item_size);
  if (list->size == 0) {
    list->head = item;
    list->tail = item;
  } else {
    struct DoublyLinkedListItem *tail = list->tail;
    item->prev = tail;
    tail->next = item;
    list->tail = item;
  }
  list->size++;
}

struct DoublyLinkedList *doubly_linked_list_of(size_t item_size, uint64_t count,
                                               ...) {
  struct DoublyLinkedList *list = new_doubly_linked_list(item_size);
  va_list args;
  va_start(args, count);
  for (uint64_t idx = 0; idx < count; idx++) {
    void *v = va_arg(args, void *);
    doubly_linked_list_add_last(list, v);
  }
  va_end(args);
  return list;
}

void *doubly_linked_list_get(struct DoublyLinkedList *list, uint64_t index) {
  struct DoublyLinkedListItem *current = list->head;
  if (index >= list->size) {
    return NULL;
  }
  for (uint64_t idx = 0; idx < index; idx++) {
    current = current->next;
  }
  return current->item;
}

void doubly_linked_list_set(struct DoublyLinkedList *list, void *value,
                            uint64_t index) {
  void *item = doubly_linked_list_get(list, index);
  if (item != NULL) {
    memcpy(item, value, list->item_size);
  }
}

void *doubly_linked_list_remove_last(struct DoublyLinkedList *list) {
  if (list->size == 0) {
    return NULL;
  }
  if (list->size == 1) {
    void *item = list->tail->item;
    free(list->tail);
    list->tail = NULL;
    list->head = NULL;
    list->size = 0;
    return item;
  }
  struct DoublyLinkedListItem *tail = list->tail;
  struct DoublyLinkedListItem *prev = tail->prev;
  void *item = tail->item;
  free(tail);
  list->tail = prev;
  prev->next = NULL;
  list->size--;
  return item;
}

void *doubly_linked_list_remove_first(struct DoublyLinkedList *list) {
  if (list->size == 0) {
    return NULL;
  }
  if (list->size == 1) {
    void *item = list->head->item;
    free(list->head);
    list->tail = NULL;
    list->head = NULL;
    list->size = 0;
    return item;
  }
  struct DoublyLinkedListItem *head = list->head;
  struct DoublyLinkedListItem *next = head->next;
  void *item = head->item;
  free(head);
  list->head = next;
  next->prev = NULL;
  list->size--;
  return item;
}

bool doubly_linked_list_contains(struct DoublyLinkedList *list, void *value) {
  struct DoublyLinkedListItem *current = list->head;
  while (current != NULL) {
    if (list->comparator(current->item, value, list)) {
      return true;
    }
    current = current->next;
  }
  return false;
}

void init_doubly_linked_list_iterator(struct DoublyLinkedListIterator *iterator,
                                      struct DoublyLinkedList *list) {
  iterator->list = list;
  iterator->current = list->head;
  iterator->last_returned = NULL;
}

struct DoublyLinkedListIterator *
new_doubly_linked_list_iterator(struct DoublyLinkedList *list) {
  struct DoublyLinkedListIterator *iterator =
      (struct DoublyLinkedListIterator *)malloc(
          sizeof(struct DoublyLinkedListIterator));
  if (iterator == NULL) {
    return NULL;
  }
  init_doubly_linked_list_iterator(iterator, list);
  return iterator;
}

void destroy_doubly_linked_list_iterator(
    struct DoublyLinkedListIterator *iterator) {
  free(iterator);
}

bool doubly_linked_list_iterator_has_next(
    struct DoublyLinkedListIterator *iterator) {
  return iterator->current != NULL;
}

void *
doubly_linked_list_iterator_next(struct DoublyLinkedListIterator *iterator) {
  if (iterator->current != NULL) {
    iterator->last_returned = iterator->current;
    void *item = iterator->current->item;
    iterator->current = iterator->current->next;
    return item;
  }
  return NULL;
}

void doubly_linked_list_remove(struct DoublyLinkedListIterator *iterator) {
  if (iterator->last_returned != NULL) {
    struct DoublyLinkedListItem *item = iterator->last_returned;
    if (item->prev != NULL && item->next != NULL) {
      item->prev->next = item->next;
      item->next->prev = item->prev;
    } else if (item->prev != NULL) {
      item->prev->next = NULL;
      iterator->list->tail = item->prev;
    } else if (item->next != NULL) {
      item->next->prev = NULL;
      iterator->list->head = item->next;
    } else {
      iterator->list->head = NULL;
      iterator->list->tail = NULL;
    }
    iterator->list->size--;
    iterator->last_returned = NULL;
  }
}
