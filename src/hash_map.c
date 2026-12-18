#include "hash_map.h"
#include "comparator.h"
#include "doubly_linked_list.h"
#include "hash_code.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static inline uint64_t get_bucket_index(struct HashMap *map, void *key) {
  return map->hash_code(key, map->key_size) % map->bucket_size;
}

static bool bucket_list_contains(struct DoublyLinkedList *bucket,
                                 struct HashMap *map, void *key) {
  struct DoublyLinkedListIterator iterator;
  init_doubly_linked_list_iterator(&iterator, bucket);
  while (doubly_linked_list_iterator_has_next(&iterator)) {
    struct HashMapEntry *entry =
        (struct HashMapEntry *)doubly_linked_list_iterator_next(&iterator);
    if (map->key_comparator(entry->key, key)) {
      return true;
    }
  }
  return false;
}

struct HashMap *new_hash_map_with_bucket_size(size_t key_size,
                                              size_t value_size,
                                              uint64_t bucket_size) {
  if (bucket_size == 0) {
    return NULL;
  }
  struct HashMap *map = (struct HashMap *)malloc(sizeof(struct HashMap));
  if (map == NULL) {
    return NULL;
  }
  map->size = 0;
  map->bucket_size = bucket_size;
  map->key_size = key_size;
  map->value_size = value_size;
  map->hash_code = default_hash_code;
  map->key_comparator = same_address_comparator;
  map->bucket = (struct DoublyLinkedList **)malloc(
      sizeof(struct DoublyLinkedList *) * bucket_size);
  memset(map->bucket, 0, sizeof(struct DoublyLinkedList *) * bucket_size);
  return map;
}

void destroy_hash_map(struct HashMap *map) {
  for (uint64_t idx = 0; idx < map->bucket_size; idx++) {
    struct DoublyLinkedList *list = map->bucket[idx];
    if (list != NULL) {
      struct DoublyLinkedListIterator iterator;
      init_doubly_linked_list_iterator(&iterator, list);
      while (doubly_linked_list_iterator_has_next(&iterator)) {
        struct HashMapEntry *entry =
            doubly_linked_list_iterator_next(&iterator);
        free(entry->key);
        free(entry->value);
      }
      destroy_doubly_linked_list(list);
    }
  }
  free(map->bucket);
  free(map);
}

void hash_map_put(struct HashMap *map, void *key, void *value) {
  uint64_t bucket_idx = get_bucket_index(map, key);
  struct DoublyLinkedList *bucket_entry = map->bucket[bucket_idx];
  if (bucket_entry == NULL) {
    bucket_entry = new_doubly_linked_list(sizeof(struct HashMapEntry));
    map->bucket[bucket_idx] = bucket_entry;
  }
  if (bucket_list_contains(bucket_entry, map, key)) {
    return;
  }
  struct HashMapEntry entry;
  memset(&entry, 0, sizeof(struct HashMapEntry));
  entry.key = malloc(map->key_size);
  if (entry.key == NULL) {
    return;
  }
  memcpy(entry.key, key, map->key_size);
  if (map->value_size > 0) {
    entry.value = malloc(map->value_size);
    if (entry.value == NULL) {
      return;
    }
    memcpy(entry.value, value, map->value_size);
  }
  doubly_linked_list_add_last(bucket_entry, &entry);
  map->size++;
}

struct HashMapEntry *hash_map_get_entry(struct HashMap *map, void *key) {
  uint64_t bucket_idx = map->hash_code(key, map->key_size) % map->bucket_size;
  struct DoublyLinkedList *bucket_entry = map->bucket[bucket_idx];
  if (bucket_entry != NULL) {
    struct DoublyLinkedListIterator iterator;
    init_doubly_linked_list_iterator(&iterator, bucket_entry);
    while (doubly_linked_list_iterator_has_next(&iterator)) {
      struct HashMapEntry *entry = doubly_linked_list_iterator_next(&iterator);
      if (map->key_comparator(entry->key, key)) {
        return entry;
      }
    }
  }
  return NULL;
}

void *hash_map_get(struct HashMap *map, void *key) {
  struct HashMapEntry *entry = hash_map_get_entry(map, key);
  if (entry == NULL) {
    return NULL;
  }
  return entry->value;
}

bool hash_map_contains_key(struct HashMap *map, void *key) {
  return hash_map_get_entry(map, key) != NULL;
}

void hash_map_remove(struct HashMap *map, void *key) {
  uint64_t bucket_idx = get_bucket_index(map, key);
  struct DoublyLinkedList *bucket_entry = map->bucket[bucket_idx];
  if (bucket_entry != NULL) {
    struct DoublyLinkedListIterator iterator;
    init_doubly_linked_list_iterator(&iterator, bucket_entry);
    while (doubly_linked_list_iterator_has_next(&iterator)) {
      struct HashMapEntry *entry = doubly_linked_list_iterator_next(&iterator);
      if (map->key_comparator(entry->key, key)) {
        doubly_linked_list_remove(&iterator);
        map->size--;
        if (bucket_entry->size == 0) {
          destroy_doubly_linked_list(bucket_entry);
          map->bucket[bucket_idx] = NULL;
        }
        return;
      }
    }
  }
}
