#ifndef __HASH_SET_H__
#define __HASH_SET_H__

#include "comparator.h"
#include "hash_map.h"
#include <stdint.h>

struct HashSet {
  struct HashMap *map;
};

struct HashSet *new_hash_set(size_t entry_size, Comparator comparator);
void destroy_hash_set(struct HashSet *set);

void hash_set_add(struct HashSet *set, void *item);
bool hash_set_contains(struct HashSet *set, void *item);
uint64_t hash_set_get_size(struct HashSet *set);
void hash_set_remove(struct HashSet *set, void *item);

#endif
