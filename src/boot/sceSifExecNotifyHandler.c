/* RAC5 role
 * Symbol: sceSifExecNotifyHandler
 * Name: sceSifExecNotifyHandler
 * Kind: recovered
 * Subsystem: SIF / Reboot
 * Confidence: high
 * Behavior: Calls every registered function of one of two tables with an
 *   event number, each with its own argument and global pointer, and then
 *   restores the global pointer. The first parameter selects the table of the
 *   system, with 32 entries.
 * Evidence: The boot symbol table names this address. sceSifResetIop calls
 *   it with event 0 and sceSifSyncIop with event 1, each for both tables.
 *   sceSifInitRebootNotify clears reboot_block.
 * Scope: SCUS_976.15, BOOT 0x01EDA1C8, one placement
 */

/* USA boot 0x01EDA1C8, 168 bytes. Every handler runs with its own global
 * pointer.
 */
#include "ee_boot_helpers.h" /* sha256: 16646d3d8780706364254a98391a77efafa2fed44cd82058c9adeacf2358239f */

typedef struct {
    void (*function)(int event, void *argument);
    void *argument;
    void *gp;
    int reserved;
} RebootNotify;

extern RebootNotify reboot_block[];
extern RebootNotify *reboot_flag_a;
extern int reboot_flag_b;

void sceSifExecNotifyHandler(int system, int event)
{
    RebootNotify *table;
    void *saved;
    int count;

    if (system != 0) {
        table = reboot_block;
        count = 32;
    } else {
        table = reboot_flag_a;
        count = reboot_flag_b;
    }

    saved = CpuGetGp();
    if (count > 0) {
        RebootNotify *entry = table;
        int left = count;

        do {
            if (entry->function != 0) {
                CpuSwapGp(entry->gp);
                entry->function(event, entry->argument);
            }
            entry++;
        } while (--left != 0);
    }
    CpuSwapGp(saved);
}
