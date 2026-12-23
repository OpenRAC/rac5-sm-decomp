/* RAC5 role
 * Symbol: scePowerOffHandler
 * Name: scePowerOffHandler
 * Kind: recovered
 * Subsystem: File system library / Power off
 * Confidence: high
 * Behavior: Registers the function that runs when the power button is
 *   pressed, with its argument and the global pointer of the caller. Starts
 *   the file system library when that has not happened yet and returns the
 *   function registered before.
 * Evidence: The boot symbol table names this address. The function at
 *   0x01EBDB10 registers the function of the hard disk with it. DIntr and
 *   EIntr surround the change of the record D_01FE70C0, F_lock and F_unlock
 *   the whole function.
 * Scope: SCUS_976.15, BOOT 0x01ED5390, one placement
 */

/* USA boot 0x01ED5390, 160 bytes. */
#include "ee_boot_helpers.h" /* sha256: 72629ebad8d04a1297e7c2af7cbab6970a7ea6dc8f9ade063fcb9d63e73dc4d1 */

typedef void (*PowerOffCallback)(void *argument);

typedef struct {
    PowerOffCallback function;
    void *argument;
} PowerOffEntry;

extern PowerOffEntry D_01FE70C0;
extern void *D_01FE7100;                /* the global pointer of the caller */
extern int fs_ready;

extern int DIntr(void);
extern int EIntr(void);
extern int F_lock(int operation);
extern void F_unlock(void);
extern int sceFsInit(void);

PowerOffCallback scePowerOffHandler(PowerOffCallback handler, void *argument)
{
    PowerOffEntry *entry = &D_01FE70C0;
    PowerOffCallback previous;
    int interrupts_enabled;

    F_lock(27);
    if (fs_ready == 0)
        sceFsInit();
    interrupts_enabled = DIntr();
    previous = entry->function;
    entry->argument = argument;
    entry->function = handler;
    D_01FE7100 = CpuGp();
    if (interrupts_enabled)
        EIntr();
    F_unlock();
    return previous;
}
