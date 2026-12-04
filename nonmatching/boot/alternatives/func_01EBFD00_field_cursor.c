/*
 * USA boot SCUS_976.15 func_01EBFD00 at 0x01EBFD00.
 * Pinned prodg2953 compiler and GNU assembler. The isolated SN link emits
 * 60/68 body bytes. First differing word +0x8.
 * The field cursor uses the 0x58-byte record stride. This form tests the same
 * occupancy word through a precomputed byte address. ProDG folds that address
 * addend into its relocation. The two missing words begin at the preheader.
 */

typedef struct {
    unsigned char unknown[0x54];
    int used;
} Handle;

extern Handle D_01FDB850[8];

int func_01EBFD00(void)
{
    int index;
    unsigned char *cursor = (unsigned char *)&D_01FDB850
        + 0x54;

    for (index = 0; index < 8; ++index, cursor += sizeof(Handle)) {
        int *used = (int *)cursor;
        if (*used == 0) {
            *used = 1;
            return index;
        }
    }
    return -24;
}
