/* RAC5 role
 * Symbol: func_01EBB4D8
 * Name: CheckCopyPauseOrInterrupt
 * Kind: inferred
 * Subsystem: File I/O / Devices
 * Confidence: medium
 * Behavior: Checks the control record of a running file copy. When a pause
 *   is requested it stores its own thread ID, sleeps until another thread
 *   wakes it, clears the request and sets the ID to -1. It then clears a
 *   pending interruption and returns 1, or returns 0 when there is none.
 * Evidence: The boot symbol table names sOpControls. The routine at
 *   0x01EBB290, which copies one file, resets the same three fields before a
 *   copy, calls this function between the steps and stops with an error when
 *   it returns 1. No function in the boot executable sets the two requests, so
 *   the meaning of the fields is inferred from this code.
 * Scope: SCUS_976.15, BOOT 0x01EBB4D8, one placement
 */

/* USA boot 0x01EBB4D8, 108 bytes. sOpControls is volatile: the copy runs in
 * the ps2fio worker thread. This code only clears the two request flags and
 * publishes its thread ID before it sleeps, for the thread that wakes it.
 */
typedef struct {
    int interrupted;
    int pause_requested;
    int sleeping_thread;
} OperationControls;

extern volatile OperationControls sOpControls;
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
