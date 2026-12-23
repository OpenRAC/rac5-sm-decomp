/* RAC5 role
 * Symbol: VsyncIntHand__Fi
 * Name: VsyncIntHand
 * Kind: recovered
 * Subsystem: System / Vertical blank
 * Confidence: high
 * Behavior: Handler of the vertical blank interrupt: counts it in
 *   g_PS2_VSYNC_COUNT and returns 1. The parameter is the number of the
 *   interrupt and is not read.
 * Evidence: The boot symbol table names the function, its parameter type and
 *   the counter. SYSTEM_InitializeMcp installs it for interrupt 2.
 * Scope: SCUS_976.15, BOOT 0x01E83DB0, one placement
 */

/* USA boot 0x01E83DB0, 40 bytes. The handler of the vertical blank
 * interrupt.
 */
#include "ee_helpers.h" /* sha256: 10233a136b16ce7121ad53f6839d0715e759085c8b166cb19bbd432f66530032 */
#include "ee_boot_helpers.h" /* sha256: 72629ebad8d04a1297e7c2af7cbab6970a7ea6dc8f9ade063fcb9d63e73dc4d1 */

extern int g_PS2_VSYNC_COUNT;

int VsyncIntHand__Fi(int cause)
{
    CpuSync();
    CpuSyncP();
    g_PS2_VSYNC_COUNT++;
    CpuSync();
    CpuEnableInt();
    return 1;
}
