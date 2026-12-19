#include "hash_map.h"
#include "unity_internals.h"
#include <stdio.h>
#include <unity.h>

static struct HashMap *map;

bool compare_int(void *left, void *right) {
  return *(int *)left == *(int *)right;
}

void setUp() {
  map = new_hash_map_with_capacity(sizeof(int), sizeof(int), 16);
  map->load_factor = 0.5;
  map->key_comparator = compare_int;
}
void tearDown() { destroy_hash_map(map); }

void test_new_hash_map_with_bucket_size_should_return_new_hash_map() {
  struct HashMap *map =
      new_hash_map_with_capacity(sizeof(int), sizeof(int), 16);
  destroy_hash_map(map);
}

void test_hash_map_get_should_returned_saved_item() {
  hash_map_put(map, &(int){2}, &(int){10});
  int *value = (int *)hash_map_get(map, &(int){2});
  TEST_ASSERT_NOT_NULL(value);
  TEST_ASSERT_EQUAL_INT(10, *value);
}

void test_hash_map_get_should_return_null_when_key_not_found() {
  TEST_ASSERT_NULL(hash_map_get(map, &(int){5}));
}

void test_hash_map_contains_key_should_return_false_when_key_not_found() {
  hash_map_put(map, &(int){2}, &(int){10});
  TEST_ASSERT_FALSE(hash_map_contains_key(map, &(int){100}));
}

void test_hash_map_remove_should_remove_key() {
  hash_map_put(map, &(int){2}, &(int){10});
  hash_map_put(map, &(int){4}, &(int){10});
  hash_map_remove(map, &(int){4});
  TEST_ASSERT_EQUAL_UINT64(1, map->size);
  void *item = hash_map_get(map, &(int){4});
  TEST_ASSERT_NULL(item);
}

void test_hash_map_iterator_has_next_should_return_false_when_empty_map() {
  struct HashMapIterator iterator;
  init_hash_map_iterator(&iterator, map);
  TEST_ASSERT_FALSE(hash_map_iterator_has_next(&iterator));
  TEST_ASSERT_NULL(hash_map_iterator_next(&iterator));
}

void test_hash_map_iterator_next_should_return_the_only_element() {
  hash_map_put(map, &(int){2}, &(int){10});
  struct HashMapIterator iterator;
  init_hash_map_iterator(&iterator, map);
  TEST_ASSERT_NOT_NULL(hash_map_iterator_next(&iterator));
  TEST_ASSERT_FALSE(hash_map_iterator_has_next(&iterator));
}

void test_hash_map_iterator_next_should_return_all_entries() {
  hash_map_put(map, &(int){0}, &(int){10});
  hash_map_put(map, &(int){1}, &(int){10});
  hash_map_put(map, &(int){2}, &(int){10});
  TEST_ASSERT_EQUAL_UINT64(3, map->size);
  bool results[] = {false, false, false};
  struct HashMapIterator iterator;
  init_hash_map_iterator(&iterator, map);
  struct HashMapEntry *entry;
  for (int idx = 0; idx < 3; idx++) {
    entry = (struct HashMapEntry *)hash_map_iterator_next(&iterator);
    TEST_ASSERT_NOT_NULL(entry);
    int key = *(int *)entry->key;
    TEST_ASSERT_LESS_THAN_INT(3, key);
    results[key] = true;
  }
  TEST_ASSERT_EACH_EQUAL_MEMORY(true, results, sizeof(bool), 3);
}

void test_should_rehash_when_threshold_reached() {
  TEST_ASSERT_EQUAL_UINT64(16, map->capacity);
  for (int x = 0; x < 10; x++) {
    hash_map_put(map, &x, &x);
  }
  TEST_ASSERT_EQUAL_UINT64(32, map->capacity);
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_new_hash_map_with_bucket_size_should_return_new_hash_map);
  RUN_TEST(test_hash_map_get_should_returned_saved_item);
  RUN_TEST(test_hash_map_get_should_return_null_when_key_not_found);
  RUN_TEST(test_hash_map_contains_key_should_return_false_when_key_not_found);
  RUN_TEST(test_hash_map_remove_should_remove_key);
  RUN_TEST(test_hash_map_iterator_has_next_should_return_false_when_empty_map);
  RUN_TEST(test_hash_map_iterator_next_should_return_the_only_element);
  RUN_TEST(test_hash_map_iterator_next_should_return_all_entries);
  RUN_TEST(test_should_rehash_when_threshold_reached);
  return UNITY_END();
}
