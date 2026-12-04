/* LEVEL_16:0x16EB08 -- placement copy of LEVEL_06_1B3740.c: stores the handle looked up for one fixed key. */
extern int D_001BE2A0;
extern struct GDE_Sound *func_106E98(unsigned int);

void func_16EB08(void)
{
    {
        struct GDE_Sound *resolved_sound = func_106E98(0x28c985a4u);
        D_001BE2A0 = (int)resolved_sound;
    }
}
