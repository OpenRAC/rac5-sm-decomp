/* LEVEL_04:0x1A3FA8 -- stores the lookup results for two packed ids in globals. */
extern unsigned int D_002B268C;
extern int D_00221FFC;
extern int D_00222000;
extern int func_109210(unsigned int value);
extern struct GDE_Sound *func_1364E8(unsigned int value);

void func_1A3FA8(void)
{
    D_00221FFC = func_109210((D_002B268C << 16) | 0xC0001041u);
    {
        struct GDE_Sound *resolved_sound = func_1364E8(0x84FC981Cu);
        D_00222000 = (int)resolved_sound;
    }
}
