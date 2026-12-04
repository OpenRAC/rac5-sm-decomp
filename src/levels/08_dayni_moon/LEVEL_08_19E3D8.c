/* LEVEL_08:0x19E3D8 -- placement copy of LEVEL_06_16EE18.c: resets slot 0 and stores the handle returned for a fixed hash into a global. */
extern int D_00251064;
extern void func_0FB190(int index);
extern struct GDE_Sound *func_13B5A0(unsigned int value);

void func_19E3D8(void)
{
    func_0FB190(0);
    {
        struct GDE_Sound *resolved_sound = func_13B5A0(0xE5BB22E4u);
        D_00251064 = (int)resolved_sound;
    }
}
