#ifndef CLOCLIB_DARRAY_HEADER__
#define CLOCLIB_DARRAY_HEADER__

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "common.h"

struct DArray {
  size_t len, cap, bytes;
  void* buf;
};

#define darray_init(b) (struct DArray) {                \
  .len = 0, .cap = 0, .bytes = (size_t)(b), .buf = null \
}

#define darray_free(darr) do {\
  free((darr).buf); \
  (darr).len = 0, (darr).cap = 0, (darr).bytes = 0, (darr).buf = null; \
} while (0)

struct DArray darray_init_capacity(size_t capacity, size_t bytes);
bool darray_grow(struct DArray * const darr, size_t capacity);
bool darray_append(struct DArray * const darr, void* elem);
void* darray_pop(struct DArray * const arr);
bool darray_set(struct DArray * const arr, size_t ind, void* elem);

#endif // CLOCLIB_DARRAY_HEADER__

#ifdef DARRAY_IMPLEMENTATION

struct DArray darray_init_capacity(size_t capacity, size_t bytes) {
  struct DArray darr = darray_init(bytes);
  void* buf = malloc(capacity * bytes);
  if (buf != null) darr.cap = capacity, darr.bytes = bytes, darr.buf = buf;
  return darr;
}

bool darray_grow(struct DArray * const darr, size_t capacity) {
  if (capacity < darr->cap) return false;
  if (capacity == darr->cap) return true;

  void* new_buf = realloc(darr->buf, darr->bytes * capacity);
  if (new_buf == null) return false;

  darr->cap = capacity, darr->buf = new_buf;
  return true;
}

bool darray_append(struct DArray * const darr, void* elem) {
  if ((darr->buf == null or darr->cap == 0 or darr->len >= darr->cap)
      and not darray_grow(darr, darr->cap == 0 ? 1 : darr->cap * 2))
    return false;

  void* addr = ((char*)(darr->buf)) + ((darr->len)++ * darr->bytes);
  memcpy(addr, elem, darr->bytes);
  return true;
}

void* darray_pop(struct DArray * const arr) {
  if (arr->len == 0) return null;

  return (void*)(((char*)arr->buf) + arr->bytes * (--arr->len));
}

bool darray_set(struct DArray * const arr, size_t ind, void* elem) {
  if (ind >= arr->len) return false;

  memcpy(((char*)arr->buf) + arr->bytes * ind, elem, arr->bytes);
  return true;
}


#endif // DARRAY_IMPLEMENTATION
