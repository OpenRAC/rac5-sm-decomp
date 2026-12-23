/* RAC5 role
 * Symbol: func_01EBFD00
 * Name: AllocateCardDirectoryHandle
 * Kind: descriptive
 * Subsystem: Memory card / Device operations
 * Confidence: high
 * Behavior: Reserves the first free directory handle of the memory card
 *   driver and returns its index, or -24 when all eight are in use.
 * Evidence: The function at 0x01EC03B0, the directory open operation, calls
 *   it. The table D_01FDB850 holds eight handles of 88 bytes with the used
 *   mark at offset 84.
 * Scope: SCUS_976.15, BOOT 0x01EBFD00, one placement
 */

/* USA boot 0x01EBFD00, 68 bytes. */
typedef struct {
    int port;
    int slot;
    int entries_read;
    int continued;
    char path[0x44];
    int used;
} CardDirectory;

extern CardDirectory D_01FDB850[8];

int func_01EBFD00(void)
{
    int index;

    for (index = 0; index < 8; index++) {
        if (D_01FDB850[index].used == 0) {
            D_01FDB850[index].used = 1;
            return index;
        }
    }
    return -24;
}
