typedef struct GDE_Sound GDE_Sound;

typedef struct { char before[0x150]; GDE_Sound *value; int limit; } State;
extern State D_0024C5F0;
extern GDE_Sound *func_1282D0(unsigned int signature);
void func_02ABC0(void)
{
    GDE_Sound *value = func_1282D0(0x03EB6DAEu);
    D_0024C5F0.value = value;
    if (value == 0)
        D_0024C5F0.limit = 0x7fffffff;
}
