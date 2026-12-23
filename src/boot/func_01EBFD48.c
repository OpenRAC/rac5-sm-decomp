/* RAC5 role
 * Symbol: func_01EBFD48
 * Name: ReleaseCardDirectoryHandle
 * Kind: descriptive
 * Subsystem: Memory card / Device operations
 * Confidence: high
 * Behavior: Releases one of the eight directory handles of the memory card
 *   driver. Returns 0, or -9 for a bad or unused handle.
 * Evidence: The function at 0x01EC04F8, the directory close operation, calls
 *   it. The table D_01FDB850 holds eight handles of 88 bytes with the used
 *   mark at offset 84.
 * Scope: SCUS_976.15, BOOT 0x01EBFD48, one placement
 */

/* USA boot 0x01EBFD48, 64 bytes. */
typedef struct {
    int port;
    int slot;
    int entries_read;
    int continued;
    char path[0x44];
    int used;
} CardDirectory;

extern CardDirectory D_01FDB850[8];

int func_01EBFD48(unsigned int index)
{
    if (index >= 8 || D_01FDB850[index].used == 0)
        return -9;
    D_01FDB850[index].used = 0;
    return 0;
}
