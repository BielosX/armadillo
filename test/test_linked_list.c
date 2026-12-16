#include "linked_list.h"
#include "unused.h"
#include <unity.h>

struct LinkedList *list;
struct LinkedListIterator *iterator;

bool compare_int(void *left, void *right, void *context) {
  UNUSED(context);
  return *(int *)left == *(int *)right;
}

void setUp() {
  list = new_linked_list(sizeof(int));
  list->comparator = compare_int;
  iterator = new_linked_list_iterator(list);
}

void tearDown() {
  destroy_linked_list_iterator(iterator);
  destroy_linked_list(list);
}

void test_new_linked_list_should_init_linked_list() {
  struct LinkedList *list = new_linked_list(sizeof(int));
  TEST_ASSERT_EQUAL_UINT64(0, list->size);
  TEST_ASSERT_NULL(list->head);
  TEST_ASSERT_NULL(list->tail);
  destroy_linked_list(list);
}

void test_linked_list_add_last_should_append_item() {
  linked_list_add_last(list, &(int){10});
  linked_list_add_last(list, &(int){20});
  TEST_ASSERT_EQUAL_INT(20, *(int *)linked_list_get(list, 1));
  TEST_ASSERT_EQUAL_UINT64(2, list->size);
}

void test_linked_list_add_first_should_prepend_item() {
  linked_list_add_first(list, &(int){10});
  linked_list_add_first(list, &(int){20});
  TEST_ASSERT_EQUAL_INT(20, *(int *)linked_list_get(list, 0));
  TEST_ASSERT_EQUAL_UINT64(2, list->size);
}

void test_linked_list_contains_should_return_false_when_item_not_found() {
  TEST_ASSERT_FALSE(linked_list_contains(list, &(int){10}));
}

void test_linked_list_contains_should_return_true_when_item_found() {
  linked_list_add_last(list, &(int){10});
  linked_list_add_last(list, &(int){20});
  TEST_ASSERT_TRUE(linked_list_contains(list, &(int){20}));
}

void test_linked_list_remove_first_should_return_null_if_list_is_empty() {
  TEST_ASSERT_NULL(linked_list_remove_first(list));
}

void test_linked_list_remove_first_should_return_first_item_if_list_not_empty() {
  linked_list_add_last(list, &(int){10});
  linked_list_add_last(list, &(int){20});
  TEST_ASSERT_EQUAL_UINT64(2, list->size);
  void *item = linked_list_remove_first(list);
  TEST_ASSERT_EQUAL_INT(10, *(int *)item);
  TEST_ASSERT_EQUAL_UINT64(1, list->size);
  free(item);
}

void test_linked_list_remove_first_should_remove_the_last_element() {
  linked_list_add_last(list, &(int){10});
  TEST_ASSERT_EQUAL_UINT64(1, list->size);
  void *item = linked_list_remove_first(list);
  TEST_ASSERT_EQUAL_INT(10, *(int *)item);
  TEST_ASSERT_EQUAL_UINT64(0, list->size);
  TEST_ASSERT_NULL(list->head);
  TEST_ASSERT_NULL(list->tail);
  free(item);
}

void test_linked_list_remove_last_should_return_null_if_list_is_empty() {
  TEST_ASSERT_NULL(linked_list_remove_last(list));
}

void test_linked_list_remove_last_should_return_last_item_if_list_not_empty() {
  linked_list_add_last(list, &(int){10});
  linked_list_add_last(list, &(int){20});
  linked_list_add_last(list, &(int){30});
  TEST_ASSERT_EQUAL_UINT64(3, list->size);
  void *item = linked_list_remove_last(list);
  TEST_ASSERT_NOT_NULL(item);
  TEST_ASSERT_EQUAL_INT(30, *(int *)item);
  TEST_ASSERT_EQUAL_UINT64(2, list->size);
  free(item);
}

void test_linked_list_remove_last_should_remove_the_last_element() {
  linked_list_add_last(list, &(int){10});
  TEST_ASSERT_EQUAL_UINT64(1, list->size);
  void *item = linked_list_remove_last(list);
  TEST_ASSERT_NOT_NULL(item);
  TEST_ASSERT_EQUAL_INT(10, *(int *)item);
  TEST_ASSERT_EQUAL_UINT64(0, list->size);
  TEST_ASSERT_NULL(list->head);
  TEST_ASSERT_NULL(list->tail);
  free(item);
}

void test_linked_list_set_should_change_the_value() {
  linked_list_add_last(list, &(int){10});
  linked_list_add_last(list, &(int){20});
  linked_list_add_last(list, &(int){30});
  linked_list_set(list, &(int){100}, 1);
  TEST_ASSERT_EQUAL_INT(100, *(int *)linked_list_get(list, 1));
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_new_linked_list_should_init_linked_list);
  RUN_TEST(test_linked_list_add_last_should_append_item);
  RUN_TEST(test_linked_list_add_first_should_prepend_item);
  RUN_TEST(test_linked_list_contains_should_return_false_when_item_not_found);
  RUN_TEST(test_linked_list_contains_should_return_true_when_item_found);
  RUN_TEST(test_linked_list_remove_first_should_return_null_if_list_is_empty);
  RUN_TEST(
      test_linked_list_remove_first_should_return_first_item_if_list_not_empty);
  RUN_TEST(test_linked_list_remove_first_should_remove_the_last_element);
  RUN_TEST(test_linked_list_remove_last_should_return_null_if_list_is_empty);
  RUN_TEST(
      test_linked_list_remove_last_should_return_last_item_if_list_not_empty);
  RUN_TEST(test_linked_list_remove_last_should_remove_the_last_element);
  RUN_TEST(test_linked_list_set_should_change_the_value);
  return UNITY_END();
}
