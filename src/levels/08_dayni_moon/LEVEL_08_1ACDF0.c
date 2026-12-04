/* LEVEL_08:0x1ACDF0 -- stores the results of two hashed lookups in globals. */
extern int D_00251A7C;
extern int D_00251A80;
extern struct GDE_Sound *func_13B5A0(unsigned int value);

void func_1ACDF0(void)
{
    {
        struct GDE_Sound *resolved_sound = func_13B5A0(0x3C0A2088u);
        D_00251A7C = (int)resolved_sound;
    }
    {
        struct GDE_Sound *resolved_sound = func_13B5A0(0xD73D9B8Bu);
        D_00251A80 = (int)resolved_sound;
    }
}
