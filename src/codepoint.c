/*
 *  @file:          codepoint.c
 *  @description:   Prints UTF-8 code points with their input byte offsets.
 *                  Malformed input is reported one byte at a time.
 */


#include "codepoint.h"
#include "stream.h"
#include "utf8.h"


#include <assert.h>
#include <inttypes.h>
#include <stdbool.h>
#include <string.h>


#include <stddef.h>
#include <stdint.h>
#include <stdio.h>


static cp_result cp_make_valid(uint64_t offset, uint32_t cp, size_t length) {
  cp_result result = {.type = CP_VALID,
                      .offset = offset,
                      .length = length,
                      .value.codepoint = cp};

  return result;
}


static cp_result cp_make_invalid(uint64_t offset, unsigned char byte) {
  cp_result result = {
      .type = CP_INVALID, .offset = offset, .length = 1, .value.byte = byte};

  return result;
}


/*
 * Formats a line with snprintf() semantics: teh returned length exludes
 * the terminating null byte and may exceed the available capacity
 */
static int cp_format(char *dest, size_t size, const cp_result *result) {
  int n;

  /* TODO: Pass control of the hexadecimal offset size to the user. */
  switch (result->type) {
  case CP_VALID:
    n = snprintf(dest, size, "0x%016" PRIX64 "  U+%04" PRIX32 "\n",
                 result->offset, result->value.codepoint);
    break;
  case CP_INVALID:
    n = snprintf(dest, size, "0x%016" PRIX64 "  Invalid byte 0x%02X\n",
                 result->offset, (unsigned int)result->value.byte);
    break;
  }

  return n;
}


/*
 * Process complete sequences until more input or output space is needed.
 * At EOF, a partial sequence is treated as malformed input.
 */
static stream_status cp_process(stream_state *state, rain_eof final) {
  for (;;) {
    stream_status status = stream_process_state(state, final);

    if (status != STREAM_PROCEED)
      return status;

    size_t written;
    size_t consumed = 1;
    size_t length = utf8_lead_len(state->window[state->pos_window]);
    bool valid = true;
    cp_result result;

    /*
     * stream_process_state guarantees four bytes of lookahead
     * except at EOF. A short sequence here is therefore malformed.
     */
    if (length == 0 || state->avail_window < length ||
        (utf8_is_valid_seq(state->window + state->pos_window, length)) == 0)
      valid = false;

    if (valid) {
      uint32_t cp;

      if (utf8_decode(state->window + state->pos_window, length, &cp) < 0)
        return STREAM_ERROR;

      result = cp_make_valid(state->offset, cp, length);
      consumed = length;
    } else {
      /*
       * Reconsider subsequent bytes independently; one may begin
       * a valid sequence
       */
      result = cp_make_invalid(state->offset, state->window[state->pos_window]);
    }

    written = cp_format(state->pos_out, state->avail_out, &result);

    /* Reserve space for snprintf()'s terminator. */
    if (written >= state->avail_out)
      return STREAM_ERROR;

    /* Advance only after a complete output line fits */
    stream_commit(state, consumed, written);
  }
}


int codepoint(FILE *src, FILE *dest) {
  unsigned char in[STREAM_IN_BUF_SIZE];
  char out[STREAM_OUT_BUF_SIZE];

  stream_state state = {
      .limits = {.in_min = CP_UTF8_MAX, .out_min = CP_MAX_LINE},
      .pos_out = out,
      .avail_out = sizeof(out)};

  /*
   * STREAM_NEED_INPUT guarantees that the external input is exhausted.
   * Any unprocessed bytes remain in the window across refills.
   */
  for (;;) {
    state.avail_in = fread(in, 1, sizeof(in), src);

    if (ferror(src))
      return -1;

    rain_eof eof = feof(src) ? RAIN_EOF_ON : RAIN_EOF_OFF;

    state.pos_in = in;

    for (;;) {
      int status = cp_process(&state, eof);

      switch (status) {
      case STREAM_NEED_INPUT:
        break;

      case STREAM_NEED_OUTPUT:
      case STREAM_DONE: {
        size_t to_write = sizeof(out) - state.avail_out;
        if (to_write != 0 && fwrite(out, 1, to_write, dest) != to_write)
          return -1;

        if (status == STREAM_DONE)
          return 0;

        state.pos_out = out;
        state.avail_out = sizeof(out);
        continue;
      }

      case STREAM_ERROR:
      default:
        return -1;
      }
      break;
    }
  }
}
