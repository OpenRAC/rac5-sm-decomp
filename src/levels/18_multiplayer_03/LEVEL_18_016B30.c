typedef struct GDE_Sound GDE_Sound;

extern unsigned int D_001B5D34;
extern unsigned int D_001B5D30;
extern GDE_Sound *func_105B48(unsigned int signature);

void func_016B30(void)
{
    unsigned int cursor = D_001B5D34;
    unsigned int end = D_001B5D34 + D_001B5D30 * 0x10;
    while (cursor < end) {
        unsigned int *field = (unsigned int *)(cursor + 8);
        *field = (unsigned int)func_105B48(*field);
        cursor += 0x10;
    }
}
