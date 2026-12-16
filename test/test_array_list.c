#include "array_list.h"
#include "unused.h"
#include <unity.h>

struct ArrayList *list;
struct ArrayListIterator *iterator;

bool compare_int(void *left, void *right, void *context) {
  UNUSED(context);
  return *(int *)left == *(int *)right;
}

void setUp() {
  list = new_array_list_with_capacity(sizeof(int), 8);
  list->comparator = compare_int;
  iterator = new_array_list_iterator(list);
}

void tearDown() {
  destroy_array_list_iterator(iterator);
  destroy_array_list(list);
}

void test_new_array_list_with_capacity_should_create_the_list() {
  struct ArrayList *list = new_array_list_with_capacity(sizeof(int), 8);
  TEST_ASSERT_NOT_NULL(list);
  TEST_ASSERT_EQUAL_UINT64(8, list->capacity);
  TEST_ASSERT_EQUAL_UINT64(0, list->size);
  destroy_array_list(list);
}

void test_array_list_add_should_append_item() {
  array_list_add(list, &(int){10});
  array_list_add(list, &(int){12});
  TEST_ASSERT_EQUAL_INT(10, *(int *)array_list_get(list, 0));
  TEST_ASSERT_EQUAL_INT(12, *(int *)array_list_get(list, 1));
  TEST_ASSERT_EQUAL_UINT64(2, list->size);
}

void test_array_list_contains_should_return_true_when_value_found() {
  array_list_add(list, &(int){10});
  TEST_ASSERT_TRUE(array_list_contains(list, &(int){10}));
}

void test_array_list_contains_should_return_false_when_value_not_found() {
  array_list_add(list, &(int){15});
  TEST_ASSERT_FALSE(array_list_contains(list, &(int){10}));
}

void test_new_array_list_iterator_should_create_the_iterator() {
  struct ArrayListIterator *iterator = new_array_list_iterator(list);
  TEST_ASSERT_EQUAL_UINT64(0, iterator->index);
  TEST_ASSERT_EQUAL_PTR(list, iterator->list);
  destroy_array_list_iterator(iterator);
}

void test_array_list_iterator_has_next_shound_return_false_when_no_items() {
  TEST_ASSERT_FALSE(array_list_iterator_has_next(iterator));
}

void test_array_list_iterator_has_next_should_return_true_when_items_available() {
  array_list_add(list, &(int){10});
  TEST_ASSERT_TRUE(array_list_iterator_has_next(iterator));
}

void test_array_list_iterator_next_should_return_the_next_item() {
  array_list_add(list, &(int){10});
  TEST_ASSERT_EQUAL_INT(10, *(int *)array_list_iterator_next(iterator));
}

void test_array_list_set_should_change_the_value() {
  array_list_add(list, &(int){10});
  array_list_add(list, &(int){12});
  array_list_add(list, &(int){14});
  array_list_set(list, &(int){100}, 1);
  TEST_ASSERT_EQUAL_INT(100, *(int *)array_list_get(list, 1));
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_new_array_list_with_capacity_should_create_the_list);
  RUN_TEST(test_array_list_add_should_append_item);
  RUN_TEST(test_array_list_contains_should_return_true_when_value_found);
  RUN_TEST(test_array_list_contains_should_return_false_when_value_not_found);
  RUN_TEST(test_new_array_list_iterator_should_create_the_iterator);
  RUN_TEST(test_array_list_iterator_has_next_shound_return_false_when_no_items);
  RUN_TEST(
      test_array_list_iterator_has_next_should_return_true_when_items_available);
  RUN_TEST(test_array_list_iterator_next_should_return_the_next_item);
  RUN_TEST(test_array_list_set_should_change_the_value);
  return UNITY_END();
}
