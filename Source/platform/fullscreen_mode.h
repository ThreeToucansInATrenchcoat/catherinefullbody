#pragma once
#ifdef __cplusplus
extern "C" {
#endif
enum { CATHERINE_EXCLUSIVE_IDLE=0, CATHERINE_EXCLUSIVE_PENDING=1,
       CATHERINE_EXCLUSIVE_ACQUIRED=2, CATHERINE_EXCLUSIVE_FAILED=3 };
// Windows window-thread intent / renderer-thread acknowledgement. No game or
// settings locks are taken by the renderer while acquiring display ownership.
int catherine_window_exclusive_requested(void);
int catherine_window_exclusive_status(void);
void catherine_window_exclusive_result(int status);
#ifdef __cplusplus
}
#endif
