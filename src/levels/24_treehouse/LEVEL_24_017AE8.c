typedef struct GDE_Sound GDE_Sound;

extern unsigned int D_001D7A24;
extern unsigned int D_001D7A20;
extern GDE_Sound *func_11FB68(unsigned int signature);

void func_017AE8(void)
{
    unsigned int cursor = D_001D7A24;
    unsigned int end = D_001D7A24 + D_001D7A20 * 0x10;
    while (cursor < end) {
        unsigned int *field = (unsigned int *)(cursor + 8);
        *field = (unsigned int)func_11FB68(*field);
        cursor += 0x10;
    }
}
