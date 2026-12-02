/*
 * USA LEVEL_01.REL candidate [0x0A79D0, 0x0A7B30).
 * pinned / gnu-ee-trial, -quiet -O2 -G0.
 * Linked 304 / 352 bytes.
 * First differing word at +0x2C.
 * Recover the backing plane layout and measure whether concrete plane views
 * preserve the distinct read-modify-write paths now merged by the compiler.
 */
extern unsigned char D_00315560[];
extern unsigned char D_002F4D30[];
extern unsigned char D_002B3D30[];
extern int func_0A69B8(void);

void func_0A79D0(unsigned short x, unsigned short y, int value, int mode)
{
    unsigned int col = x;
    unsigned int row = y;
    unsigned int shift;
    unsigned char *map;

    if (!func_0A69B8() || col > 512 || row > 512)
        return;
    if (mode == 3) {
        unsigned short index = (row << 6) + (col >> 3);
        shift = ~col & 7;
        map = D_00315560 + index;
        *map = (*map & ~(1U << shift)) | ((unsigned int)value << shift);
        return;
    }

    switch (mode) {
    case 0:
        map = *(unsigned char **)(D_002B3D30 + 0x61810);
        break;
    case 1:
        map = *(unsigned char **)(D_002B3D30 + 0x6180c);
        break;
    case 2:
        map = D_002F4D30;
        break;
    case 3:
        map = D_00315560;
        break;
    default:
        map = 0;
        break;
    }
    map += (row << 8) + (col >> 1);
    shift = (col & 1) ? 0 : 4;
    *map = (*map & ~(0xfU << shift)) | ((unsigned int)value << shift);
}
