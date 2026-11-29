/*
 *  @file:          stream.c
 *  @description:   Implements common stream processing operations,
 *                  including window management, state determination,
 *                  and input and output advancement
 */


#include "stream.h"


#include <assert.h>
#include <string.h>


/*
 *  @function:      stream_commit()
 *  @state:         Stream state to update.
 *  @consumed:      Number of window bytes consumed.
 *  @produced:      Number of output bytes produced.
 *  @return:        None
 *
 *  @implementation:
 *                  Advances input and output positions and reduces
 *                  their corresponding availability counts. The
 *                  absolute stream offset advances independently
 *                  of the internal window position.
 */
void stream_commit(stream_state *state, size_t consumed, size_t produced) {
  assert(consumed <= state->avail_window);
  assert(produced <= state->avail_out);

  state->pos_window += consumed;
  state->avail_window -= consumed;
  state->offset += consumed;

  state->pos_out += produced;
  state->avail_out -= produced;
}


/*
 *  @function:      stream_refill()
 *  @state:         Stream state containing available input.
 *  @return:        None.
 *
 *  @implementation:
 *                  Compacts retained bytes to the beginning of the
 *                  internal window before appending available input.
 *                  The copy is bounded by both the remaining window
 *                  capacity and the available external input.
 */
void stream_refill(stream_state *state) {
  size_t win_space; /* available window capacity */
  size_t copy_len;  /* number of input bytes to transfer */

  /* Compact retained bytes only when necessary */
  if (state->pos_window != 0 && state->avail_window != 0) {
    memmove(state->window, state->window + state->pos_window,
            state->avail_window);
  }

  state->pos_window = 0;

  win_space = sizeof(state->window) - state->avail_window;
  copy_len = (state->avail_in > win_space) ? win_space : state->avail_in;

  /* Avoid accessing the external input pointer when no copy is required */
  if (copy_len == 0)
    return;

  memcpy(state->window + state->avail_window, state->pos_in, copy_len);

  state->avail_in -= copy_len;
  state->pos_in += copy_len;
  state->avail_window += copy_len;
}


/*
 *  @function:      stream_process_state()
 *  @state:         Stream state to evaluate.
 *  @final:         Indicated whether EOF has been reached.
 *  @return:        Resulting stream processing status.
 *
 *  @implementation:
 *                  Evaluates input and out availability before
 *                  refilling the internal window. Existing buffered
 *                  input is processed without refilling whenever
 *                  possible. At EOF, remaining input is made
 *                  available regardless of the minimum lookahead.
 */

stream_status stream_process_state(stream_state *state, rain_eof final) {
  /* Proceed without refilling when both requirements are satisfied. */
  if (state->avail_window >= state->limits.in_min &&
      state->avail_out >= state->limits.out_min)
    return STREAM_PROCEED;

  /* Terminate once all input has been consumed at EOF. */
  if (state->avail_window == 0 && state->avail_in == 0 && final == RAIN_EOF_ON)
    return STREAM_DONE;

  /* Require sufficient output capacity before processing. */
  if (state->avail_out < state->limits.out_min)
    return STREAM_NEED_OUTPUT;

  /* Transfer available input into the internal window */
  if (state->avail_in > 0)
    stream_refill(state);

  if (state->avail_window >= state->limits.in_min)
    return STREAM_PROCEED;

  /* Request additional input when more lookahead is required. */
  if (final == RAIN_EOF_OFF)
    return STREAM_NEED_INPUT;

  /* Permit processing of a partial window at EOF */
  return STREAM_PROCEED;
}
