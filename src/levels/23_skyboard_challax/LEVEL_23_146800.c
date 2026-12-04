/* LEVEL_23:0x146800 -- placement copy of LEVEL_01_143950.c: looks up the handles of two fixed keys and keeps them in globals. */
extern int D_001DA9FC;
extern int D_001DAA00;
extern struct GDE_Sound *func_11AEE0(unsigned int value);

void func_146800(void)
{
    {
        struct GDE_Sound *resolved_sound = func_11AEE0(0x4172c8a9u);
        D_001DA9FC = (int)resolved_sound;
    }
    {
        struct GDE_Sound *resolved_sound = func_11AEE0(0x58482e4eu);
        D_001DAA00 = (int)resolved_sound;
    }
}
