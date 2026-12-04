/*
 * USA boot SCUS_976.15 func_01EBFD48 at 0x01EBFD48.
 * Pinned prodg2953 compiler and GNU assembler. The isolated SN link emits
 * 60/64 body bytes. First differing word +0x0.
 * Clear the occupied flag of an in-range slot and return zero. Empty slots
 * and out-of-range indices return -9. The linked result uses a folded field
 * offset and a different success branch. Reopen with a measured source or
 * compiler explanation for the separate base and field materialization.
 */

typedef struct {
    unsigned char unknown[0x54];
    int used;
} Handle;

extern Handle D_01FDB850[8];

int func_01EBFD48(int index)
{
    if ((unsigned int)index < 8) {
        int *used = &D_01FDB850[index].used;

        if (*used != 0) {
            *used = 0;
            return 0;
        }
    }
    return -9;
}
