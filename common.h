#ifndef CLOCLIB_COMMON_DECLARATIONS_
#define CLOCLIB_COMMON_DECLARATIONS_

#include <iso646.h>
#include <stdint.h>

typedef int8_t i8;
typedef int16_t i16;
typedef int32_t i32;
typedef int64_t i64;

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

typedef float f32;
typedef double f64;
// typedef long double f128;

#ifndef null
#define null NULL
#endif

#define KiB(n) (((size_t)(n)) << 10)
#define MiB(n) (((size_t)(n)) << 20)
#define GiB(n) (((size_t)(n)) << 30)

#define swap(a, b, size)                       \
  do {                                         \
    size_t __size = (size_t)(size);            \
    char *__a = (char*)(a), *__b = (char*)(b); \
    do {                                       \
      char __tmp = *__a;                       \
      *__a++ = *__b;                           \
      *__b++ = __tmp;                          \
    } while (--__size > 0);                    \
  } while (0)

#endif  // CLOCLIB_COMMON_DECLARATIONS_
