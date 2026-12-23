/* RAC5 role
 * Symbol: func_01ED5430
 * Name: RunPowerOffCallback
 * Kind: descriptive
 * Subsystem: File system library / Power off
 * Confidence: high
 * Behavior: Command handler for the power button: calls the registered
 *   function with its argument and with the global pointer that was stored for
 *   it, then enables interrupts again.
 * Evidence: The start of the file system library, sceFsInit, installs it for
 *   command 0x80000013 with the record that scePowerOffHandler fills.
 *   D_01FE7100 is the stored global pointer.
 * Scope: SCUS_976.15, BOOT 0x01ED5430, one placement
 */

/* USA boot 0x01ED5430, 68 bytes. The registered function runs with the
 * global pointer that scePowerOffHandler stored for it.
 */
#include "ee_helpers.h" /* sha256: 248f12702af0003a3cdcc75dcd71737914c578790bf07e8054580e4ffa62bb53 */
#include "ee_boot_helpers.h" /* sha256: 16646d3d8780706364254a98391a77efafa2fed44cd82058c9adeacf2358239f */

typedef struct {
    void (*function)(void *argument);
    void *argument;
} PowerOffEntry;

extern void *D_01FE7100;                /* the global pointer of that function */

void func_01ED5430(void *packet, PowerOffEntry *entry)
{
    void (*function)(void *argument) = entry->function;
    void *saved;

    if (function != 0) {
        saved = CpuLoadGp(&D_01FE7100);
        function(entry->argument);
        CpuSetGp(saved);
    }
    CpuSync();
    CpuEnableInt();
}
