typedef struct GDE_Sound GDE_Sound;

extern unsigned int D_001A7EB4;
extern unsigned int D_001A7EB0;
extern GDE_Sound *func_106410(unsigned int signature);

void func_016E90(void)
{
    unsigned int cursor = D_001A7EB4;
    unsigned int end = D_001A7EB4 + D_001A7EB0 * 0x10;
    while (cursor < end) {
        unsigned int *field = (unsigned int *)(cursor + 8);
        *field = (unsigned int)func_106410(*field);
        cursor += 0x10;
    }
}
