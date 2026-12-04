/* LEVEL_07:0x179010 -- placement copy of LEVEL_02_184540.c: stores the handle looked up for one fixed key. */
extern int D_0021BD94;
extern struct GDE_Sound *func_12D068(unsigned int);

void func_179010(void)
{
    {
        struct GDE_Sound *resolved_sound = func_12D068(0x0840ba74u);
        D_0021BD94 = (int)resolved_sound;
    }
}
