typedef struct GDE_Sound GDE_Sound;

typedef struct { char before[0x150]; GDE_Sound *value; int limit; } State;
extern State D_00248C70;
extern GDE_Sound *func_130418(unsigned int signature);
void func_02B590(void)
{
    GDE_Sound *value = func_130418(0x03EB6DAEu);
    D_00248C70.value = value;
    if (value == 0)
        D_00248C70.limit = 0x7fffffff;
}
