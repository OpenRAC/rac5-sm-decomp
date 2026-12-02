typedef struct GDE_Sound GDE_Sound;

extern unsigned int D_00206DA4;
extern unsigned int D_00206DA0;
extern GDE_Sound *func_12A068(unsigned int signature);

void func_018ED8(void)
{
    unsigned int cursor = D_00206DA4;
    unsigned int end = D_00206DA4 + D_00206DA0 * 0x10;
    while (cursor < end) {
        unsigned int *field = (unsigned int *)(cursor + 8);
        *field = (unsigned int)func_12A068(*field);
        cursor += 0x10;
    }
}
