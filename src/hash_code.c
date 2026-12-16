#include "hash_code.h"
#include <xxhash.h>

HashCode default_hash_code(const void *value, size_t size) {
  return XXH3_64bits(value, size);
}
