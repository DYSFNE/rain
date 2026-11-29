/*
 *  @file:          stream.h
 *  @description:   Defines the common interface for buffered stream
 *                  processing, including stream state, processing
 *                  limits, and input and output management.
 */


#ifndef RAIN_STREAM_H
#define RAIN_STREAM_H


#include <stddef.h>
#include <stdint.h>


/*
 *  Stream buffer capacities, expressed in bytes.
 *
 *  STREAM_MAX_LINE and STREAM_UTF8_MAX are retained for the
 *  codepoint implementation until its limits are generalized.
 */
enum {
  STREAM_IN_BUF_SIZE = 128,
  STREAM_OUT_BUF_SIZE = 128,
  STREAM_WIN_BUF_SIZE = 128,
};


/* Indicates whether the end of the input stream has been reached. */
typedef enum {
  RAIN_EOF_OFF,
  RAIN_EOF_ON
} rain_eof;


/* Indicates the result of a stream processing operation. */
typedef enum {
  STREAM_ERROR,       /* processing failed */
  STREAM_NEED_INPUT,  /* additional input is required */
  STREAM_NEED_OUTPUT, /* additional output capacity is required */
  STREAM_PROCEED,     /* processing may continue */
  STREAM_DONE         /* all input has been processed */
} stream_status;


/*
 *  Minimum buffer requirements for a single processing operation.
 *
 *  Both limits must be positive and must not exceed the capacities
 *  of their corresponding buffers.
 */
typedef struct stream_limits_s {
  size_t in_min;  /* minimum input lookahead */
  size_t out_min; /* minimum writable output capacity */
} stream_limits;


/*
 *  Maintains the state of a buffered stream processing operation.
 *
 *  Unprocessed input is retained in the internal window, allowing
 *  processing units to span external input buffer boundaries.
 *
 *  The stream offset identifies the next unprocessed input byte
 *  and advances only when input consumption is committed.
 *
 *  @invariant:
 *                  pos_window <= sizeof(window)
 *                  avail_window <= sizeof(window) - pos_window
 *
 *                  pos_in identifies the next unread input byte
 *                  when avail_in is nonzero.
 *
 *                  pos_out identifies the next output position,
 *                  with avail_out bytes of writable capacity.
 */
typedef struct {
  stream_limits limits;

  unsigned char window[STREAM_WIN_BUF_SIZE]; /* internal decoder buffer */

  size_t pos_window;                         /* next unprocessed byte */
  size_t avail_window;                       /* unprocessed window bytes */
  size_t avail_in;                           /* unconsumed input bytes */
  size_t avail_out;                          /* available output capacity */

  unsigned char *pos_in;                     /* next unread input byte */
  char *pos_out;                             /* next writable output byte */

  uint64_t offset;                           /* input stream byte offset */
} stream_state;


/*
 *  @function:      stream_commit()
 *  @state:         Stream state to update.
 *  @consumed:      Number of window bytes consumed.
 *  @produced:      Number of output bytes produced.
 *  @return:        None.
 *
 *  Commits input consumption and output production following a
 *  successful processing operation.
 *
 *  @precondition:
 *                  consumed <= state->avail_window
 *                  produced >= 0
 *                  produced <= state->avail_out
 *
 *                  The output pointer must be valid for the
 *                  corresponding advancement.
 *
 *  @postcondition:
 *                  The window position and stream offset are advanced
 *                  by consumed. The output position is advanced by
 *                  produced. The corresponding availability counts
 *                  are reduced accordingly.
 */
void stream_commit(stream_state *state, size_t consumed, size_t produced);


/*
 *  @function:      stream_refill()
 *  @state:         Stream state containing available input.
 *  @return:        None.
 *
 *  Transfers available input into the internal window while
 *  preserving previously buffered, unprocessed bytes.
 *
 *  @precondition:
 *                  The window must satisfy its state invariants.
 *                  Available external input must reference a valid
 *                  region that does not overlap the window.
 *
 *  @postcondition:
 *                  state->pos_window == 0
 *
 *                  state->avail_in == 0 ||
 *                  state->avail_window == sizeof(state->window)
 *
 *                  The order of unprocessed input is preserved.
 *                  The stream offset and output state are unchanged.
 */
void stream_refill(stream_state *state);


/*
 *  @function:      stream_process_state()
 *  @state:         Stream state to evaluate.
 *  @final:         Indicates whether EOF has been reached.
 *  @return:        STREAM_PROCEED if processing may continue.
 *                  STREAM_NEED_INPUT if additional input is required.
 *                  STREAM_NEED_OUTPUT if output capacity is insufficient.
 *                  STREAM_DONE if all input has been processed.
 *
 *  Determines whether sufficient input and output capacity exist
 *  for the next processing operation. Refills the internal window
 *  when necessary.
 *
 *  @precondition:
 *                  The stream must satisfy its state invariants.
 *                  The processing limits must be valid.
 *                  The EOF indicator must be RAIN_EOF_OFF or RAIN_EOF_ON.
 *
 *                  Once EOF has been indicated, no additional input
 *                  may be supplied.
 *
 *  @postcondition:
 *                  STREAM_PROCEED:
 *                    The window is nonempty and sufficient output
 *                    capacity is available. The minimum input
 *                    requirement is satisfied unless EOF is reached.
 *
 *                  STREAM_NEED_INPUT:
 *                    All external input has been transferred into
 *                    the window, the minimum input requirement is
 *                    unsatisfied, and EOF has not been reached.
 *
 *                  STREAM_NEED_OUTPUT:
 *                    Available output capacity is below the minimum
 *                    output requirement.
 *
 *                  STREAM_DONE:
 *                    EOF has been reached and no unprocessed input
 *                    remains in either input buffer.
 */
stream_status stream_process_state(stream_state *state, rain_eof final);


#endif /* RAIN_STREAM_H */
