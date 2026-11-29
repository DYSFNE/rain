/*
 *  @file:          hex_dump.h
 *  @description:   Defines the interface for hexadecimal dumping
 *                  of input streams.
 */

#ifndef RAIN_HEX_DUMP_H
#define RAIN_HEX_DUMP_H

#include <stdio.h>


/*
 *  @function:      hexdump()
 *  @src:           Readable input stream.
 *  @dest:          Writable output stream.
 *  @return:        Zero on success, -1 on failure.
 *
 *  Writes a hexadecimal representation of the input stream
 *  beginning at its current position. Displayed offsets are
 *  relative to the beginning of this operation.
 *
 *  @precondition:
 *                  Both streams must be valid and must not
 *                  interfere with one another. The input stream
 *                  must be opened in binary mode on platforms
 *                  that distinguish binary and text input.
 *
 *  @postcondition:
 *                  On success, all input has been processed and
 *                  the output has been passed to the standard
 *                  I/O library. Neither stream is closed or
 *                  explicitly flushed.
 *
 *                  On failure, partial output may have been
 *                  produced.
 */
int hexdump(FILE *src, FILE *dest);

#endif /* RAIN_HEX_DUMP_H */
