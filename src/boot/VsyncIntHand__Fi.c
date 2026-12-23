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
#include "ee_helpers.h" /* sha256: 248f12702af0003a3cdcc75dcd71737914c578790bf07e8054580e4ffa62bb53 */
#include "ee_boot_helpers.h" /* sha256: 16646d3d8780706364254a98391a77efafa2fed44cd82058c9adeacf2358239f */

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
