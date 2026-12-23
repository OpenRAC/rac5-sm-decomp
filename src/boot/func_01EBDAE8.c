/* RAC5 role
 * Symbol: func_01EBDAE8
 * Name: SignalPowerOff
 * Kind: descriptive
 * Subsystem: Storage / Power off
 * Confidence: high
 * Behavior: Function that the disc system calls when the power button is
 *   pressed: signals the semaphore of the power-off thread of the hard disk
 *   and enables interrupts again.
 * Evidence: The function at 0x01EBDB10 registers it with scePowerOffHandler
 *   and passes the semaphore on which _hdddrvPowerOffThread waits.
 * Scope: SCUS_976.15, BOOT 0x01EBDAE8, one placement
 */

/* USA boot 0x01EBDAE8, 36 bytes. The power-off function of the hard disk
 * device.
 */
#include "ee_helpers.h" /* sha256: 248f12702af0003a3cdcc75dcd71737914c578790bf07e8054580e4ffa62bb53 */
#include "ee_boot_helpers.h" /* sha256: 16646d3d8780706364254a98391a77efafa2fed44cd82058c9adeacf2358239f */

extern int iSignalSema(int semaphore);

void func_01EBDAE8(void *semaphore)
{
    iSignalSema((int)semaphore);
    CpuSync();
    CpuEnableInt();
}
