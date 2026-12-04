/* LEVEL_08:0x1FD560 -- placement copy of LEVEL_04_1D85E0.c: runs a setup helper, then stores the id looked up for a fixed hash into a global. */
extern int D_0025285C;
extern void func_0FB190(int index);
extern struct GDE_Sound *func_13B5A0(unsigned int value);

void func_1FD560(void)
{
    func_0FB190(4);
    {
        struct GDE_Sound *resolved_sound = func_13B5A0(0xE42B3EACu);
        D_0025285C = (int)resolved_sound;
    }
}
