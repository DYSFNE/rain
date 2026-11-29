/*
 *  @file:          hex.h
 *  @description:   Interface for fixed-width hexadecimal formatting.
 */


#ifndef RAIN_HEX_H
#define RAIN_HEX_H


#include <stdint.h>


/*
 *  @function:      hex_write()
 *  @description:   Writes an unsigned integer as a fixed-width
 *                  sequence of uppercase hexadecimal digits.
 *
 *  @dst:           Destination buffer.
 *  @value:         Unsigned integer to format.
 *  @width:         Number of hexadecimal digits to write.
 *  @return:        Pointer to the position following the last
 *                  byte written.
 *
 *  @precondition:
 *                  Width must be between 1 and 16 inclusive.
 *                  The destination must provide at least width
 *                  bytes of writable capacity.
 *
 *  @postcondition:
 *                  Exactly width bytes are written. Values requiring
 *                  fewer digits are padded with leading zeros.
 *                  Values requiring more digits are truncated to
 *                  their least significant digits.
 *
 *                  The output is not null-terminated.
 */
extern char *hex_write(char *dst, uint64_t value, int width);

#endif /* RAIN_HEX_H */
