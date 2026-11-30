/*
 *  @file:          utf8.h
 *  @description:   Interface for UTF-8 classification, validation,
 *                  and decoding (RFC 3629).
 */


#ifndef RAIN_UTF8_H
#define RAIN_UTF8_H


#include <stddef.h>
#include <stdint.h>


/*
 * Returns the sequence length implied by lead (1-4), or 0 if lead
 * cannot begin a valid UTF-8 sequence. Does not validate subsequent
 * bytes.
 */
extern size_t utf8_lead_len(unsigned char lead);


/*
 * Returns 1 if buf contains exactly one valid UTF-8 sequence of len
 * bytes, or 0 otherwise. Rejects overlong encodings, surrogate code
 * points, and values above U+10FFFF.
 *
 * For lengths 1-4, buf must provide at least len readable bytes.
 * Other lengths are rejected without accessing buf.
 */
extern int utf8_is_valid_seq(const unsigned char *buf, size_t len);


/*
 * Validates and decodes one complete UTF-8 sequence under the same
 * input requirements as utf8_is_valid_seq(). cp must point to a
 * writable uint32_t object.
 *
 * Returns 0 on success, storing the Unicode scalar value in *cp,
 * or -1 on invalid input, leaving *cp unchanged.
 */
extern int utf8_decode(const unsigned char *buf, size_t len, uint32_t *cp);


#endif /* RAIN_UTF8_H */
