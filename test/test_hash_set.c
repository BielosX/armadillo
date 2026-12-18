#include "hash_set.h"
#include <unity.h>

bool compare_int(void *left, void *right) {
  return *(int *)left == *(int *)right;
}

static struct HashSet *set;

void setUp() { set = new_hash_set(sizeof(int), compare_int); }
void tearDown() { destroy_hash_set(set); }

void test_hash_set_add_should_not_duplicate_entries() {
  hash_set_add(set, &(int){10});
  hash_set_add(set, &(int){10});
  TEST_ASSERT_EQUAL_UINT64(1, hash_set_get_size(set));
}

void test_hash_set_contains_should_return_false_when_entry_not_found() {
  hash_set_add(set, &(int){10});
  TEST_ASSERT_FALSE(hash_set_contains(set, &(int){15}));
}

void test_hash_set_contains_should_return_true_when_entry_found() {
  hash_set_add(set, &(int){10});
  TEST_ASSERT_TRUE(hash_set_contains(set, &(int){10}));
}

void test_hash_set_remove_should_remove_item() {
  hash_set_add(set, &(int){10});
  hash_set_add(set, &(int){15});
  TEST_ASSERT_EQUAL_UINT64(2, hash_set_get_size(set));
  hash_set_remove(set, &(int){10});
  TEST_ASSERT_EQUAL_UINT64(1, hash_set_get_size(set));
  TEST_ASSERT_FALSE(hash_set_contains(set, &(int){10}));
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_hash_set_add_should_not_duplicate_entries);
  RUN_TEST(test_hash_set_contains_should_return_false_when_entry_not_found);
  RUN_TEST(test_hash_set_contains_should_return_true_when_entry_found);
  RUN_TEST(test_hash_set_remove_should_remove_item);
  return UNITY_END();
}
