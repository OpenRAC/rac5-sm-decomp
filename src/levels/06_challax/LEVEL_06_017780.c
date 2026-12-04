typedef struct GDE_Sound GDE_Sound;

extern unsigned int D_001F59A4;
extern unsigned int D_001F59A0;
extern GDE_Sound *func_1206C0(unsigned int signature);

void func_017780(void)
{
    unsigned int cursor = D_001F59A4;
    unsigned int end = D_001F59A4 + D_001F59A0 * 0x10;
    while (cursor < end) {
        unsigned int *field = (unsigned int *)(cursor + 8);
        *field = (unsigned int)func_1206C0(*field);
        cursor += 0x10;
    }
}
