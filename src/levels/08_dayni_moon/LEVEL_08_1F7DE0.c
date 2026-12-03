/* LEVEL_08:0x1F7DE0 -- placement copy of LEVEL_06_1B1E98.c: resets the first slot and caches two hashed handles in globals. */
extern int D_0025277C;
extern int D_00252780;
extern void func_0FB190(int index);
extern struct GDE_Sound *func_13B5A0(unsigned int value);

void func_1F7DE0(void)
{
    func_0FB190(0);
    {
        struct GDE_Sound *resolved_sound = func_13B5A0(0x4E5D6E69U);
        D_0025277C = (int)resolved_sound;
    }
    {
        struct GDE_Sound *resolved_sound = func_13B5A0(0xB3CE430FU);
        D_00252780 = (int)resolved_sound;
    }
}
