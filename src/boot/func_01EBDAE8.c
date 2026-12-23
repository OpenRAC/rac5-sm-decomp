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
#include "ee_helpers.h" /* sha256: 10233a136b16ce7121ad53f6839d0715e759085c8b166cb19bbd432f66530032 */
#include "ee_boot_helpers.h" /* sha256: 72629ebad8d04a1297e7c2af7cbab6970a7ea6dc8f9ade063fcb9d63e73dc4d1 */

extern int iSignalSema(int semaphore);

void func_01EBDAE8(void *semaphore)
{
    iSignalSema((int)semaphore);
    CpuSync();
    CpuEnableInt();
}
