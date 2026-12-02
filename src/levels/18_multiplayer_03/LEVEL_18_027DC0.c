typedef struct GDE_Sound GDE_Sound;

typedef struct { char before[0x150]; GDE_Sound *value; int limit; } State;
extern State D_001E07F0;
extern GDE_Sound *func_105B48(unsigned int hash);
void func_027DC0(void)
{
    GDE_Sound *value = func_105B48(0x03EB6DAEu);
    D_001E07F0.value = value;
    if (value == 0)
        D_001E07F0.limit = 0x7fffffff;
}
