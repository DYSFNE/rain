/*
 *  @file:          hexdump.c
 *  @description:   Implements hexadecimal dumping of input streams.
 */


#include "hex.h"
#include "stream.h"


#include <assert.h>
#include <stdint.h>
#include <stdio.h>


/*
 * Each line contains an offset, a colon, three characters per byte,
 * an additional space at the beginning of each group, and a newline.
 * No space is reserved for a null terminator.
 */
// TODO: Move to hd_internal.h
enum {
  HD_BYTES_PER_LINE = 16,
  HD_GROUP_SIZE = 4,
  HD_OFFSET_WIDTH = 8,
  HD_MAX_LINE = HD_OFFSET_WIDTH + 1 + HD_BYTES_PER_LINE * 3 +
                (HD_BYTES_PER_LINE + HD_GROUP_SIZE - 1) / HD_GROUP_SIZE + 1
};


_Static_assert(STREAM_WIN_BUF_SIZE >= HD_BYTES_PER_LINE,
               "Insufficient window capacity");

_Static_assert(STREAM_OUT_BUF_SIZE >= HD_MAX_LINE,
               "Insufficient output capacity");


/*
 * Formats one line of hexadecimal output into dest, which must
 * provide at least HD_MAX_LINE writable bytes. Count must be
 * between 1 and HD_BYTES_PER_LINE, and the input and output
 * regions must not overlap.
 *
 * Only the least significant HD_OFFSET_WIDTH hexadecimal digits
 * of offset are written.
 *
 * Returns the number of bytes written, without null termination.
 */
static size_t hd_format(char *dest, const unsigned char *src, size_t count,
                        uint64_t offset) {
  char *p = dest;

  assert(count > 0 && count <= HD_BYTES_PER_LINE);

  p = hex_write(p, offset, HD_OFFSET_WIDTH);
  *p++ = ':';

  for (size_t i = 0; i < count; i++) {
    *p++ = ' ';

    if (i % HD_GROUP_SIZE == 0)
      *p++ = ' ';

    p = hex_write(p, src[i], 2);
  }

  *p++ = '\n';

  return (size_t)(p - dest);
}


/*
 * Processes complete lines until more input or output space is
 * required, or all input has been consumed. A partial line is
 * permitted only at EOF.
 */
static stream_status hd_process(stream_state *state, rain_eof final) {
  for (;;) {
    stream_status status = stream_process_state(state, final);

    if (status != STREAM_PROCEED)
      return status;

    size_t count = (state->avail_window >= HD_BYTES_PER_LINE)
                       ? HD_BYTES_PER_LINE
                       : state->avail_window;

    assert(state->avail_out >= HD_MAX_LINE);

    size_t written =
        hd_format(state->pos_out, state->window + state->pos_window, count,
                  state->offset);

    assert(written <= state->avail_out);

    stream_commit(state, count, written);
  }
}


/*
 *  @function:      hexdump()
 *  @src:           Input stream.
 *  @dest:          Output stream.
 *  @return:        Zero on success, -1 on failure.
 *
 *  @implementation:
 *                  Supplies input and output buffers to the stream
 *                  processor. Accumulated output is written when
 *                  additional output capacity is required or when
 *                  processing has completed.
 */
int hexdump(FILE *src, FILE *dest) {
  unsigned char in[STREAM_IN_BUF_SIZE];
  char out[STREAM_OUT_BUF_SIZE];

  stream_state state = {
      .limits = {.in_min = HD_BYTES_PER_LINE, .out_min = HD_MAX_LINE},
      .pos_out = out,
      .avail_out = sizeof(out)};


  /*
   * STREAM_NEED_INPUT guarantees that the external input buffer
   * has been consumed. Unprocessed bytes are retained in the window.
   */
  for (;;) {
    state.avail_in = fread(in, 1, sizeof(in), src);

    if (ferror(src))
      return -1;

    rain_eof eof = feof(src) ? RAIN_EOF_ON : RAIN_EOF_OFF;

    state.pos_in = in;

    for (;;) {
      stream_status status = hd_process(&state, eof);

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
