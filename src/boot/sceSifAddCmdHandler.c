/* RAC5 role
 * Symbol: sceSifAddCmdHandler
 * Name: sceSifAddCmdHandler
 * Kind: recovered
 * Subsystem: SIF / Commands
 * Confidence: high
 * Behavior: Registers a function for a command of the I/O processor: stores
 *   the function, its argument and the global pointer of the caller. Command
 *   numbers with the top bit set belong to the system and have a table of
 *   their own.
 * Evidence: The boot symbol table names this address. sceSifInitCmd sets
 *   both tables of sif_cmd_buffer, and the interrupt handler behind
 *   isceSifSendCmd reads the three words.
 * Scope: SCUS_976.15, BOOT 0x01ED3910, one placement
 */

/* USA boot 0x01ED3910, 120 bytes. Commands with the top bit set have a table
 * of their own.
 */
#include "ee_boot_helpers.h" /* sha256: 72629ebad8d04a1297e7c2af7cbab6970a7ea6dc8f9ade063fcb9d63e73dc4d1 */

typedef struct {
    void *function;
    void *argument;
    void *gp;                           /* the global pointer of the caller */
} SifCmdHandler;

typedef struct {
    void *received;
    void *send;
    int remote;
    void *system_handlers;              /* 0x0C */
    int system_count;
    void *handlers;                     /* 0x14 */
    int count;
} SifCmdBuffer;

extern SifCmdBuffer sif_cmd_buffer;

void sceSifAddCmdHandler(unsigned int command, void *function, void *argument)
{
    if ((int)command < 0) {
        unsigned int index = command & 0x7FFFFFFF;
        SifCmdHandler *table = sif_cmd_buffer.system_handlers;

        table[index].function = function;
        table[index].argument = argument;
        ((SifCmdHandler *)sif_cmd_buffer.system_handlers)[index].gp = CpuGetGp();
    } else {
        SifCmdHandler *table = sif_cmd_buffer.handlers;

        table[command].function = function;
        table[command].argument = argument;
        ((SifCmdHandler *)sif_cmd_buffer.handlers)[command].gp = CpuGetGp();
    }
}
