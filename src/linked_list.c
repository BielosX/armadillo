#include "linked_list.h"
#include "comparator.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct LinkedList *new_linked_list(size_t item_size) {
  struct LinkedList *list =
      (struct LinkedList *)malloc(sizeof(struct LinkedList));
  if (list == NULL) {
    return NULL;
  }
  list->comparator = same_address_comparator;
  list->item_size = item_size;
  list->size = 0;
  list->head = NULL;
  list->tail = NULL;
  return list;
}

void destroy_linked_list(struct LinkedList *list) {
  struct LinkedListItem *current = list->head;
  while (current != NULL) {
    struct LinkedListItem *next = current->next;
    free(current->item);
    free(current);
    current = next;
  }
  free(list);
}

static struct LinkedListItem *new_linked_list_item(size_t item_size,
                                                   void *item) {
  struct LinkedListItem *list_item =
      (struct LinkedListItem *)malloc(sizeof(struct LinkedListItem));
  if (list_item == NULL) {
    return NULL;
  }
  list_item->next = NULL;
  list_item->item = malloc(item_size);
  if (list_item->item == NULL) {
    return NULL;
  }
  memcpy(list_item->item, item, item_size);
  return list_item;
}

void linked_list_add_last(struct LinkedList *list, void *item) {
  struct LinkedListItem *list_item =
      new_linked_list_item(list->item_size, item);
  if (list->tail == NULL) {
    list->tail = list_item;
    list->head = list_item;
  } else {
    list->tail->next = list_item;
    list->tail = list_item;
  }
  list->size++;
}

void linked_list_add_first(struct LinkedList *list, void *item) {
  struct LinkedListItem *list_item =
      new_linked_list_item(list->item_size, item);
  if (list->head == NULL) {
    list->head = list_item;
    list->tail = list_item;
  } else {
    list_item->next = list->head;
    list->head = list_item;
  }
  list->size++;
}

bool linked_list_contains(struct LinkedList *list, void *value) {
  struct LinkedListItem *current = list->head;
  while (current != NULL) {
    if (list->comparator(current->item, value, list)) {
      return true;
    }
    current = current->next;
  }
  return false;
}

void *linked_list_get(struct LinkedList *list, uint64_t index) {
  struct LinkedListItem *current = list->head;
  for (uint64_t idx = 0; idx < index; idx++) {
    if (current == NULL) {
      break;
    }
    current = current->next;
  }
  if (current != NULL) {
    return current->item;
  }
  return NULL;
}

void *linked_list_remove_last(struct LinkedList *list) {
  struct LinkedListItem *current = list->head;
  if (current == NULL) {
    return NULL;
  }
  if (list->size == 1) {
    void *item = current->item;
    free(current);
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
    return item;
  }
  while (current != NULL && current->next != NULL &&
         current->next != list->tail) {
    current = current->next;
  }
  void *item = current->next->item;
  free(current->next);
  current->next = NULL;
  list->size--;
  list->tail = current;
  return item;
}

void *linked_list_remove_first(struct LinkedList *list) {
  struct LinkedListItem *head = list->head;
  if (head != NULL && head == list->tail) {
    void *item = head->item;
    free(head);
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
    return item;
  }
  if (head != NULL) {
    void *item = head->item;
    list->head = head->next;
    free(head);
    list->size--;
    return item;
  }
  return NULL;
}

void linked_list_set(struct LinkedList *list, void *item, uint64_t index) {
  struct LinkedListItem *current = list->head;
  uint64_t idx = 0;
  if (index >= list->size) {
    return;
  }
  while (current != NULL && idx < index) {
    current = current->next;
    idx++;
  }
  if (current != NULL) {
    memcpy(current->item, item, list->item_size);
  }
}

struct LinkedListIterator *new_linked_list_iterator(struct LinkedList *list) {
  struct LinkedListIterator *iterator =
      (struct LinkedListIterator *)malloc(sizeof(struct LinkedListIterator));
  if (iterator == NULL) {
    return NULL;
  }
  iterator->list = list;
  iterator->current = list->head;
  return iterator;
}

void destroy_linked_list_iterator(struct LinkedListIterator *iterator) {
  free(iterator);
}

bool linked_list_iterator_has_next(struct LinkedListIterator *iterator) {
  return iterator->current != NULL;
}

void *linked_list_iterator_next(struct LinkedListIterator *iterator) {
  void *item = iterator->current->item;
  iterator->current = iterator->current->next;
  return item;
}
