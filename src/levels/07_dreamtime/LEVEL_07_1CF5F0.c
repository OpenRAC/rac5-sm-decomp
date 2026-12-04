/* LEVEL_07:0x1CF5F0 -- placement copy of LEVEL_01_1B7DA8.c: caches the keyed lookup 0x5E9BA7E8 in a global and then runs the follow-up step. */
extern int D_0021DAFC;
extern struct GDE_Sound *func_12D068(unsigned int value);
extern void func_077B88(void);

void func_1CF5F0(void)
{
    {
        struct GDE_Sound *resolved_sound = func_12D068(0x5E9BA7E8u);
        D_0021DAFC = (int)resolved_sound;
    }
    func_077B88();
}
