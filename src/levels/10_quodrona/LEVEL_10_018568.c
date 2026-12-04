typedef struct GDE_Sound GDE_Sound;

extern unsigned int D_0020FA04;
extern unsigned int D_0020FA00;
extern GDE_Sound *func_127EC8(unsigned int signature);

void func_018568(void)
{
    unsigned int cursor = D_0020FA04;
    unsigned int end = D_0020FA04 + D_0020FA00 * 0x10;
    while (cursor < end) {
        unsigned int *field = (unsigned int *)(cursor + 8);
        *field = (unsigned int)func_127EC8(*field);
        cursor += 0x10;
    }
}
