/* LEVEL_07:0x19A358 -- looks up the handle of a fixed key and keeps it in a global. */
extern int D_0021CFF4;
extern struct GDE_Sound *func_12D068(unsigned int value);

void func_19A358(void)
{
    {
        struct GDE_Sound *resolved_sound = func_12D068(0x0439DD69u);
        D_0021CFF4 = (int)resolved_sound;
    }
}
