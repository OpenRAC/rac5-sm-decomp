typedef struct GDE_Sound GDE_Sound;

extern unsigned int D_0024FC64;
extern unsigned int D_0024FC60;
extern GDE_Sound *func_13B5A0(unsigned int signature);

void func_0198C0(void)
{
    unsigned int cursor = D_0024FC64;
    unsigned int end = D_0024FC64 + D_0024FC60 * 0x10;
    while (cursor < end) {
        unsigned int *field = (unsigned int *)(cursor + 8);
        *field = (unsigned int)func_13B5A0(*field);
        cursor += 0x10;
    }
}
