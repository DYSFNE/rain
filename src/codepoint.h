/*
 *  @file:          codepoint.h
 *  @description:   Public interface for printing Unicode code points and
 *                  reporting invalid UTF-8 input bytes.
 */


#ifndef RAIN_CODEPOINT_H
#define RAIN_CODEPOINT_H


#include "stream.h"


#include <stddef.h>
#include <stdint.h>
#include <stdio.h>


/* UTF-8 processing limits, in bytes. */
enum {
  CP_MAX_LINE = 40, /* includes the null terminator */
  CP_UTF8_MAX = 4,
};


/* Types of results produced by the code point decoder. */
typedef enum {
  CP_VALID,
  CP_INVALID
} cp_result_type;


/*
 * Result of processing one valid code point or invalid input byte.
 *
 * The type member determines which union member is active.
 */
typedef struct {
  cp_result_type type;  /* selects the active union member */
  uint64_t offset;      /* byte offset in the input stream */
  size_t length;        /* number of input bytes represented */

  union {
    uint32_t codepoint; /* decoded Unicode code point */
    unsigned char byte; /* invalid input byte */
  } value;
} cp_result;


/*
 *  @function:      codepoint()
 *  @description:   Reads input as UTF-8 and prints Unicode code points
 *                  with their byte offsets. Invalid bytes are reported
 *                  without terminating processing.
 *
 *  @src:           Readable input stream.
 *  @dest:          Writable output stream.
 *
 *  @return:        0 on success, or -1 on a read, write, or processing
 *                  error.
 */
int codepoint(FILE *src, FILE *dest);


#endif /* RAIN_CODEPOINT_H */
