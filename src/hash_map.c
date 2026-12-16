#include "hash_map.h"
#include "array_list.h"
#include "comparator.h"
#include "hash_code.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static bool hash_map_entry_key_comparator(void *left, void *right,
                                          void *context) {
  struct HashMapEntry *l = (struct HashMapEntry *)left;
  struct HashMapEntry *r = (struct HashMapEntry *)right;
  struct HashMap *map = (struct HashMap *)context;
  return map->key_comparator(l->key, r->key, context);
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
  map->bucket =
      (struct ArrayList **)malloc(sizeof(struct ArrayList *) * bucket_size);
  memset(map->bucket, 0, sizeof(struct ArrayList *) * bucket_size);
  return map;
}

void destroy_hash_map(struct HashMap *map) {
  for (uint64_t idx = 0; idx < map->bucket_size; idx++) {
    struct ArrayList *list = map->bucket[idx];
    if (list != NULL) {
      for (uint64_t idx = 0; idx < list->size; idx++) {
        struct HashMapEntry *entry =
            (struct HashMapEntry *)array_list_get(list, idx);
        free(entry->key);
        free(entry->value);
      }
      destroy_array_list(list);
    }
  }
  free(map->bucket);
  free(map);
}

void hash_map_put(struct HashMap *map, void *key, void *value) {
  uint64_t bucket_idx = map->hash_code(key, map->key_size) % map->bucket_size;
  struct ArrayList *bucket_entry = map->bucket[bucket_idx];
  if (bucket_entry == NULL) {
    bucket_entry = new_array_list_with_capacity(
        sizeof(struct HashMapEntry), HASH_MAP_BUCKET_LIST_INIT_CAPACITY);
    bucket_entry->comparator = hash_map_entry_key_comparator;
    map->bucket[bucket_idx] = bucket_entry;
  }
  if (array_list_contains(bucket_entry, key)) {
    return;
  }
  struct HashMapEntry entry;
  entry.key = malloc(map->key_size);
  if (entry.key == NULL) {
    return;
  }
  entry.value = malloc(map->value_size);
  if (entry.value == NULL) {
    return;
  }
  memcpy(entry.key, key, map->key_size);
  memcpy(entry.value, value, map->value_size);
  array_list_add(bucket_entry, &entry);
  map->size++;
}

void *hash_map_get(struct HashMap *map, void *key) {
  uint64_t bucket_idx = map->hash_code(key, map->key_size) % map->bucket_size;
  struct ArrayList *bucket_entry = map->bucket[bucket_idx];
  if (bucket_entry != NULL) {
    for (uint64_t idx = 0; idx < bucket_entry->size; idx++) {
      struct HashMapEntry *entry = array_list_get(bucket_entry, idx);
      if (map->key_comparator(entry->key, key, map)) {
        return entry->value;
      }
    }
  }
  return NULL;
}
