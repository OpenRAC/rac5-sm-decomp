/* LEVEL_16:0x174910 -- placement copy of LEVEL_01_1AB830.c: stores the result of func_106E98 for a fixed key (0xDA845AEE) in a global, then calls func_145228. */
extern int D_001BE2EC;
extern struct GDE_Sound *func_106E98(unsigned int value);
extern void func_145228(void);

void func_174910(void)
{
    {
        struct GDE_Sound *resolved_sound = func_106E98(0xDA845AEEu);
        D_001BE2EC = (int)resolved_sound;
    }
    func_145228();
}
