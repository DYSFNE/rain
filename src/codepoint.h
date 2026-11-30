/*
 *  @file:          codepoint.h
 *  @description:   Interface for inspecting UTF-8 input streams.
 */


#ifndef RAIN_CODEPOINT_H
#define RAIN_CODEPOINT_H


#include "stream.h"


#include <stddef.h>
#include <stdint.h>
#include <stdio.h>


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


/*
 * Reads src as UTF-8 and writes each decoded code point with its
 * byte offset to dest. Malformed input is reported one byte at
 * a time without terminating processing.
 *
 * Offsets are relative to the initial input position. The input
 * stream must be opened in binary mode on platforms that
 * distinguish binary and text input.
 *
 * Returns 0 on success or -1 on a read, write, or processing
 * error. Partial output may remain on failure. Neither stream
 * is closed or explicitly flushed.
 */
int codepoint(FILE *src, FILE *dest);


#endif /* RAIN_CODEPOINT_H */
