#ifndef DARRAY_HEADER__
#define DARRAY_HEADER__

#include <stdbool.h>
#include <stddef.h>

#include "common.h"

struct DArray {
  size_t len, cap, bytes;
  void* buf;
};

#define darray_init(b) (struct DArray) {                \
  .len = 0, .cap = 0, .bytes = (size_t)(b), .buf = null \
}

struct DArray darray_init_capacity(size_t capacity, size_t bytes);
void darray_free(struct DArray * const darr);
bool darray_grow(struct DArray * const darr, size_t capacity);
bool darray_append(struct DArray * const darr, void* elem);

#ifdef DARRAY_IMPLEMENTATION

#include <stdlib.h>
#include <string.h>

struct DArray darray_init_capacity(size_t capacity, size_t bytes) {
  struct DArray darr = darray_init(bytes);
  void* buf = malloc(capacity * bytes);
  if (buf != null) darr.cap = capacity, darr.bytes = bytes, darr.buf = buf;
  return darr;
}

void darray_free(struct DArray * const darr) {
  free(darr->buf);
  darr->len = 0, darr->cap = 0
    , darr->bytes = 0, darr->buf = null;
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


#endif // DARRAY_IMPLEMENTATION

#endif // DARRAY_HEADER__
