/*
 * USA boot SCUS_976.15 func_01EBFD48 at 0x01EBFD48.
 * Pinned prodg2953 compiler and GNU assembler. The isolated SN link emits
 * 68/64 body bytes. First differing word +0x0.
 * The early-return form keeps the array base and addresses the occupancy word
 * at offset 0x54. It emits separate failure returns and an out-of-line
 * success path. The same field tests and return values apply.
 */

typedef struct {
    unsigned char unknown[0x54];
    int used;
} Handle;

extern Handle D_01FDB850[8];

int func_01EBFD48(int index)
{
    Handle *handle;

    if ((unsigned int)index >= 8)
        return -9;
    handle = &D_01FDB850[index];
    if (handle->used == 0)
        return -9;
    handle->used = 0;
    return 0;
}
