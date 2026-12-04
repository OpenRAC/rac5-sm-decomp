/* LEVEL_08:0x1F3DE8 -- placement copy of LEVEL_01_1B7DA8.c: caches the keyed lookup 0x5E9BA7E8 in a global and then runs the follow-up step. */
extern int D_0025272C;
extern struct GDE_Sound *func_13B5A0(unsigned int value);
extern void func_07CAB0(void);

void func_1F3DE8(void)
{
    {
        struct GDE_Sound *resolved_sound = func_13B5A0(0x5E9BA7E8u);
        D_0025272C = (int)resolved_sound;
    }
    func_07CAB0();
}
