/*
 *  @file:          hex_dump.h
 *  @description:   Interface for hexadecimal dumping of input streams.
 */


#ifndef RAIN_HEX_DUMP_H
#define RAIN_HEX_DUMP_H


#include <stdio.h>


/*
 * Writes a hexadecimal dump of src to dest, with 16 bytes per line
 * arranged in groups of four. The final line may contain fewer bytes.
 *
 * Offsets are relative to the initial input position and are
 * displayed using eight hexadecimal digits. Offsets exceeding
 * 32 bits are truncated to their least significant digits.
 *
 * Both streams must be valid and must not interfere with one
 * another. The input stream must be opened in binary mode on
 * platforms that distinguish binary and text input.
 *
 * Returns 0 on success or -1 on failure. Partial output may remain
 * on failure. Neither stream is closed or explicitly flushed.
 */
int hexdump(FILE *src, FILE *dest);


#endif /* RAIN_HEX_DUMP_H */
