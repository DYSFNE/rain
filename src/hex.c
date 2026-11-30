/*
 *  @file:          hex.c
 *  @description:   Implements fixed-width hexdecimal formatting.
 */

#include "hex.h"


#include <assert.h>


static const char hexdigits[] = "0123456789ABCDEF";


char *hex_write(char *dest, uint64_t value, int width) {
  assert(width >= 1 && width <= 16);

  for (int shift = (width - 1) * 4; shift >= 0; shift -= 4) {
    *dest++ = hexdigits[(value >> shift) & 0x0F];
  }
  return dest;
}
