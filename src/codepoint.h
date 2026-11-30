/*
 *  @file:          codepoint.h
 *  @description:   Interface for inspecting UTF-8 input streams.
 */


#ifndef RAIN_CODEPOINT_H
#define RAIN_CODEPOINT_H


#include <stdio.h>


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
