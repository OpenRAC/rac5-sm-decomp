/* LEVEL_16:0x16D738 -- caches the keyed lookup 0x90161BFF in a global and then runs the follow-up step. */
extern int D_001BE14C;
extern struct GDE_Sound *func_106E98(unsigned int key);
extern void func_18E0B0(void);

void func_16D738(void)
{
    {
        struct GDE_Sound *resolved_sound = func_106E98(0x90161BFFu);
        D_001BE14C = (int)resolved_sound;
    }
    func_18E0B0();
}
