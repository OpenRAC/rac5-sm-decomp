/*
 * USA boot SCUS_976.15, func_01EBB4D8. Reconstructed from the retail
 * program.
 * Measured on 2 December 2026 with sdk991111sq, -O2 -G0, pinned GNU as and
 * SN ld.
 * Linked 108/108 bytes. 10 differing words, first at +0x20.
 * On a pause request, publishes the thread ID, sleeps, clears the pause flag
 * and sets the ID to -1. It then consumes the interruption flag and returns
 * 0 or 1.
 * Recover the original observation and scheduling rules for sOpControls
 * across SleepThread. Identify an asynchronous writer before introducing any
 * volatile access.
 * This attempt remains outside accepted boot C.
 */
typedef struct {
    int interrupted;
    int pause_requested;
    int sleeping_thread;
} OperationControls;

extern OperationControls sOpControls;
extern int GetThreadId(void);
extern int SleepThread(void);

int func_01EBB4D8(void)
{
    if (sOpControls.pause_requested != 0) {
        sOpControls.sleeping_thread = GetThreadId();
        SleepThread();
        sOpControls.pause_requested = 0;
        sOpControls.sleeping_thread = -1;
    }
    if (sOpControls.interrupted != 0) {
        sOpControls.interrupted = 0;
        return 1;
    }
    return 0;
}
