typedef struct { char before[0x150]; int value; int limit; } State;
extern State D_0024BF70;
extern struct GDE_Sound *func_1364E8(unsigned int signature);
void func_02AA70(void)
{
    int value = ((int)func_1364E8((int)0x03EB6DAEu));
    D_0024BF70.value = value;
    if (value == 0)
        D_0024BF70.limit = 0x7fffffff;
}