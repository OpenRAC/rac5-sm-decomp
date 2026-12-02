typedef struct GDE_Sound GDE_Sound;

extern unsigned int D_002201C4;
extern unsigned int D_002201C0;
extern GDE_Sound *func_1364E8(unsigned int signature);

void func_018C38(void)
{
    unsigned int cursor = D_002201C4;
    unsigned int end = D_002201C4 + D_002201C0 * 0x10;
    while (cursor < end) {
        unsigned int *field = (unsigned int *)(cursor + 8);
        *field = (unsigned int)func_1364E8(*field);
        cursor += 0x10;
    }
}
