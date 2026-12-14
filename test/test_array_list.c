#include "array_list.h"
#include "unity.h"
#include "unity_internals.h"

void setUp() {}

void tearDown() {}

bool compare_int(void *left, void *right) {
  return *(int *)left == *(int *)right;
}

void test_new_array_list_with_capacity_should_create_the_list() {
  struct ArrayList *list = new_array_list_with_capacity(sizeof(int), 8);
  TEST_ASSERT_NOT_NULL(list);
  TEST_ASSERT_EQUAL_UINT64(8, list->capacity);
  TEST_ASSERT_EQUAL_UINT64(0, list->size);
  destroy_array_list(list);
}

void test_array_list_add_should_append_item() {
  struct ArrayList *list = new_array_list_with_capacity(sizeof(int), 8);
  array_list_add(list, &(int){10});
  array_list_add(list, &(int){12});
  TEST_ASSERT_EQUAL_INT(10, *(int *)array_list_get(list, 0));
  TEST_ASSERT_EQUAL_INT(12, *(int *)array_list_get(list, 1));
  TEST_ASSERT_EQUAL_UINT64(2, list->size);
  destroy_array_list(list);
}

void test_array_list_contains_should_return_true_when_value_found() {
  struct ArrayList *list = new_array_list_with_capacity(sizeof(int), 8);
  list->comparator = compare_int;
  array_list_add(list, &(int){10});
  TEST_ASSERT_TRUE(array_list_contains(list, &(int){10}));
  destroy_array_list(list);
}

void test_array_list_contains_should_return_false_when_value_not_found() {
  struct ArrayList *list = new_array_list_with_capacity(sizeof(int), 8);
  list->comparator = compare_int;
  array_list_add(list, &(int){15});
  TEST_ASSERT_FALSE(array_list_contains(list, &(int){10}));
  destroy_array_list(list);
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_new_array_list_with_capacity_should_create_the_list);
  RUN_TEST(test_array_list_add_should_append_item);
  RUN_TEST(test_array_list_contains_should_return_true_when_value_found);
  RUN_TEST(test_array_list_contains_should_return_false_when_value_not_found);
  return UNITY_END();
}
