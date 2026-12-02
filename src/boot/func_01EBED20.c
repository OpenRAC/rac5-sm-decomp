/*
 * USA boot SCUS_976.15 func_01EBED20 at 0x01EBED20.
 * Pinned prodg2953 compiler and GNU assembler. The isolated SN link
 * reproduces all 60 body bytes.
 * Reserve the first free 12-byte slot in the eight-element table. The release
 * helper confirms the unsigned halfword flag at offset 8. Exhaustion returns
 * -24.
 */

typedef struct {
    unsigned char pad[8];
    unsigned short in_use;
    unsigned char tail[2];
} CdFileSlot;

extern CdFileSlot D_01FDAE50[8];

int func_01EBED20(void)
{
    int index;
    CdFileSlot *slot = D_01FDAE50;

    for (index = 0; index < 8; ++index, ++slot) {
        if (slot->in_use == 0) {
            slot->in_use = 1;
            return index;
        }
    }
    return -24;
}
