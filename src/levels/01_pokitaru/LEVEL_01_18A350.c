/* LEVEL_01:0x18A350 -- looks up the value registered under one fixed key and stores it in a global. */
extern int D_002085A4;
extern struct GDE_Sound *func_12A068(unsigned int value);

void func_18A350(void)
{
    {
        struct GDE_Sound *resolved_sound = func_12A068(0x218C88CBu);
        D_002085A4 = (int)resolved_sound;
    }
}
