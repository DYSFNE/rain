#ifndef RAIN_CP_INTERNAL_H
#define RAIN_CP_INTERNAL_H


#include <stdint.h>


enum {
  CP_MAX_LINE = 40, /* includes the null terminator */
  CP_UTF8_MAX = 4,
};


typedef enum {
  CP_VALID,
  CP_INVALID
} cp_result_type;


/*
 * Represents either a decoded Unicode scalar value or a single
 * invalid input byte. The offset identifies the first byte of
 * the result relative to the beginning of the input stream.
 *
 * For CP_VALID, length is the encoded sequence length (1-4 bytes).
 * For CP_INVALID, length is always one.
 */
typedef struct {
  cp_result_type type;
  uint64_t offset;
  size_t length;

  union {
    uint32_t codepoint; /* CP_VALID */
    unsigned char byte; /* CP_INVALID */
  } value;
} cp_result;


#endif /* RAIN_CP_INTERNAL_H */
