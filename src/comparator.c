#include "comparator.h"
#include "unused.h"

bool same_address_comparator(void *left, void *right, void *context) {
  UNUSED(context);
  return left == right;
}
