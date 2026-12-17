#include "doubly_linked_list.h"
#include "unity_internals.h"
#include <unity.h>

static struct DoublyLinkedList *list;

void setUp() { list = new_doubly_linked_list(sizeof(int)); }
void tearDown() { destroy_doubly_linked_list(list); }

void test_new_doubly_linked_list_should_init_the_list() {
  struct DoublyLinkedList *list = new_doubly_linked_list(sizeof(int));
  TEST_ASSERT_EQUAL_UINT64(0, list->size);
  TEST_ASSERT_NULL(list->head);
  TEST_ASSERT_NULL(list->tail);
  destroy_doubly_linked_list(list);
}

void test_doubly_linked_list_of_should_create_new_list_from_varargs() {
  struct DoublyLinkedList *list =
      doubly_linked_list_of(sizeof(int), 3, &(int){10}, &(int){20}, &(int){30});
  TEST_ASSERT_EQUAL_INT(10, *(int *)doubly_linked_list_get(list, 0));
  TEST_ASSERT_EQUAL_INT(20, *(int *)doubly_linked_list_get(list, 1));
  TEST_ASSERT_EQUAL_INT(30, *(int *)doubly_linked_list_get(list, 2));
  destroy_doubly_linked_list(list);
}

void test_doubly_linked_list_set_should_update_the_value() {
  doubly_linked_list_add_last(list, &(int){10});
  doubly_linked_list_add_last(list, &(int){20});
  doubly_linked_list_add_last(list, &(int){30});
  doubly_linked_list_set(list, &(int){100}, 1);
  TEST_ASSERT_EQUAL_INT(100, *(int *)doubly_linked_list_get(list, 1));
}

void test_doubly_linked_list_remove_last_should_remove_the_only_item() {
  doubly_linked_list_add_last(list, &(int){10});
  void *item = doubly_linked_list_remove_last(list);
  TEST_ASSERT_NOT_NULL(item);
  TEST_ASSERT_EQUAL_UINT64(0, list->size);
  TEST_ASSERT_NULL(list->head);
  TEST_ASSERT_NULL(list->tail);
  free(item);
}

void test_doubly_linked_list_remove_last_should_return_last_element() {
  doubly_linked_list_add_last(list, &(int){10});
  doubly_linked_list_add_last(list, &(int){20});
  void *item = doubly_linked_list_remove_last(list);
  TEST_ASSERT_NOT_NULL(item);
  TEST_ASSERT_NULL(list->tail->next);
  TEST_ASSERT_EQUAL_INT(20, *(int *)item);
  free(item);
}

void test_doubly_linked_list_remove_first_should_remove_the_only_item() {
  doubly_linked_list_add_last(list, &(int){10});
  void *item = doubly_linked_list_remove_first(list);
  TEST_ASSERT_NOT_NULL(item);
  TEST_ASSERT_EQUAL_UINT64(0, list->size);
  TEST_ASSERT_NULL(list->head);
  TEST_ASSERT_NULL(list->tail);
  free(item);
}

void test_doubly_linked_list_remove_first_should_return_first_element() {
  doubly_linked_list_add_last(list, &(int){10});
  doubly_linked_list_add_last(list, &(int){20});
  void *item = doubly_linked_list_remove_first(list);
  TEST_ASSERT_NOT_NULL(item);
  TEST_ASSERT_NULL(list->head->prev);
  TEST_ASSERT_EQUAL_INT(10, *(int *)item);
  free(item);
}

void test_doubly_linked_list_iterator_has_next_should_return_false_when_empty() {
  struct DoublyLinkedListIterator *iterator =
      new_doubly_linked_list_iterator(list);
  TEST_ASSERT_FALSE(doubly_linked_list_iterator_has_next(iterator));
  destroy_doubly_linked_list_iterator(iterator);
}

void test_doubly_linked_list_remove_should_remove_the_only_element() {
  doubly_linked_list_add_last(list, &(int){10});
  struct DoublyLinkedListIterator *iterator =
      new_doubly_linked_list_iterator(list);
  void *item = doubly_linked_list_iterator_next(iterator);
  TEST_ASSERT_NOT_NULL(item);
  doubly_linked_list_remove(iterator);
  TEST_ASSERT_NULL(list->head);
  TEST_ASSERT_NULL(list->tail);
  TEST_ASSERT_EQUAL_UINT64(0, list->size);
  destroy_doubly_linked_list_iterator(iterator);
}

void test_doubly_linked_list_remove_head_element() {
  doubly_linked_list_add_last(list, &(int){10});
  doubly_linked_list_add_last(list, &(int){11});
  struct DoublyLinkedListIterator *iterator =
      new_doubly_linked_list_iterator(list);
  doubly_linked_list_iterator_next(iterator);
  doubly_linked_list_remove(iterator);
  TEST_ASSERT_EQUAL_UINT64(1, list->size);
  TEST_ASSERT_EQUAL_INT(11, *(int *)doubly_linked_list_get(list, 0));
  destroy_doubly_linked_list_iterator(iterator);
}

void test_doubly_linked_list_remove_tail_element() {
  doubly_linked_list_add_last(list, &(int){10});
  doubly_linked_list_add_last(list, &(int){11});
  struct DoublyLinkedListIterator *iterator =
      new_doubly_linked_list_iterator(list);
  doubly_linked_list_iterator_next(iterator);
  doubly_linked_list_iterator_next(iterator);
  doubly_linked_list_remove(iterator);
  TEST_ASSERT_EQUAL_UINT64(1, list->size);
  TEST_ASSERT_EQUAL_INT(10, *(int *)doubly_linked_list_get(list, 0));
  destroy_doubly_linked_list_iterator(iterator);
}

void test_doubly_linked_list_remove_middle_element() {
  doubly_linked_list_add_last(list, &(int){10});
  doubly_linked_list_add_last(list, &(int){11});
  doubly_linked_list_add_last(list, &(int){12});
  struct DoublyLinkedListIterator *iterator =
      new_doubly_linked_list_iterator(list);
  doubly_linked_list_iterator_next(iterator);
  doubly_linked_list_iterator_next(iterator);
  doubly_linked_list_remove(iterator);
  TEST_ASSERT_EQUAL_UINT64(2, list->size);
  TEST_ASSERT_EQUAL_INT(10, *(int *)doubly_linked_list_get(list, 0));
  TEST_ASSERT_EQUAL_INT(12, *(int *)doubly_linked_list_get(list, 1));
  destroy_doubly_linked_list_iterator(iterator);
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_new_doubly_linked_list_should_init_the_list);
  RUN_TEST(test_doubly_linked_list_of_should_create_new_list_from_varargs);
  RUN_TEST(test_doubly_linked_list_set_should_update_the_value);
  RUN_TEST(test_doubly_linked_list_remove_last_should_remove_the_only_item);
  RUN_TEST(test_doubly_linked_list_remove_last_should_return_last_element);
  RUN_TEST(test_doubly_linked_list_remove_first_should_remove_the_only_item);
  RUN_TEST(test_doubly_linked_list_remove_first_should_return_first_element);
  RUN_TEST(
      test_doubly_linked_list_iterator_has_next_should_return_false_when_empty);
  RUN_TEST(test_doubly_linked_list_remove_should_remove_the_only_element);
  RUN_TEST(test_doubly_linked_list_remove_head_element);
  RUN_TEST(test_doubly_linked_list_remove_tail_element);
  RUN_TEST(test_doubly_linked_list_remove_middle_element);
  return UNITY_END();
}
