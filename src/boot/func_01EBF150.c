/* RAC5 role
 * Symbol: func_01EBF150
 * Name: CloseDiscDirectory
 * Kind: descriptive
 * Subsystem: CD / Device operations
 * Confidence: high
 * Behavior: Closes a disc directory by releasing its handle. Returns 0, or
 *   -9 for a bad or unused handle.
 * Evidence: cdvddrvRegisterDevice stores this address in the directory close
 *   slot of the disc driver. The body tests the used mark in D_01FDAE50 and
 *   calls func_01EBED60.
 * Scope: SCUS_976.15, BOOT 0x01EBF150, one placement
 */

/* USA boot 0x01EBF150, 84 bytes. */
typedef struct {
    void *entry;
    int position;
    unsigned short in_use;
    unsigned short unassigned_0a;
} CdFileSlot;

extern CdFileSlot D_01FDAE50[8];
extern int func_01EBED60(unsigned int index);

int func_01EBF150(int fd)
{
    if ((unsigned int)fd >= 8 || D_01FDAE50[fd].in_use == 0)
        return -9;
    func_01EBED60(fd);
    return 0;
}
