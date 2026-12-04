typedef struct { char before[0x150]; int value; int limit; } State;
extern State D_0021D470;
extern struct GDE_Sound *func_1259E0(unsigned int signature);
void func_029A40(void)
{
    int value = (int)((struct WAD_FILE_SOUND_BLOCK *)func_1259E0((int)0x03EB6DAEu));
    D_0021D470.value = value;
    if (value == 0)
        D_0021D470.limit = 0x7fffffff;
}
