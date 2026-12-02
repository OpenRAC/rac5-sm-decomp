typedef struct GDE_Sound GDE_Sound;

extern unsigned int D_001B5A34;
extern unsigned int D_001B5A30;
extern GDE_Sound *func_107538(unsigned int signature);

void func_0171E0(void)
{
    unsigned int cursor = D_001B5A34;
    unsigned int end = D_001B5A34 + D_001B5A30 * 0x10;
    while (cursor < end) {
        unsigned int *field = (unsigned int *)(cursor + 8);
        *field = (unsigned int)func_107538(*field);
        cursor += 0x10;
    }
}
