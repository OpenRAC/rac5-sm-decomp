typedef struct GDE_Sound GDE_Sound;

extern unsigned int D_001F08A4;
extern unsigned int D_001F08A0;
extern GDE_Sound *func_123000(unsigned int signature);

void func_018340(void)
{
    unsigned int cursor = D_001F08A4;
    unsigned int end = D_001F08A4 + D_001F08A0 * 0x10;
    while (cursor < end) {
        unsigned int *field = (unsigned int *)(cursor + 8);
        *field = (unsigned int)func_123000(*field);
        cursor += 0x10;
    }
}
