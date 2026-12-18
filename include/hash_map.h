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
  uint64_t bucket_size;
  size_t key_size;
  size_t value_size;
  HashCodeFunc hash_code;
  Comparator key_comparator;
  struct DoublyLinkedList **bucket;
};

struct HashMap *new_hash_map_with_bucket_size(size_t key_size,
                                              size_t value_size,
                                              uint64_t bucket_size);
void destroy_hash_map(struct HashMap *map);
void hash_map_put(struct HashMap *map, void *key, void *value);
void *hash_map_get(struct HashMap *map, void *key);
struct HashMapEntry *hash_map_get_entry(struct HashMap *map, void *key);
bool hash_map_contains_key(struct HashMap *map, void *key);
void hash_map_remove(struct HashMap *map, void *key);

#endif
