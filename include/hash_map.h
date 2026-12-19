#ifndef __HASH_MAP_H__
#define __HASH_MAP_H__

#include "comparator.h"
#include "doubly_linked_list.h"
#include "hash_code.h"
#include <stdint.h>
#include <stdlib.h>

struct HashMapEntry {
  void *key;
  void *value;
};

struct HashMap {
  uint64_t size;
  uint64_t capacity;
  size_t key_size;
  size_t value_size;
  HashCodeFunc hash_code;
  Comparator key_comparator;
  float load_factor;
  struct DoublyLinkedList **buckets;
};

struct HashMap *new_hash_map_with_capacity(size_t key_size, size_t value_size,
                                           uint64_t capacity);
void destroy_hash_map(struct HashMap *map);
void hash_map_put(struct HashMap *map, void *key, void *value);
void *hash_map_get(struct HashMap *map, void *key);
struct HashMapEntry *hash_map_get_entry(struct HashMap *map, void *key);
bool hash_map_contains_key(struct HashMap *map, void *key);
void hash_map_remove(struct HashMap *map, void *key);

struct HashMapIterator {
  uint64_t current_bucket;
  struct HashMap *map;
  struct HashMapEntry *current;
  struct DoublyLinkedListIterator iterator;
};

void init_hash_map_iterator(struct HashMapIterator *iterator,
                            struct HashMap *map);
bool hash_map_iterator_has_next(struct HashMapIterator *iterator);
struct HashMapEntry *hash_map_iterator_next(struct HashMapIterator *iterator);

#endif
