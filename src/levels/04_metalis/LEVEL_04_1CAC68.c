/* LEVEL_04:0x1CAC68 -- placement copy of LEVEL_01_1B7DA8.c: caches the keyed lookup 0x5E9BA7E8 in a global and then runs the follow-up step. */
extern int D_002226A4;
extern struct GDE_Sound *func_1364E8(unsigned int value);
extern void func_077F30(void);

void func_1CAC68(void)
{
    {
        struct GDE_Sound *resolved_sound = func_1364E8(0x5E9BA7E8u);
        D_002226A4 = (int)resolved_sound;
    }
    func_077F30();
}
