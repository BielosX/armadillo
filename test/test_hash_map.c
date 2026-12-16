#include "hash_map.h"
#include "unity_internals.h"
#include "unused.h"
#include <unity.h>

static struct HashMap *map;

bool compare_int(void *left, void *right, void *context) {
  UNUSED(context);
  return *(int *)left == *(int *)right;
}

void setUp() {
  map = new_hash_map_with_bucket_size(sizeof(int), sizeof(int), 16);
  map->key_comparator = compare_int;
}
void tearDown() { destroy_hash_map(map); }

void test_new_hash_map_with_bucket_size_should_return_new_hash_map() {
  struct HashMap *map =
      new_hash_map_with_bucket_size(sizeof(int), sizeof(int), 16);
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

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_new_hash_map_with_bucket_size_should_return_new_hash_map);
  RUN_TEST(test_hash_map_get_should_returned_saved_item);
  RUN_TEST(test_hash_map_get_should_return_null_when_key_not_found);
  return UNITY_END();
}
