typedef struct GDE_Sound GDE_Sound;

extern unsigned int D_00165D84;
extern unsigned int D_00165D80;
extern GDE_Sound *func_100C58(unsigned int signature);

void func_015B18(void)
{
    unsigned int cursor = D_00165D84;
    unsigned int end = D_00165D84 + D_00165D80 * 0x10;
    while (cursor < end) {
        unsigned int *field = (unsigned int *)(cursor + 8);
        *field = (unsigned int)func_100C58(*field);
        cursor += 0x10;
    }
}
