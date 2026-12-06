typedef struct GDE_Sound GDE_Sound;

extern unsigned int D_0021BD64;
extern unsigned int D_0021BD60;
extern GDE_Sound *func_130418(unsigned int signature);

void func_019960(void)
{
    unsigned int cursor = D_0021BD64;
    unsigned int end = D_0021BD64 + D_0021BD60 * 0x10;
    while (cursor < end) {
        unsigned int *field = (unsigned int *)(cursor + 8);
        *field = (unsigned int)func_130418(*field);
        cursor += 0x10;
    }
}
