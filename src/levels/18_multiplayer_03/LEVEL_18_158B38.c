/* Cache the switcher playback preset found by its sound hash. */
typedef struct GDE_Sound GDE_Sound;
extern GDE_Sound *D_001BF11C;
extern GDE_Sound *func_105B48(unsigned int value);

void func_158B38(void)
{
    D_001BF11C = func_105B48(0x57383D92u);
}
