#ifndef __HASH_CODE_H__
#define __HASH_CODE_H__

#include <stdint.h>
#include <stdlib.h>

typedef uint64_t HashCode;
typedef HashCode (*HashCodeFunc)(const void *value, size_t size);

HashCode default_hash_code(const void *value, size_t size);

#endif
