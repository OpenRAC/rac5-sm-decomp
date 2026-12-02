/*
 * USA boot SCUS_976.15 func_01EBFD00 at 0x01EBFD00.
 * Pinned prodg2953 compiler and GNU assembler. The isolated SN link emits
 * 60/68 body bytes. First differing word +0x8.
 * Reserve the first slot whose occupancy flag is zero in the eight-element
 * HDD table. Exhaustion returns -24. The compiler folds the +0x54 field into
 * the loop access and omits two words. Reopen with evidence for separate base
 * and field address generation.
 */

typedef struct {
    unsigned char unknown[0x54];
    int used;
} Handle;

extern Handle D_01FDB850[8];

int func_01EBFD00(void)
{
    int index;
    Handle *handle = D_01FDB850;

    for (index = 0; index < 8; ++index, ++handle) {
        if (handle->used == 0) {
            handle->used = 1;
            return index;
        }
    }
    return -24;
}
