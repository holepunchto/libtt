#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <uv.h>

#include "../include/tt.h"

uv_loop_t *loop;

bool exit_called = false;
bool close_called = false;

tt_term_attributes_t running;
tt_term_attributes_t exited;
tt_term_attributes_t closed;

static void
on_close(tt_pty_t *handle) {
  close_called = true;

  int e = tt_pty_get_attributes(handle, &closed);
  assert(e == 0);
}

static void
on_process_exit(tt_pty_t *handle, int64_t exit_status, int term_signal) {
  exit_called = true;

  int e = tt_pty_get_attributes(handle, &exited);
  assert(e == 0);

  tt_pty_close(handle, on_close);
}

int
main() {
  int e;

  loop = uv_default_loop();

  tt_term_options_t term = {
    .width = 80,
    .height = 60,
  };

  tt_process_options_t process = {
    .file = "node",
    .args = (char *[]){"node", "test/fixtures/exit.mjs", NULL},
  };

  tt_pty_t pty;
  e = tt_pty_spawn(loop, &pty, &term, &process, on_process_exit);
  assert(e == 0);

  e = tt_pty_get_attributes(&pty, &running);
#if defined(_WIN32)
  assert(e == UV_ENOTSUP);
#else
  assert(e == 0);

  uv_run(loop, UV_RUN_DEFAULT);

  assert(exit_called);
  assert(close_called);

  assert(running.iflag == exited.iflag);
  assert(running.oflag == exited.oflag);
  assert(running.cflag == exited.cflag);
  assert(running.lflag == exited.lflag);

  assert(exited.iflag == closed.iflag);
  assert(exited.oflag == closed.oflag);
  assert(exited.cflag == closed.cflag);
  assert(exited.lflag == closed.lflag);
#endif

  return 0;
}
