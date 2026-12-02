typedef struct GDE_Sound GDE_Sound;

extern unsigned int D_0021B0A4;
extern unsigned int D_0021B0A0;
extern GDE_Sound *func_12D068(unsigned int signature);

void func_019640(void)
{
    unsigned int cursor = D_0021B0A4;
    unsigned int end = D_0021B0A4 + D_0021B0A0 * 0x10;
    while (cursor < end) {
        unsigned int *field = (unsigned int *)(cursor + 8);
        *field = (unsigned int)func_12D068(*field);
        cursor += 0x10;
    }
}
