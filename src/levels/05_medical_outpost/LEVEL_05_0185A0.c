typedef struct GDE_Sound GDE_Sound;

extern unsigned int D_001F5E24;
extern unsigned int D_001F5E20;
extern GDE_Sound *func_1259E0(unsigned int signature);

void func_0185A0(void)
{
    unsigned int cursor = D_001F5E24;
    unsigned int end = D_001F5E24 + D_001F5E20 * 0x10;
    while (cursor < end) {
        unsigned int *field = (unsigned int *)(cursor + 8);
        *field = (unsigned int)func_1259E0(*field);
        cursor += 0x10;
    }
}
