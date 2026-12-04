typedef struct GDE_Sound GDE_Sound;

extern GDE_Sound *D_001A3844;
extern GDE_Sound *func_105B48(unsigned int hash);

void func_0533A0(void)
{
    if (D_001A3844 == 0)
        D_001A3844 = func_105B48(0xC81E4D83u);
}
