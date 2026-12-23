/* RAC5 role
 * Symbol: func_01ED1CB0
 * Name: SignalDelayEnd
 * Kind: descriptive
 * Subsystem: Kernel library / Threads
 * Confidence: high
 * Behavior: Alarm function of a delayed thread: signals the semaphore that
 *   the thread waits for and enables interrupts again. Returns 0, so the alarm
 *   does not run a second time.
 * Evidence: DelayThread passes this address and its semaphore to
 *   SetTimerAlarm, whose alarm functions have these four parameters.
 *   OpenRAC/rac3-decomp has the same function in C (0x0011FEB8 there).
 * Scope: SCUS_976.15, BOOT 0x01ED1CB0, one placement
 */

/* USA boot 0x01ED1CB0, 40 bytes. The alarm function of DelayThread. */
#include "ee_helpers.h" /* sha256: 10233a136b16ce7121ad53f6839d0715e759085c8b166cb19bbd432f66530032 */
#include "ee_boot_helpers.h" /* sha256: 72629ebad8d04a1297e7c2af7cbab6970a7ea6dc8f9ade063fcb9d63e73dc4d1 */

extern int iSignalSema(int semaphore);

unsigned long func_01ED1CB0(int alarm, unsigned long time, unsigned long now, int semaphore)
{
    iSignalSema(semaphore);
    CpuSync();
    CpuEnableInt();
    return 0;
}
