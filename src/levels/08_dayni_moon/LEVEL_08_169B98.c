/* LEVEL_08:0x169B98 -- placement copy of LEVEL_02_161CA0.c: stores the ids looked up for two fixed hashes into two globals. */
extern int D_00250604;
extern int D_00250608;
extern struct GDE_Sound *func_13B5A0(unsigned int value);

void func_169B98(void)
{
    {
        struct GDE_Sound *resolved_sound = func_13B5A0(0x99C473CAu);
        D_00250604 = (int)resolved_sound;
    }
    {
        struct GDE_Sound *resolved_sound = func_13B5A0(0x89436D18u);
        D_00250608 = (int)resolved_sound;
    }
}
