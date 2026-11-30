/*
 *  @file:          hex.h
 *  @description:   Interface for fixed-width hexadecimal formatting.
 */


#ifndef RAIN_HEX_H
#define RAIN_HEX_H


#include <stdint.h>


/*
 * Writes exactly width uppercase hexadecimal digits to dst, padding
 * with leading zeros or discarding excess high-order digits.
 *
 * Width must be between 1 and 16, inclusive, and dst must provide
 * at least width writable bytes. No null terminator is written.
 *
 * Returns a pointer immediately following the last digit written.
 */
extern char *hex_write(char *dst, uint64_t value, int width);


#endif /* RAIN_HEX_H */
