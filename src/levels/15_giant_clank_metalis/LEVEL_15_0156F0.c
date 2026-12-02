typedef struct GDE_Sound GDE_Sound;

extern unsigned int D_0015B724;
extern unsigned int D_0015B720;
extern GDE_Sound *func_0EDE90(unsigned int signature);

void func_0156F0(void)
{
    unsigned int cursor = D_0015B724;
    unsigned int end = D_0015B724 + D_0015B720 * 0x10;
    while (cursor < end) {
        unsigned int *field = (unsigned int *)(cursor + 8);
        *field = (unsigned int)func_0EDE90(*field);
        cursor += 0x10;
    }
}
