/* LEVEL_01:0x18A868 -- looks up the value registered under one fixed key and stores it in a global. */
extern int D_002085B4;
extern struct GDE_Sound *func_12A068(unsigned int value);

void func_18A868(void)
{
    {
        struct GDE_Sound *resolved_sound = func_12A068(0xA932B16Eu);
        D_002085B4 = (int)resolved_sound;
    }
}
