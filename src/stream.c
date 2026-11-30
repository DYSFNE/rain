/*
 *  @file:          stream.c
 *  @description:   Implements buffered stream management.
 */


#include "stream.h"


#include <assert.h>
#include <string.h>


void stream_commit(stream_state *state, size_t consumed, size_t produced) {
  assert(consumed <= state->avail_window);
  assert(produced <= state->avail_out);

  state->pos_window += consumed;
  state->avail_window -= consumed;
  state->offset += consumed;

  state->pos_out += produced;
  state->avail_out -= produced;
}


void stream_refill(stream_state *state) {
  size_t win_space;
  size_t copy_len;

  if (state->pos_window != 0 && state->avail_window != 0) {
    memmove(state->window, state->window + state->pos_window,
            state->avail_window);
  }

  state->pos_window = 0;

  win_space = sizeof(state->window) - state->avail_window;
  copy_len = (state->avail_in > win_space) ? win_space : state->avail_in;

  /* pos_in may be null when avail_in is zero. */
  if (copy_len == 0)
    return;

  memcpy(state->window + state->avail_window, state->pos_in, copy_len);

  state->avail_in -= copy_len;
  state->pos_in += copy_len;
  state->avail_window += copy_len;
}


stream_status stream_process_state(stream_state *state, rain_eof final) {
  /* Use retained input before attempting another refill. */
  if (state->avail_window >= state->limits.in_min &&
      state->avail_out >= state->limits.out_min)
    return STREAM_PROCEED;

  if (state->avail_window == 0 && state->avail_in == 0 && final == RAIN_EOF_ON)
    return STREAM_DONE;

  if (state->avail_out < state->limits.out_min)
    return STREAM_NEED_OUTPUT;

  if (state->avail_in > 0)
    stream_refill(state);

  if (state->avail_window >= state->limits.in_min)
    return STREAM_PROCEED;

  /* A full window meets in_min, so external input is now exhausted. */
  if (final == RAIN_EOF_OFF)
    return STREAM_NEED_INPUT;

  /* At EOF, the processor must handle any partial processing unit. */
  return STREAM_PROCEED;
}
