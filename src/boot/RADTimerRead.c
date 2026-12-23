/* RAC5 role
 * Symbol: RADTimerRead
 * Name: RADTimerRead
 * Kind: recovered
 * Subsystem: Bink / Timing
 * Confidence: high
 * Behavior: Returns the time in milliseconds from the cycle counter of the
 *   processor. Each turn of the 32-bit counter adds 14564 milliseconds.
 *   Interrupts are disabled while it updates the stored counter value.
 * Evidence: The boot symbol table names this address. It divides the counter
 *   by 0x48000, the cycles of one millisecond at 294.912 MHz.
 * Scope: SCUS_976.15, BOOT 0x01EAF868, one placement
 */

/* USA boot 0x01EAF868, 124 bytes. */
#include "ee_boot_helpers.h" /* sha256: 16646d3d8780706364254a98391a77efafa2fed44cd82058c9adeacf2358239f */

extern int DIntr(void);
extern int EIntr(void);

/* The counter at the last call and the milliseconds of all turns of the counter. The function reads and writes both
 * with interrupts disabled. func_01EB0DB0, the completion callback of a background read, calls it too and is the
 * second writer; so they are volatile. */
extern volatile unsigned int D_01FD3B00;
extern volatile int D_01FD3B04;

unsigned int RADTimerRead(void)
{
    int enabled;
    unsigned int time;

    enabled = DIntr();
    time = CpuGetCount();
    if (time < D_01FD3B00)
        D_01FD3B04 += 14564;
    D_01FD3B00 = time;
    time = time / 0x48000 + D_01FD3B04;
    if (enabled)
        EIntr();
    return time;
}
