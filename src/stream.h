/*
 *  @file:          stream.h
 *  @description:   Interface for buffered stream processing.
 */


#ifndef RAIN_STREAM_H
#define RAIN_STREAM_H


#include <stddef.h>
#include <stdint.h>


/* Buffer capacities, in bytes. */
enum {
  STREAM_IN_BUF_SIZE = 128,
  STREAM_OUT_BUF_SIZE = 128,
  STREAM_WIN_BUF_SIZE = 128,
};


typedef enum {
  RAIN_EOF_OFF,
  RAIN_EOF_ON
} rain_eof;


typedef enum {
  STREAM_ERROR,
  STREAM_NEED_INPUT,
  STREAM_NEED_OUTPUT,
  STREAM_PROCEED,
  STREAM_DONE
} stream_status;


/*
 * Both limits must be positive. in_min must fit within the internal
 * window; out_min must fit within a fresh output buffer and cover
 * the largest output requirement of a single processing operation.
 */
typedef struct stream_limits_s {
  size_t in_min;  /* minimum input lookahead */
  size_t out_min; /* minimum writable output capacity */
} stream_limits;


/*
 * Pending input consists of the unprocessed window bytes followed
 * by the unconsumed external input. The window permits processing
 * units to span external input buffer boundaries.
 *
 * The window must satisfy:
 *
 *   pos_window <= sizeof(window)
 *   avail_window <= sizeof(window) - pos_window
 *
 * The caller owns the external buffers and must keep their remaining
 * regions valid for the corresponding availability counts. External
 * input must not overlap the window.
 */
typedef struct {
  stream_limits limits;

  unsigned char window[STREAM_WIN_BUF_SIZE];

  size_t pos_window;     /* index of next unprocessed window byte */
  size_t avail_window;   /* unprocessed window bytes */
  size_t avail_in;       /* unconsumed external input bytes */
  size_t avail_out;      /* remaining output capacity */

  unsigned char *pos_in; /* next unread input byte */
  char *pos_out;         /* next writable output byte */

  uint64_t offset;       /* cumulative committed input bytes, modulo 2^64 */
} stream_state;


/*
 * Advances the input and output cursors after successful processing.
 * No bytes are copied; the caller must have already produced the output.
 *
 * consumed must not exceed avail_window, nor produced exceed avail_out.
 * pos_out must permit pointer advancement even when produced is zero.
 */
void stream_commit(stream_state *state, size_t consumed, size_t produced);


/*
 * Compacts retained window bytes and appends as much external input as
 * capacity permits, preserving byte order. The offset and output state
 * are unchanged. pos_in may be null when avail_in is zero.
 *
 * On return:
 *
 *   state->pos_window == 0
 *   state->avail_in == 0 ||
 *       state->avail_window == sizeof(state->window)
 */
void stream_refill(stream_state *state);


/*
 * Determines whether processing can continue, refilling the window if
 * necessary. Requires valid stream invariants and processing limits.
 * final must be RAIN_EOF_OFF or RAIN_EOF_ON. Once EOF is indicated,
 * no new input may be supplied, although pending input may remain.
 *
 * STREAM_PROCEED: A nonempty window and at least out_min writable bytes.
 *                 At least in_min input bytes are available unless at EOF.
 * STREAM_NEED_INPUT: Insufficient lookahead before EOF; avail_in is zero,
 *                    so the external input buffer may be replaced.
 * STREAM_NEED_OUTPUT: avail_out is below out_min; drain or replace the
 *                     output buffer before resuming.
 * STREAM_DONE: EOF with no pending input. Output may remain to be drained.
 */
stream_status stream_process_state(stream_state *state, rain_eof final);


#endif /* RAIN_STREAM_H */
