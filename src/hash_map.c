#include "hash_map.h"
#include "comparator.h"
#include "doubly_linked_list.h"
#include "hash_code.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static inline uint64_t get_bucket_index(struct HashMap *map, void *key) {
  return map->hash_code(key, map->key_size) % map->capacity;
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

static void destroy_buckets(struct DoublyLinkedList **buckets, uint64_t size) {
  for (uint64_t idx = 0; idx < size; idx++) {
    struct DoublyLinkedList *list = buckets[idx];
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
}

static void hash_map_bucket_put(struct DoublyLinkedList **buckets,
                                struct HashMap *map, void *key, void *value) {
  uint64_t bucket_idx = get_bucket_index(map, key);
  struct DoublyLinkedList *bucket = buckets[bucket_idx];
  if (bucket == NULL) {
    bucket = new_doubly_linked_list(sizeof(struct HashMapEntry));
    buckets[bucket_idx] = bucket;
  }
  if (bucket_list_contains(bucket, map, key)) {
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
  doubly_linked_list_add_last(bucket, &entry);
  map->size++;
}

static void rehash(struct HashMap *map) {
  uint64_t new_capacity = map->capacity << 1;
  struct DoublyLinkedList **new_buckets = (struct DoublyLinkedList **)malloc(
      sizeof(struct DoublyLinkedList *) * new_capacity);
  struct HashMapIterator iterator;
  init_hash_map_iterator(&iterator, map);
  while (hash_map_iterator_next(&iterator)) {
    struct HashMapEntry *entry = hash_map_iterator_next(&iterator);
    hash_map_bucket_put(new_buckets, map, entry->key, entry->value);
  }
  destroy_buckets(map->buckets, map->capacity);
  map->capacity = new_capacity;
  map->buckets = new_buckets;
}

struct HashMap *new_hash_map_with_capacity(size_t key_size, size_t value_size,
                                           uint64_t capacity) {
  if (capacity == 0) {
    return NULL;
  }
  struct HashMap *map = (struct HashMap *)malloc(sizeof(struct HashMap));
  if (map == NULL) {
    return NULL;
  }
  map->size = 0;
  map->capacity = capacity;
  map->key_size = key_size;
  map->value_size = value_size;
  map->hash_code = default_hash_code;
  map->key_comparator = same_address_comparator;
  map->load_factor = 0.75f;
  map->buckets = (struct DoublyLinkedList **)malloc(
      sizeof(struct DoublyLinkedList *) * capacity);
  memset(map->buckets, 0, sizeof(struct DoublyLinkedList *) * capacity);
  return map;
}

void destroy_hash_map(struct HashMap *map) {
  destroy_buckets(map->buckets, map->capacity);
  free(map->buckets);
  free(map);
}

void hash_map_put(struct HashMap *map, void *key, void *value) {
  hash_map_bucket_put(map->buckets, map, key, value);
  if ((float)map->size / (float)map->capacity >= map->load_factor) {
    rehash(map);
  }
}

struct HashMapEntry *hash_map_get_entry(struct HashMap *map, void *key) {
  uint64_t bucket_idx = get_bucket_index(map, key);
  struct DoublyLinkedList *bucket = map->buckets[bucket_idx];
  if (bucket != NULL) {
    struct DoublyLinkedListIterator iterator;
    init_doubly_linked_list_iterator(&iterator, bucket);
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
  struct DoublyLinkedList *bucket = map->buckets[bucket_idx];
  if (bucket != NULL) {
    struct DoublyLinkedListIterator iterator;
    init_doubly_linked_list_iterator(&iterator, bucket);
    while (doubly_linked_list_iterator_has_next(&iterator)) {
      struct HashMapEntry *entry = doubly_linked_list_iterator_next(&iterator);
      if (map->key_comparator(entry->key, key)) {
        doubly_linked_list_remove(&iterator);
        map->size--;
        if (bucket->size == 0) {
          destroy_doubly_linked_list(bucket);
          map->buckets[bucket_idx] = NULL;
        }
        return;
      }
    }
  }
}

void init_hash_map_iterator(struct HashMapIterator *iterator,
                            struct HashMap *map) {
  iterator->current_bucket = 0;
  iterator->map = map;
  iterator->current = NULL;
  memset(&iterator->iterator, 0, sizeof(struct DoublyLinkedListIterator));
  for (uint64_t idx = 0; idx < map->capacity; idx++) {
    struct DoublyLinkedList *bucket = map->buckets[idx];
    if (bucket != NULL) {
      struct DoublyLinkedListIterator *list_iterator = &iterator->iterator;
      init_doubly_linked_list_iterator(list_iterator, bucket);
      if (doubly_linked_list_iterator_has_next(list_iterator)) {
        iterator->current =
            (struct HashMapEntry *)doubly_linked_list_iterator_next(
                list_iterator);
        iterator->current_bucket = idx;
        break;
      }
    }
  }
}

bool hash_map_iterator_has_next(struct HashMapIterator *iterator) {
  return iterator->current != NULL;
}

struct HashMapEntry *hash_map_iterator_next(struct HashMapIterator *iterator) {
  if (iterator->current != NULL) {
    struct HashMapEntry *entry = iterator->current;
    iterator->current = NULL;
    if (doubly_linked_list_iterator_has_next(&iterator->iterator)) {
      iterator->current =
          (struct HashMapEntry *)doubly_linked_list_iterator_next(
              &iterator->iterator);
    } else {
      iterator->current_bucket++;
      while (iterator->current_bucket < iterator->map->capacity) {
        struct DoublyLinkedList *bucket =
            iterator->map->buckets[iterator->current_bucket];
        if (bucket != NULL) {
          struct DoublyLinkedListIterator *list_iterator = &iterator->iterator;
          init_doubly_linked_list_iterator(list_iterator, bucket);
          if (doubly_linked_list_iterator_has_next(list_iterator)) {
            iterator->current =
                (struct HashMapEntry *)doubly_linked_list_iterator_next(
                    list_iterator);
            break;
          }
        }
        iterator->current_bucket++;
      }
    }
    return entry;
  }
  return NULL;
}
