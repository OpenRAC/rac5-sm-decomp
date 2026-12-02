typedef struct GDE_Sound GDE_Sound;

extern GDE_Sound *D_0020CF24;
extern GDE_Sound *func_1282D0(unsigned int signature);

void func_05A7E8(void)
{
    if (D_0020CF24 == 0)
        D_0020CF24 = func_1282D0(0xC81E4D83u);
}
