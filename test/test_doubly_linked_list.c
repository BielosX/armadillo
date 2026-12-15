#include "doubly_linked_list.h"
#include "unity_internals.h"
#include <unity.h>

void setUp() {}
void tearDown() {}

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

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_new_doubly_linked_list_should_init_the_list);
  RUN_TEST(test_doubly_linked_list_of_should_create_new_list_from_varargs);
  return UNITY_END();
}
