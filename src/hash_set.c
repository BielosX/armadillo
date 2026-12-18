#include "hash_set.h"
#include "comparator.h"
#include "hash_map.h"
#include <stdint.h>

struct HashSet *new_hash_set(size_t entry_size, Comparator comparator) {
  struct HashSet *set = (struct HashSet *)malloc(sizeof(struct HashSet));
  if (set == NULL) {
    return NULL;
  }
  struct HashMap *map = new_hash_map_with_bucket_size(entry_size, 0, 16);
  if (map == NULL) {
    free(set);
    return NULL;
  }
  map->key_comparator = comparator;
  set->map = map;
  return set;
}

void destroy_hash_set(struct HashSet *set) {
  destroy_hash_map(set->map);
  free(set);
}

void hash_set_add(struct HashSet *set, void *item) {
  hash_map_put(set->map, item, NULL);
}

bool hash_set_contains(struct HashSet *set, void *item) {
  return hash_map_contains_key(set->map, item);
}

uint64_t hash_set_get_size(struct HashSet *set) { return set->map->size; }

void hash_set_remove(struct HashSet *set, void *item) {
  hash_map_remove(set->map, item);
}
