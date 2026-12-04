typedef struct GDE_Sound GDE_Sound;

extern unsigned int D_001DA1A4;
extern unsigned int D_001DA1A0;
extern GDE_Sound *func_11AEE0(unsigned int signature);

void func_017C90(void)
{
    unsigned int cursor = D_001DA1A4;
    unsigned int end = D_001DA1A4 + D_001DA1A0 * 0x10;
    while (cursor < end) {
        unsigned int *field = (unsigned int *)(cursor + 8);
        *field = (unsigned int)func_11AEE0(*field);
        cursor += 0x10;
    }
}
