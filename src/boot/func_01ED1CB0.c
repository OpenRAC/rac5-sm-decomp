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
#include "ee_helpers.h" /* sha256: 248f12702af0003a3cdcc75dcd71737914c578790bf07e8054580e4ffa62bb53 */
#include "ee_boot_helpers.h" /* sha256: 16646d3d8780706364254a98391a77efafa2fed44cd82058c9adeacf2358239f */

extern int iSignalSema(int semaphore);

unsigned long func_01ED1CB0(int alarm, unsigned long time, unsigned long now, int semaphore)
{
    iSignalSema(semaphore);
    CpuSync();
    CpuEnableInt();
    return 0;
}
