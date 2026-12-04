typedef struct { char before[0x150]; int value; int limit; } State;
extern State D_001E05F0;
extern struct GDE_Sound *func_107538(unsigned int signature);
void func_0285B8(void)
{
    int value = (int)((struct WAD_FILE_SOUND_BLOCK *)func_107538((int)0x03EB6DAEu));
    D_001E05F0.value = value;
    if (value == 0)
        D_001E05F0.limit = 0x7fffffff;
}
