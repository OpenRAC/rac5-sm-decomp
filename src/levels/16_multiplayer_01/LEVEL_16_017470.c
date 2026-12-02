typedef struct GDE_Sound GDE_Sound;

extern unsigned int D_001B48B4;
extern unsigned int D_001B48B0;
extern GDE_Sound *func_106E98(unsigned int signature);

void func_017470(void)
{
    unsigned int cursor = D_001B48B4;
    unsigned int end = D_001B48B4 + D_001B48B0 * 0x10;
    while (cursor < end) {
        unsigned int *field = (unsigned int *)(cursor + 8);
        *field = (unsigned int)func_106E98(*field);
        cursor += 0x10;
    }
}
