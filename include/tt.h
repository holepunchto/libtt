#ifndef TT_H
#define TT_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <uv.h>

#if defined(_WIN32)
#if defined(TT_BUILDING)
#define TT_EXPORT __declspec(dllexport)
#elif defined(TT_SHARED)
#define TT_EXPORT __declspec(dllimport)
#else
#define TT_EXPORT
#endif
#elif defined(__GNUC__)
#define TT_EXPORT __attribute__((visibility("default")))
#else
#define TT_EXPORT
#endif

typedef struct tt_pty_s tt_pty_t;
typedef struct tt_pty_write_s tt_pty_write_t;

typedef struct tt_term_options_s tt_term_options_t;
typedef struct tt_term_attributes_s tt_term_attributes_t;
typedef struct tt_process_options_s tt_process_options_t;

typedef void (*tt_pty_alloc_cb)(tt_pty_t *handle, size_t suggested_size, uv_buf_t *buf);
typedef void (*tt_pty_read_cb)(tt_pty_t *handle, ssize_t read_len, const uv_buf_t *buf);
typedef void (*tt_pty_write_cb)(tt_pty_write_t *req, int status);
typedef void (*tt_pty_exit_cb)(tt_pty_t *handle, int64_t exit_status, int term_signal);
typedef void (*tt_pty_close_cb)(tt_pty_t *handle);

struct tt_term_attributes_s {
  uint32_t iflag;
  uint32_t oflag;
  uint32_t cflag;
  uint32_t lflag;
};

#if defined(_WIN32)
#include "tt/win.h"
#else
#include "tt/unix.h"
#endif

struct tt_term_options_s {
  int width;
  int height;
};

struct tt_process_options_s {
  const char *file;
  char **args;
  char **env;
  const char *cwd;
};

TT_EXPORT int
tt_pty_spawn(uv_loop_t *loop, tt_pty_t *handle, const tt_term_options_t *term, const tt_process_options_t *process, tt_pty_exit_cb exit_cb);

TT_EXPORT int
tt_pty_read_start(tt_pty_t *handle, tt_pty_alloc_cb alloc_cb, tt_pty_read_cb cb);

TT_EXPORT int
tt_pty_read_stop(tt_pty_t *handle);

TT_EXPORT int
tt_pty_write(tt_pty_write_t *req, tt_pty_t *handle, const uv_buf_t bufs[], unsigned int bufs_len, tt_pty_write_cb cb);

TT_EXPORT int
tt_pty_resize(tt_pty_t *handle, int width, int height);

TT_EXPORT void
tt_pty_close(tt_pty_t *handle, tt_pty_close_cb cb);

TT_EXPORT int
tt_pty_kill(tt_pty_t *handle, int signum);

TT_EXPORT uv_pid_t
tt_pty_get_pid(tt_pty_t *handle);

TT_EXPORT int
tt_pty_get_name(tt_pty_t *handle, char *name, size_t len);

TT_EXPORT int
tt_pty_get_size(tt_pty_t *handle, int *width, int *height);

TT_EXPORT int
tt_pty_get_attributes(tt_pty_t *handle, tt_term_attributes_t *attributes);

#ifdef __cplusplus
}
#endif

#endif // TT_H
