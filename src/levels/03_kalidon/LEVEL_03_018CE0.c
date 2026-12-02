typedef struct GDE_Sound GDE_Sound;

extern unsigned int D_0021F424;
extern unsigned int D_0021F420;
extern GDE_Sound *func_1282D0(unsigned int signature);

void func_018CE0(void)
{
    unsigned int cursor = D_0021F424;
    unsigned int end = D_0021F424 + D_0021F420 * 0x10;
    while (cursor < end) {
        unsigned int *field = (unsigned int *)(cursor + 8);
        *field = (unsigned int)func_1282D0(*field);
        cursor += 0x10;
    }
}
