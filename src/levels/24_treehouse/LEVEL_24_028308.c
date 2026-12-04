typedef struct { char before[0x150]; int value; int limit; } State;
extern State D_001FD670;
extern struct GDE_Sound *func_11FB68(unsigned int signature);
void func_028308(void)
{
    int value = ((int)func_11FB68((int)0x03EB6DAEu));
    D_001FD670.value = value;
    if (value == 0)
        D_001FD670.limit = 0x7fffffff;
}