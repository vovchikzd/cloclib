#ifndef CLOCLIB_DARRAY_TYPE_PRESERVE_HEADER__
#define CLOCLIB_DARRAY_TYPE_PRESERVE_HEADER__

#include <stdlib.h>

#include "common.h"

struct DArrayMeta {
  size_t len, cap;
};

// check for null before usage
#define darray_meta(ptr) ((struct DArrayMeta*)(ptr) - 1)

#define darray_free(ptr) free((ptr) == null ? null : darray_meta(ptr))

#define darray_len(ptr) ((ptr) == null ? 0 : darray_meta(ptr)->len)

#define darray_cap(ptr) ((ptr) == null ? 0 : darray_meta(ptr)->cap)

// we need at least one allocation to init our struct
// so init allocates space for one elem of *ptr type
// free old array if existed
#define darray_init(ptr) do {                                                   \
  struct DArrayMeta* meta = malloc(sizeof(struct DArrayMeta) + sizeof(*(ptr))); \
  if (meta != null) {                                                           \
    darray_free(ptr);                                                           \
    meta->len = 0, meta->cap = 1;                                               \
    (ptr) = (void*)(meta + 1);                                                  \
  }                                                                             \
} while (0)

#define darray_init_capacity(ptr, capacity) do {                                               \
  size_t new_capacity = (size_t)(capacity);                                                    \
  struct DArrayMeta* meta = malloc(sizeof(struct DArrayMeta) + sizeof(*(ptr)) * new_capacity); \
  if (meta != null) {                                                                          \
    darray_free(ptr);                                                                          \
    meta->len = 0, meta->cap = new_capacity;                                                   \
    (ptr) = (void*)(meta + 1);                                                                 \
  }                                                                                            \
} while (0)

#define darray_grow(ptr, capacity) do {                                                                             \
  size_t new_capacity = (size_t)(capacity);                                                                         \
  if (new_capacity > darray_cap(ptr)) {                                                                             \
    struct DArrayMeta* meta = realloc(darray_meta(ptr), sizeof(struct DArrayMeta) + sizeof(*(ptr)) * new_capacity); \
    if (meta != null) {                                                                                             \
      meta->cap = new_capacity;                                                                                     \
      (ptr) = (void*)(meta + 1);                                                                                    \
    }                                                                                                               \
  }                                                                                                                 \
} while (0)

#define darray_append(ptr, elem) do {      \
  if ((ptr) == null) darray_init(ptr);     \
  size_t len = darray_len(ptr);            \
  size_t cap = darray_cap(ptr);            \
  if (len >= cap) {                        \
    darray_grow(ptr, cap * 2);             \
  }                                        \
  (ptr)[(darray_meta(ptr)->len)++] = elem; \
} while (0)

#endif // CLOCLIB_DARRAY_TYPE_PRESERVE_HEADER__
